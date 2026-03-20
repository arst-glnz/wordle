#ifndef GAMEENGINE_H
#define GAMEENGINE_H

#include <QObject>
#include <QString>
#include <QSet>
#include <QVector>

class WordProvider;

class GameEngine : public QObject
{
    Q_OBJECT

public:
    explicit GameEngine(const WordProvider &provider, QObject *parent = nullptr);

    int currentScore() const;
    int currentAttempt() const;
    bool isGameActive() const;
    bool isWaitingForContinue() const;

public slots:
    void startNewGame();
    void submitGuess(const QString &guess);
    void continueGame(bool yes);

signals:
    void newSecretWordHidden();
    void guessFeedback(const QString &displayWord, const QString &yellowLetters);
    void wordGuessed(int pointsThisRound);
    void askToContinue();
    void gameOver(int finalScore);
    void attemptsExhausted(int currentScore);

private:
    const WordProvider &mWordProvider;
    QString mSecretWord;
    int mAttempts = 0;
    int mTotalScore = 0;
    bool mGameActive = false;
    bool mWaitingForContinue = false;

    static constexpr int MAX_ATTEMPTS = 5;

    int calculatePoints() const;
    QString computeDisplayWord(const QString &guess) const;
    QString computeYellowLetters(const QString &guess) const;
    void resetForNewRound();
    void endGame();
};

#endif // GAMEENGINE_H
