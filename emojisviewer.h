#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>


/** visor de emojis */
class EmojisViewer : public QWidget
{
    Q_OBJECT

    void setCentralWidget(QWidget *widget);
public:
    EmojisViewer(QWidget *parent = nullptr);
    ~EmojisViewer();

    // Estructura simple para cada entrada
    class EmojiEntry {
    public:
        QVector<uint> codes; // U+... values as 32-bit
        QString seq;         // la secuencia unicode real
        QString name;
        QString status;
        QString group;
        QString subgroup;

        bool operator==(const EmojiEntry &e)
        {
            return (codes==e.codes &&
                    seq==e.seq &&
                    name==e.name &&
                    status==e.status &&
                    group==e.group &&
                    subgroup==e.subgroup);
        }
    };


signals:
    void itemClicked(EmojiEntry e);

private slots:
    void saveSelected();
    void open();
private:
    QVector<EmojiEntry> selected;

    void on_clicked(EmojiEntry e);
    QVector<QString> takeGroups(const QVector<EmojiEntry> &entries);
};
#endif // MAINWINDOW_H
