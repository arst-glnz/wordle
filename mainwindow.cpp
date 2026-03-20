#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "gameengine.h"
#include "wordprovider.h"
#include "scorerecorder.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("Wordle");

    mWordProvider = new WordProvider();
    mRecorder = new ScoreRecorder(this);
    mEngine = new GameEngine(*mWordProvider, this);

    connect(mEngine, &GameEngine::newSecretWordHidden, this, [this]() {
        ui->plainTextEdit->appendPlainText("[game]: Загаданное слово: ****");
    });

    connect(mEngine, &GameEngine::guessFeedback, this, [this](const QString &display, const QString &yellow) {
        ui->plainTextEdit->appendPlainText("[game]: Отгаданные буквы: " + yellow);
        ui->plainTextEdit->appendPlainText("[game]: Слово: " + display);
    });

    connect(mEngine, &GameEngine::wordGuessed, this, [this](int points) {
        ui->plainTextEdit->appendPlainText("[game]: Вы отгадали слово и заработали " + QString::number(points) + " балла. Желаете продолжить?");
    });

    connect(mEngine, &GameEngine::attemptsExhausted, this, [this](int score) {
        ui->plainTextEdit->appendPlainText("[game]: Попытки закончились, игра окончена. Ваш счет: " + QString::number(score) + " баллов");
    });

    connect(mEngine, &GameEngine::gameOver, this, [this](int score) {
        ui->plainTextEdit->appendPlainText("[game]: Вы заработали " + QString::number(score) + " балла.");
        mRecorder->addScore(score);
        updateUIState();
    });

    // кнопки менюшки
    ui->gameMenuButton->setCheckable(true);
    ui->recordMenuButton->setCheckable(true);
    ui->gameMenuButton->setChecked(true);

    connect(ui->gameMenuButton, &QToolButton::clicked, this, &MainWindow::showGamePage);
    connect(ui->recordMenuButton, &QToolButton::clicked, this, &MainWindow::showRecordsPage);

    connect(ui->newGameButton, &QToolButton::clicked, this, &MainWindow::startNewGameUI);
    connect(ui->pushButton, &QPushButton::clicked, this, &MainWindow::handleInput);
    connect(ui->lineEdit, &QLineEdit::returnPressed, this, &MainWindow::handleInput);

    ui->stackedWidget->setCurrentIndex(0);
    updateUIState();

}

MainWindow::~MainWindow()
{
    delete ui;
    delete mWordProvider;
}

void MainWindow::showGamePage()
{
    ui->stackedWidget->setCurrentIndex(0);
    ui->gameMenuButton->setChecked(true);
    ui->recordMenuButton->setChecked(false);
}

void MainWindow::showRecordsPage()
{
    updateRecordsDisplay();
    ui->stackedWidget->setCurrentIndex(1);
    ui->recordMenuButton->setChecked(true);
    ui->gameMenuButton->setChecked(false);
}

void MainWindow::startNewGameUI()
{
    if (mEngine->isGameActive()) {
        ui->plainTextEdit->appendPlainText("[game]: Предыдущая игра завершена.");
    }
    ui->plainTextEdit->clear();
    mEngine->startNewGame();
    updateUIState();
}

void MainWindow::handleInput()
{
    QString input = ui->lineEdit->text().trimmed().toLower();
    ui->lineEdit->clear();
    if (input.isEmpty()) return;

    ui->plainTextEdit->appendPlainText("[player]: " + input);

    if (mEngine->isWaitingForContinue()) {
        if (input == "y") {
            mEngine->continueGame(true);
        } else if (input == "n") {
            mEngine->continueGame(false);
        } else {
            ui->plainTextEdit->appendPlainText("[game]: Введите y или n!");
        }
    } else if (mEngine->isGameActive()) {
        mEngine->submitGuess(input);
    }
}

void MainWindow::updateRecordsDisplay()
{
    ui->listWidget->clear();
    QList<int> tops = mRecorder->getTopScores();
    for (int i = 0; i < tops.size(); ++i) {
        QString item = QString::number(i + 1) + " место: " + QString::number(tops[i]) + " баллов";
        ui->listWidget->addItem(item);
    }
}

void MainWindow::updateUIState()
{
    bool active = mEngine->isGameActive();
    ui->lineEdit->setEnabled(active);
    ui->pushButton->setEnabled(active);
}
void MainWindow::on_gameMenuButton_clicked()
{
    showGamePage();
}


void MainWindow::on_recordMenuButton_clicked()
{
    showRecordsPage();
}


void MainWindow::on_newGameButton_clicked()
{
    startNewGameUI();
}


void MainWindow::on_pushButton_clicked()
{
    handleInput();
}


void MainWindow::on_lineEdit_returnPressed()
{
    handleInput();
}

