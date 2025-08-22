#ifndef EMOJISVECTOR_H
#define EMOJISVECTOR_H

#include <QVector>
#include "emojisviewer.h"

/** vector de emojis selectos (no contiene
 *  los QVector<uint> codes; // U+...
 * values as 32-bit) */
class EmojisVector
{
private:
    QString txt ;
    QVector<EmojisViewer::EmojiEntry> v;

public:
    EmojisVector();
    void saveToFile(const QString &fname);
    void openFile(const QString &fname);

    void clearTxt(){
        txt.clear();
    }
    void parseTxtReaded();
    void addEmojiEntryToTxt(EmojisViewer::EmojiEntry entry);
    const QVector<EmojisViewer::EmojiEntry> &vector() const{
        return v;
    }
};

#endif // EMOJISVECTOR_H
