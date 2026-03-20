#include "scorerecorder.h"
#include <QFile>
#include <QTextStream>
#include <algorithm>

ScoreRecorder::ScoreRecorder(QObject *parent) : QObject(parent)
{
    load();
}

void ScoreRecorder::load()
{
    mRecords.clear();
    QFile file(mFilePath);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        while (!in.atEnd()) {
            QString line = in.readLine().trimmed();
            if (!line.isEmpty()) {
                mRecords.append(line.toInt());
            }
        }
        file.close();
    }
    std::sort(mRecords.begin(), mRecords.end(), std::greater<int>());
}

void ScoreRecorder::save() const
{
    QFile file(mFilePath);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        for (int rec : mRecords) {
            out << rec << "\n";
        }
        file.close();
    }
}

void ScoreRecorder::addScore(int score)
{
    if (score > 0) {
        mRecords.append(score);
        std::sort(mRecords.begin(), mRecords.end(), std::greater<int>());
    }
    save();
}

QList<int> ScoreRecorder::getTopScores(int limit) const
{
    return mRecords.mid(0, std::min(limit, mRecords.size()));
}
