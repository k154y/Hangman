#include "mainwindow.h"
#include <QApplication>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QRandomGenerator>
#include <QFont>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), maxAttempts(6), wrongCount(0)
{
    wordList = {"house", "lake", "human", "restaurant", "road", "infrastructure", "rock","food","bag","water","fire"};

    // Menu UI
    menuWidget = new QWidget(this);
    QVBoxLayout *menuLayout = new QVBoxLayout(menuWidget);
    menuLayout->setAlignment(Qt::AlignCenter);

    titleLabel = new QLabel("HANGMAN GAME", this);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(28);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    titleLabel->setAlignment(Qt::AlignCenter);

    difficultyCombo = new QComboBox(this);
    difficultyCombo->addItem("Easy (10 attempts)");
    difficultyCombo->addItem("Medium (7 attempts)");
    difficultyCombo->addItem("Hard (5 attempts)");

    btnStart = new QPushButton("Start Game", this);
    btnStart->setMinimumHeight(50);
    btnExit  = new QPushButton("Exit", this);
    btnExit->setMinimumHeight(50);

    menuLayout->addWidget(titleLabel);
    menuLayout->addSpacing(20);
    menuLayout->addWidget(difficultyCombo);
    menuLayout->addSpacing(20);
    menuLayout->addWidget(btnStart);
    menuLayout->addWidget(btnExit);

    connect(btnStart, &QPushButton::clicked, this, &MainWindow::startGame);
    connect(btnExit, &QPushButton::clicked, qApp, &QApplication::quit);

    // Game UI
    gameWidget = new QWidget(this);
    QVBoxLayout *gameLayout = new QVBoxLayout(gameWidget);

    lblHangman = new QLabel("", this);
    lblHangman->setAlignment(Qt::AlignCenter);
    QFont hangmanFont = lblHangman->font();
    hangmanFont.setPointSize(18);
    lblHangman->setFont(hangmanFont);

    lblWord = new QLabel("", this);
    lblWord->setAlignment(Qt::AlignCenter);
    QFont font = lblWord->font();
    font.setPointSize(24);
    font.setBold(true);
    lblWord->setFont(font);

    lblWrongLetters = new QLabel("", this);
    lblAttempts = new QLabel("", this);
    lblStatus = new QLabel("", this);

    inputLetter = new QLineEdit(this);
    inputLetter->setMaxLength(1);
    inputLetter->setFixedWidth(50);
    btnGuess = new QPushButton("Guess", this);
    connect(btnGuess, &QPushButton::clicked, this, &MainWindow::checkGuess);

    btnNextRound = new QPushButton("Next Round", this);
    btnNextRound->setEnabled(false);
    connect(btnNextRound, &QPushButton::clicked, this, &MainWindow::newRound);

    btnBackMenu = new QPushButton("Back to Menu", this);
    connect(btnBackMenu, &QPushButton::clicked, this, &MainWindow::backToMenu);

    QHBoxLayout *inputLayout = new QHBoxLayout();
    inputLayout->addWidget(inputLetter);
    inputLayout->addWidget(btnGuess);

    gameLayout->addWidget(lblHangman);
    gameLayout->addWidget(lblWord);
    gameLayout->addWidget(lblWrongLetters);
    gameLayout->addWidget(lblAttempts);
    gameLayout->addWidget(lblStatus);
    gameLayout->addLayout(inputLayout);
    gameLayout->addWidget(btnNextRound);
    gameLayout->addWidget(btnBackMenu);

    // -------------------- Stacked widget --------------------
    QStackedWidget *stack = new QStackedWidget(this);
    stack->addWidget(menuWidget);
    stack->addWidget(gameWidget);
    setCentralWidget(stack);
    menuWidget->setProperty("stackIndex", 0);
    gameWidget->setProperty("stackIndex", 1);

    updateUI();
}

MainWindow::~MainWindow() {}

void MainWindow::chooseWord()
{
    int r = QRandomGenerator::global()->bounded(wordList.size());
    word = wordList[r];
    guessedWord = QString(word.length(), '_');
    wrongGuesses.clear();
    wrongCount = 0;
}

void MainWindow::updateHangmanGraphic()
{
    // ASCII-style Hangman
    QString hangman;
    switch (wrongCount) {
    case 0: hangman = " _______\n |     |\n |\n |\n |\n_|_"; break;
    case 1: hangman = " _______\n |     |\n |     O\n |\n |\n_|_"; break;
    case 2: hangman = " _______\n |     |\n |     O\n |     |\n |\n_|_"; break;
    case 3: hangman = " _______\n |     |\n |     O\n |    /|\n |\n_|_"; break;
    case 4: hangman = " _______\n |     |\n |     O\n |    /|\\\n |\n_|_"; break;
    case 5: hangman = " _______\n |     |\n |     O\n |    /|\\\n |    /\n_|_"; break;
    default: hangman = " _______\n |     |\n |     O\n |    /|\\\n |    / \\\n_|_"; break;
    }
    lblHangman->setText(hangman);
}

void MainWindow::updateUI()
{
    // Color letters for correct guesses
    QString coloredWord;
    for(int i=0;i<guessedWord.length();i++){
        QChar c = guessedWord[i];
        if(c=='_') coloredWord += "_ ";
        else coloredWord += "<span style='color:green;font-weight:bold;'>"+QString(c)+"</span> ";
    }
    lblWord->setText(coloredWord);

    QString wrongStr;
    for(auto c: wrongGuesses)
        wrongStr += "<span style='color:red;'>"+QString(c)+"</span> ";
    lblWrongLetters->setText("Wrong letters: " + wrongStr);

    lblAttempts->setText("Attempts left: " + QString::number(maxAttempts - wrongCount));
    updateHangmanGraphic();

    lblStatus->setText("");
    inputLetter->clear();
    inputLetter->setEnabled(true);
    btnGuess->setEnabled(true);
    btnNextRound->setEnabled(false);
}

bool MainWindow::isLetterGuessed(QChar letter)
{
    return guessedWord.contains(letter) || wrongGuesses.contains(letter);
}

void MainWindow::startGame()
{
    QString diff = difficultyCombo->currentText();
    if(diff.contains("Easy")) maxAttempts = 10;
    else if(diff.contains("Medium")) maxAttempts = 7;
    else maxAttempts = 5;

    chooseWord();
    QStackedWidget *stack = qobject_cast<QStackedWidget*>(centralWidget());
    stack->setCurrentIndex(1);
    updateUI();
}

void MainWindow::checkGuess()
{
    QChar letter = inputLetter->text().toLower()[0];
    if(letter.isNull()) return;

    if(isLetterGuessed(letter)){
        lblStatus->setText("You already tried that letter!");
        inputLetter->clear();
        return;
    }

    bool correct = false;
    for(int i=0;i<word.length();i++){
        if(word[i]==letter){
            guessedWord[i] = letter;
            correct = true;
        }
    }

    if(!correct){
        wrongGuesses.append(letter);
        wrongCount++;
    }

    updateUI();

    if(guessedWord==word){
        lblStatus->setText("You WON!");
        inputLetter->setEnabled(false);
        btnGuess->setEnabled(false);
        btnNextRound->setEnabled(true);
    } else if(wrongCount>=maxAttempts){
        lblStatus->setText("You LOST! Word: " + word);
        guessedWord = word;
        updateUI();
        inputLetter->setEnabled(false);
        btnGuess->setEnabled(false);
        btnNextRound->setEnabled(true);
    }
}

void MainWindow::newRound()
{
    chooseWord();
    updateUI();
}

void MainWindow::backToMenu()
{
    QStackedWidget *stack = qobject_cast<QStackedWidget*>(centralWidget());
    stack->setCurrentIndex(0);
    word = "";
    guessedWord = "";
    wrongGuesses.clear();
    wrongCount = 0;
}
