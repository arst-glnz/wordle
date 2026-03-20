#include "gameengine.h"
#include "wordprovider.h"
#include <QStringList>
#include <algorithm>

GameEngine::GameEngine(const WordProvider &provider, QObject *parent): QObject(parent), mWordProvider(provider)
{
}

int GameEngine::currentScore() const { return mTotalScore; }
int GameEngine::currentAttempt() const { return mAttempts; }
bool GameEngine::isGameActive() const { return mGameActive; }
bool GameEngine::isWaitingForContinue() const { return mWaitingForContinue; }

void GameEngine::startNewGame()
{
    if (mGameActive && mTotalScore > 0) {
        endGame();
    }

    mTotalScore = 0;
    resetForNewRound();
    mGameActive = true;
    emit newSecretWordHidden();
}

void GameEngine::submitGuess(const QString &guess)
{
    if (!mGameActive || mWaitingForContinue) return;
    if (guess.length() != 4) return;

    mAttempts++;

    if (guess.toLower() == mSecretWord) {
        int points = calculatePoints();
        mTotalScore += points;
        emit wordGuessed(points);
        emit askToContinue();
        mWaitingForContinue = true;
        return;
    }

    if (mAttempts >= MAX_ATTEMPTS) {
        emit attemptsExhausted(mTotalScore);
        endGame();
        return;
    }

    QString display = computeDisplayWord(guess);
    QString yellow = computeYellowLetters(guess);
    emit guessFeedback(display, yellow);
}

void GameEngine::continueGame(bool yes)
{
    if (!mWaitingForContinue) return;
    mWaitingForContinue = false;

    if (yes) {
        resetForNewRound();
        emit newSecretWordHidden();
    } else {
        endGame();
    }
}

int GameEngine::calculatePoints() const
{
    return 6 - mAttempts; // 5 за 1 попытку, 4 за 2ую и тд
}

QString GameEngine::computeDisplayWord(const QString &guess) const
{
    QString display = "_ _ _ _";
    for (int i = 0; i < 4; ++i) {
        if (guess[i].toLower() == mSecretWord[i]) {
            display[i * 2] = guess[i];
        }
    }
    return display;
}

QString GameEngine::computeYellowLetters(const QString &guess) const
{
    QSet<QChar> yellowSet;
    QVector<bool> used(4, false);

    // отмечаем позиции, занятые зелёными буквами (те которые правильные и стоят на своих местах)
    for (int i = 0; i < 4; ++i) {
        if (guess[i].toLower() == mSecretWord[i]) {
            used[i] = true;
        }
    }

    // собираем жёлтые буквы (этр буквы которые правильные, но не на своих местах)
    for (int i = 0; i < 4; ++i) {
        QChar ch = guess[i].toLower();
        if (ch != mSecretWord[i]) {
            for (int j = 0; j < 4; ++j) {
                if (!used[j] && ch == mSecretWord[j]) {
                    yellowSet.insert(ch);
                    used[j] = true;
                    break;
                }
            }
        }
    }

    if (yellowSet.isEmpty()) {
        return "-";
    }

    QStringList letters;
    for (QChar ch : yellowSet) {
        letters << ch;
    }

    std::sort(letters.begin(), letters.end());

    return letters.join(", ");
}

void GameEngine::resetForNewRound()
{
    mAttempts = 0;
    mSecretWord = mWordProvider.getRandomWord().toLower();
}

void GameEngine::endGame()
{
    emit gameOver(mTotalScore);
    mGameActive = false;
    mWaitingForContinue = false;
}
