#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QVector>
#include <QString>
#include <QStackedWidget>
#include <QComboBox>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void startGame();
    void checkGuess();
    void newRound();
    void backToMenu();

private:
    // Menu
    QWidget *menuWidget;
    QLabel *titleLabel;
    QPushButton *btnStart;
    QPushButton *btnExit;
    QComboBox *difficultyCombo;

    // Game UI
    QWidget *gameWidget;
    QLabel *lblWord;
    QLabel *lblWrongLetters;
    QLabel *lblAttempts;
    QLabel *lblStatus;
    QLabel *lblHangman;
    QLineEdit *inputLetter;
    QPushButton *btnGuess;
    QPushButton *btnNextRound;
    QPushButton *btnBackMenu;

    // Game data
    QString word;
    QString guessedWord;
    QVector<QChar> wrongGuesses;
    int maxAttempts;
    int wrongCount;

    // Words list
    QVector<QString> wordList;

    void chooseWord();
    void updateUI();
    bool isLetterGuessed(QChar letter);
    void updateHangmanGraphic();
};

#endif // MAINWINDOW_H
