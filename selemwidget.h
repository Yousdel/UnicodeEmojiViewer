#ifndef SELEMWIDGET_H
#define SELEMWIDGET_H

#include <QWidget>
#include <QVector>

#include "emojisviewer.h"
#include "emojisvector.h"


/** widget para seleccionar un grupo
    de emojis */
class SelEmWidget : public QWidget
{
    Q_OBJECT
public:
    explicit SelEmWidget(QWidget *parent = nullptr);

    void setSelectedEm(const QVector<EmojisViewer::EmojiEntry> &selected);


    void openFile(const QString &fname)
    {
        selV->openFile(fname);
    }
    void parseTxtReaded()
    {
        selV->parseTxtReaded();
        setSelectedEm(selV->vector());
    }
    void saveToFile();
private:
    EmojisVector *selV;

signals:
    void itemClicked(EmojisViewer::EmojiEntry e);
};

#endif // SELEMWIDGET_H
