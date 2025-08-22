#include "selemwidget.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QFile>
#include <QTextStream>
#include <QFileDialog>
#include <QDebug>

#include "mywidget.h"


SelEmWidget::SelEmWidget(QWidget *parent) : QWidget(parent)
{
    selV = new EmojisVector;
}

void
SelEmWidget::setSelectedEm(const QVector<EmojisViewer::EmojiEntry> &selected)
{
    QHBoxLayout *h=new QHBoxLayout(this);

    selV->clearTxt();

    for (const EmojisViewer::EmojiEntry &entry : selected){
        MyWidget *w=new MyWidget;
        QVBoxLayout *v=new QVBoxLayout(w);
        QLabel  *label=
                new QLabel(entry.seq);
        label->setFont(QFont("", 14));
        v->addWidget(label);
        h->addWidget(w);

        connect(w, &MyWidget::clicked,
                [this,entry](){
            emit itemClicked(entry);
        });

        selV->addEmojiEntryToTxt(entry);
    }
}

void SelEmWidget::saveToFile()
{
    //salvar archivo
    QString fname=
            QFileDialog::getSaveFileName(this,
                                         "Salvar archivo");
    selV->saveToFile(fname);
}
