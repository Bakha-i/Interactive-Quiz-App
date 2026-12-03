#include "../include/MainWindow.h"
#include "../include/AdminWindow.h"
#include "../include/LoginWindow.h"
#include <QMessageBox>
#include <QInputDialog>

MainWindow::MainWindow(GameManager* gm, QWidget *parent)
    : QMainWindow(parent), gameManager(gm), timeLeft(15) {
    ui.setupUi(this);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateTimer);

    connect(ui.btnA, &QPushButton::clicked, this, &MainWindow::onAnswerClicked);
    connect(ui.btnB, &QPushButton::clicked, this, &MainWindow::onAnswerClicked);
    connect(ui.btnC, &QPushButton::clicked, this, &MainWindow::onAnswerClicked);
    connect(ui.btnD, &QPushButton::clicked, this, &MainWindow::onAnswerClicked);
    connect(ui.btnAdmin, &QPushButton::clicked, this, &MainWindow::onAdminClicked);
    connect(ui.btnResetProgress, &QPushButton::clicked, this, &MainWindow::onResetProgressClicked);
    connect(ui.btnRestartGame, &QPushButton::clicked, this, &MainWindow::onRestartGameClicked);
    connect(ui.btnLogout, &QPushButton::clicked, this, &MainWindow::onLogoutClicked);
    connect(ui.btnShop, &QPushButton::clicked, this, &MainWindow::onShopClicked);
    connect(ui.comboMode, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onModeChanged);

    ui.comboMode->addItem("Normal Mode");
    ui.comboMode->addItem("Timed Mode");
    ui.comboMode->addItem("Endless Mode");

    updateUI();
}

MainWindow::~MainWindow() {
    gameManager->saveUsersToFile("data/users.txt");
}

void MainWindow::onModeChanged(int index) {
    gameManager->setGameMode(static_cast<GameMode>(index));
    gameManager->resetGame();
    
    if (gameManager->getGameMode() == TIMED) {
        timeLeft = 15; 
    }
    
    updateUI();
}

void MainWindow::updateTimer() {
    timeLeft--;
    ui.labelTimer->setText(QString("Time: %1s").arg(timeLeft));
    
    if (timeLeft <= 0) {
        timer->stop();
        QMessageBox::warning(this, "Time's Up!", "You ran out of time!");
        gameManager->nextQuestion();
        updateUI();
    }
}

void MainWindow::updateUI() {
    Player* user = gameManager->getCurrentUser();
    if (!user) return;

    checkAchievements();

    ui.labelStats->setText(QString("User: %1 | Coins: %2 | Rank: %3 (%4)\nAchievements: %5")
                           .arg(user->getUsername())
                           .arg(user->getCoins())
                           .arg(user->getRank())
                           .arg(user->getRankTitle()) // Evolving Pet shows up here!
                           .arg(user->getAchievementsString()));

    ui.btnAdmin->setVisible(user->isAdmin());

    if (gameManager->getGameMode() == TIMED) {
        ui.labelTimer->setVisible(true);
        ui.labelTimer->setText(QString("Time: %1s").arg(timeLeft));
        timer->start(1000);
    } else {
        ui.labelTimer->setVisible(false);
        timer->stop();
    }

    if (gameManager->isEnd()) {
        ui.labelQuestion->setText("GAME OVER! You have completed all available questions.");
        ui.btnA->setEnabled(false); ui.btnA->setText("-");
        ui.btnB->setEnabled(false); ui.btnB->setText("-");
        ui.btnC->setEnabled(false); ui.btnC->setText("-");
        ui.btnD->setEnabled(false); ui.btnD->setText("-");
        timer->stop();
        return;
    }

    Question* q = gameManager->getCurrentQuestion();
    if (q) {
        QString passedStatus = user->hasPassedQuestion(q->getId()) ? "\n(Passed - NO POINTS)" : "\n(New - FOR POINTS)";
        ui.labelQuestion->setText(q->getQuestionText() + passedStatus);

        std::vector<QString> opts = q->getOptions();
        if (opts.size() == 4) {
            ui.btnA->setText(opts[0]); ui.btnA->setEnabled(opts[0] != "-");
            ui.btnB->setText(opts[1]); ui.btnB->setEnabled(opts[1] != "-");
            ui.btnC->setText(opts[2]); ui.btnC->setEnabled(opts[2] != "-");
            ui.btnD->setText(opts[3]); ui.btnD->setEnabled(opts[3] != "-");
        }
    }
}

void MainWindow::onAnswerClicked() {
    timer->stop();
    QPushButton* clickedButton = qobject_cast<QPushButton*>(sender());
    if (!clickedButton) return;

    QString selectedAnswer = clickedButton->text();
    Question* q = gameManager->getCurrentQuestion();
    Player* user = gameManager->getCurrentUser();

    if (q && user) {
       if (q->checkAnswer(selectedAnswer)) {
    if (user->hasPassedQuestion(q->getId())) {
        QMessageBox::information(this, "Correct!", "Right answer! But you already passed this, so no extra coins.");
    } else {
        if (gameManager->getGameMode() == TIMED) {
            user->addCoins(10, 1.5); 
            timeLeft += 5; 
            QMessageBox::information(this, "Correct!", "Excellent! You got +15 coins and +5 Seconds!");
            timer->start(1000); 
        } else {
            user->addCoins(10);
            QMessageBox::information(this, "Correct!", "Excellent! You got +10 coins.");
        }
        user->addPassedQuestion(q->getId());
    }
} else {
            QMessageBox::warning(this, "Incorrect!", "Wrong answer. Better luck next time!");
        }
        
        gameManager->saveUsersToFile("data/users.txt");
        gameManager->nextQuestion();
        updateUI();
    }
}

void MainWindow::checkAchievements() {
    Player* user = gameManager->getCurrentUser();
    if (user->getCoins() >= 50 && !user->hasAchievement("Starter")) {
        user->addAchievement("Starter");
        QMessageBox::information(this, "Achievement Unlocked!", "You unlocked 'Starter' (50 Coins)!");
    }
    if (user->getCoins() >= 200 && !user->hasAchievement("Rich")) {
        user->addAchievement("Rich");
        QMessageBox::information(this, "Achievement Unlocked!", "You unlocked 'Rich' (200 Coins)!");
    }
}

void MainWindow::onShopClicked() {
    Player* user = gameManager->getCurrentUser();
    
    // Simpler, OOP-focused Shop
    int choice = QMessageBox::question(this, "In-Game Shop", 
        "Welcome to the Shop!\nDo you want to buy a 'Rank Upgrade' for 50 coins?", 
        QMessageBox::Yes | QMessageBox::No);

    if (choice == QMessageBox::Yes) {
        if (user->spendCoins(50)) {
            (*user)++; // Using our new Operator Overloading!
            QMessageBox::information(this, "Success", "You upgraded your Rank! Keep it up!");
            gameManager->saveUsersToFile("data/users.txt");
            updateUI();
        } else {
            QMessageBox::warning(this, "Error", "Not enough coins! Keep playing to earn more.");
        }
    }
}

void MainWindow::onRestartGameClicked() {
    gameManager->resetGame(); // Resets currentIndex back to 0
    
    // Reset timer if we are in timed mode
    if (gameManager->getGameMode() == TIMED) {
        timeLeft = 15; 
        timer->start(1000);
    }
    
    updateUI(); // Refreshes the screen and re-enables all buttons
    QMessageBox::information(this, "Restarted", "The quiz has been restarted from the beginning!");
}

void MainWindow::onAdminClicked() {
    AdminWindow* adminWin = new AdminWindow(gameManager, this);
    adminWin->setAttribute(Qt::WA_DeleteOnClose);
    adminWin->show();
}

void MainWindow::onResetProgressClicked() {
    Player* user = gameManager->getCurrentUser();
    if (user) {
        user->resetProgress();
        gameManager->saveUsersToFile("data/users.txt");
        gameManager->resetGame();
        updateUI();
        QMessageBox::information(this, "Reset", "Your progress, coins, and achievements have been cleared.");
    }
}

void MainWindow::onLogoutClicked() {
    gameManager->saveUsersToFile("data/users.txt");
    gameManager->logout();
    this->close();
    
    LoginWindow loginWin(gameManager);
    if (loginWin.exec() == QDialog::Accepted) {
        MainWindow* newMain = new MainWindow(gameManager);
        newMain->show();
    }
}