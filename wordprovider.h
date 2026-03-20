#ifndef WORDPROVIDER_H
#define WORDPROVIDER_H

#include <QString>
#include <QStringList>
#include <QRandomGenerator>

class WordProvider
{
public:
    WordProvider();

    QString getRandomWord() const;
    bool isValidWord(const QString &word) const;

private:
    QStringList mWords;
};

#endif // WORDPROVIDER_H
