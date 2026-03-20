#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class GameEngine;
class ScoreRecorder;
class WordProvider;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_gameMenuButton_clicked();
    void on_recordMenuButton_clicked();
    void on_newGameButton_clicked();
    void on_pushButton_clicked();
    void on_lineEdit_returnPressed();

private:
    Ui::MainWindow *ui;
    GameEngine *mEngine;
    ScoreRecorder *mRecorder;
    WordProvider *mWordProvider;
    void showGamePage();
    void showRecordsPage();
    void startNewGameUI();
    void handleInput();
    void updateRecordsDisplay();
    void updateUIState();
};
#endif // MAINWINDOW_H
