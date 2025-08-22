#include "emojisvector.h"

#include "emojisviewer.h"
//qt
#include <QFile>
#include <QLabel>
#include <QTextStream>



EmojisVector::EmojisVector()
{

}

void EmojisVector::saveToFile(const QString &fname)
{
    QFile f(fname);
    if (!f.open(QIODevice::WriteOnly)) {
        QLabel *label = new QLabel("No se pudo abrir el "
                                   "archivo para salvar.");
        label->show();
        return;
    }

    QTextStream in(&f);
    in.setCodec("UTF-8");
    in << txt;
    f.close();
}

void EmojisVector::openFile(const QString &fname)
{
    QFile f(fname);
    if (!f.open(QIODevice::ReadOnly)) {
        QLabel *label = new QLabel("No se pudo abrir.");
        label->show();
        return;
    }

    QTextStream in(&f);
    in.setCodec("UTF-8");
    txt = in.readAll();
    f.close();
}

void EmojisVector::parseTxtReaded()
{
    v.clear();
    QStringList lines = txt.split('\n');
    for(const QString &line : lines)
    {
        QStringList parts = line.split("***");
        if (parts.size() <= 0x1)
            continue;

        EmojisViewer::EmojiEntry e;
        e.seq = parts[0];
        e.name = parts[1];
        e.group = parts[2];
        e.status = parts[3];
        e.subgroup = parts[4];

        v.push_back(e);
    }
}

void EmojisVector::addEmojiEntryToTxt(EmojisViewer::EmojiEntry entry)
{
    txt.append(entry.seq);
    txt.append("***");
    txt.append(entry.name);
    txt.append("***");
    txt.append(entry.group);
    txt.append("***");
    txt.append(entry.status);
    txt.append("***");
    txt.append(entry.subgroup);
    txt.append('\n');
}
