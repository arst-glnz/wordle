#include "wordprovider.h"

WordProvider::WordProvider()
{
    mWords << "жбан";
}

QString WordProvider::getRandomWord() const
{
    if (mWords.isEmpty())
    {
        return QString();
    }
    int index = QRandomGenerator::global()->bounded(mWords.size());
    return mWords.at(index);
}

bool WordProvider::isValidWord(const QString &word) const
{
    return word.length() == 4 && mWords.contains(word.toLower());
}
