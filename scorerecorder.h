#ifndef SCORERECORDER_H
#define SCORERECORDER_H

#include <QObject>
#include <QList>
#include <QString>

class ScoreRecorder : public QObject
{
    Q_OBJECT

public:
    explicit ScoreRecorder(QObject *parent = nullptr);

    void load(); // читает список рекордов из файла mFilePath и заполнить mRecords
    void save() const;
    void addScore(int score);

    QList<int> getTopScores(int limit = 3) const;

private:
    QList<int> mRecords;
    QString mFilePath = "records.txt";
};

#endif // SCORERECORDER_H
