#include "emojisviewer.h"

#include <QFile>
#include <QTextStream>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QScrollArea>
#include <QGroupBox>
#include <QFont>
#include <QDebug>
#include <QFileDialog>
//app
#include "mywidget.h"
#include "selemwidget.h"


EmojisViewer::~EmojisViewer()
{
}

void EmojisViewer::on_clicked(EmojiEntry e)
{
    //if (!selected.contains(e))
    selected.push_back(e);

    emit itemClicked(e);
}

static QVector<EmojisViewer::EmojiEntry> parseEmojiTest(const QString &text, const QSet<QString> &includeStatuses = { QStringLiteral("fully-qualified") })
{
    QVector<EmojisViewer::EmojiEntry> entries;
    QString currentGroup;
    QString currentSubgroup;

    const QStringList lines = text.split('\n');
    for (const QString &rawLine : lines) {
        QString line = rawLine.trimmed();
        if (line.isEmpty())
            continue;
        if (line.startsWith("# group:")) {
            currentGroup = line.mid(QString("# group:").length()).trimmed();
            continue;
        }
        if (line.startsWith("# subgroup:")) {
            currentSubgroup = line.mid(QString("# subgroup:").length()).trimmed();
            continue;
        }
        if (line.startsWith('#'))
            continue;

        // Formato esperado:
        // <hex codes> ; <status> # <glyph> <name>
        QStringList parts = line.split('#');
        if (parts.size() < 2)
            continue;
        QString left = parts[0].trimmed();
        QString right = parts[1].trimmed();

        QStringList leftParts = left.split(';');
        if (leftParts.size() < 2)
            continue;
        QString codeHex = leftParts[0].trimmed();
        QString status = leftParts[1].trimmed();

        if (!includeStatuses.isEmpty() && !includeStatuses.contains(status))
            continue;

        // right: starts with glyph (one or more unicode chars), then space, then name
        int idx = right.indexOf(' ');

        QString glyph = idx >= 0 ? right.left(idx) : right;
        QString name = idx >= 0 ? right.mid(idx + 1).trimmed() : QString();

        // parse code points
        QStringList hexParts = codeHex.split(QRegExp("\s+"), Qt::SkipEmptyParts);
        QVector<uint> ucs4;
        ucs4.reserve(hexParts.size());
        bool ok = true;
        for (const QString &h : hexParts) {
            bool convOk = false;
            uint val = h.toUInt(&convOk, 16);
            if (!convOk) { ok = false; break; }
            ucs4.append(val);
        }
        if (!ok) continue;

        // construir QString desde ucs4
        QString seq;
        if (!ucs4.isEmpty()) {
            seq = QString::fromUcs4(reinterpret_cast<const uint *>(ucs4.constData()), ucs4.size());
        }

        EmojisViewer::EmojiEntry e;
        e.codes = ucs4;
        e.seq = seq;
        e.name = name;
        e.status = status;
        e.group = currentGroup;
        e.subgroup = currentSubgroup;
        entries.append(e);
    }
    return entries;
}

QVector<QString> EmojisViewer::takeGroups(const QVector<EmojiEntry> &entries)
{
    QVector<QString> groups;
    for (const EmojiEntry &entry : entries)
    {
        if (!groups.contains(entry.group))
            groups.push_back(entry.group);
    }
    return groups;
}

EmojisViewer::EmojisViewer(QWidget *parent)
    : QWidget(parent)
{
    // Cargar el recurso
    QFile f(":/emoji-test.txt");
    if (!f.open(QIODevice::ReadOnly)) {
        qWarning() << "No se pudo abrir :/emoji-test.txt. Asegúrate de añadir emoji-test.txt al resources.qrc";
        QLabel *label = new QLabel("No se pudo abrir :/emoji-test.txt. Comprueba resources.qrc");
        setCentralWidget(label);
        return;
    }

    QTextStream in(&f);
    in.setCodec("UTF-8");
    QString txt = in.readAll();
    f.close();

    // Por defecto incluimos solo "fully-qualified"
    QSet<QString> statuses;
    statuses.insert(QStringLiteral("fully-qualified"));

    QVector<EmojiEntry> entries = parseEmojiTest(txt, statuses);
    QVector<QString> groups = takeGroups(entries);
    qDebug() << "Entradas (status fully-qualified):" << entries.size();
    qDebug() << "grupos: "<<groups;

    // Crear UI principal: scroll area con una grid
    QWidget *container = new QWidget;
    QVBoxLayout *mainLayout = new QVBoxLayout(container);

    QLabel *title = new QLabel(QStringLiteral("Emoji Viewer — %1 entradas").arg(entries.size()));
    QFont titleFont = title->font();
    titleFont.setPointSize(14);
    title->setFont(titleFont);
    mainLayout->addWidget(title);
    MyWidget *saveButton=new MyWidget;
    QVBoxLayout *v= new QVBoxLayout(saveButton);
    v->addWidget(new QLabel("SALVAR"));
    connect(saveButton, &MyWidget::clicked,
            this, &EmojisViewer::saveSelected);
    mainLayout->addWidget(saveButton);

    MyWidget *openButton=new MyWidget;
    QVBoxLayout *v2= new QVBoxLayout(openButton);
    v2->addWidget(new QLabel("LEER ARCHIVO"));
    connect(openButton, &MyWidget::clicked,
            this, &EmojisViewer::open);
    mainLayout->addWidget(openButton);


    QWidget *gridWidget = new QWidget;
    QGridLayout *grid = new QGridLayout(gridWidget);
    grid->setSpacing(8);
    grid->setContentsMargins(6,6,6,6);

    const int columns = 4; // ajustar según prefieras
    int row = 0, col = 0;

    QFont emojiFont;
    // Intentar una fuente de emoji grande; el sistema escogerá la mejor disponible
    emojiFont.setPointSize(48);
    //emojiFont.setFamily("Segoe UI Emoji"); // opcional: forzar una familia concreta si quieres

    QFont nameFont;
    nameFont.setPointSize(10);

    for (const EmojiEntry &e : entries) {
        // widget por celda: emoji grande encima, luego códigos + nombre
        MyWidget *cell = new MyWidget;
        QVBoxLayout *v = new QVBoxLayout(cell);
        v->setContentsMargins(4,4,4,4);
        v->setSpacing(4);

        QLabel *emojiLabel = new QLabel(e.seq);
        emojiLabel->setFont(emojiFont);
        emojiLabel->setAlignment(Qt::AlignCenter);
        emojiLabel->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);

        // construir "U+XXXX U+YYYY" string
        QStringList codeStrs;
        for (uint cp : e.codes) {
            codeStrs << QStringLiteral("U+%1").arg(cp, 4, 16, QChar('0')).toUpper();
        }
        QString codepoints = codeStrs.join(' ');

        QLabel *infoLabel = new QLabel(QString("%1\n%2\nGrupo:%3").arg(codepoints, e.name, e.group));
        infoLabel->setWordWrap(true);
        infoLabel->setFont(nameFont);

        v->addWidget(emojiLabel);
        v->addWidget(infoLabel);

        grid->addWidget(cell, row, col);

        connect(cell, &MyWidget::clicked,
                [this, e](){ on_clicked(e); });

        ++col;
        if (col >= columns) {
            col = 0;
            ++row;
        }
    }

    mainLayout->addWidget(gridWidget);
    mainLayout->addStretch();

    QScrollArea *sa = new QScrollArea;
    sa->setWidgetResizable(true);
    sa->setWidget(container);

    setCentralWidget(sa);
    setWindowTitle("Emoji Viewer");
}

void EmojisViewer::setCentralWidget(QWidget *widget)
{
    QVBoxLayout *layout=new QVBoxLayout;
    layout->addWidget(widget);
    setLayout(layout);
}

void EmojisViewer::saveSelected()
{
    SelEmWidget *selectedEmojis = new SelEmWidget;
    selectedEmojis->setSelectedEm(selected);
    selectedEmojis->show();
    selectedEmojis->saveToFile();
}

void EmojisViewer::open()
{
    SelEmWidget *selectedEmojis = new SelEmWidget;
    selectedEmojis->openFile(QFileDialog::getOpenFileName());
    selectedEmojis->parseTxtReaded();
    selectedEmojis->show();
}
