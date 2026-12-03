#include "../include/AdminWindow.h"
#include <QMessageBox>

AdminWindow::AdminWindow(GameManager* gm, QWidget *parent) 
    : QMainWindow(parent), gameManager(gm) {
    ui.setupUi(this);

    connect(ui.btnAdd, &QPushButton::clicked, this, &AdminWindow::onAddQuestionClicked);
    connect(ui.btnDelete, &QPushButton::clicked, this, &AdminWindow::onDeleteQuestionClicked);
    connect(ui.btnDeleteUser, &QPushButton::clicked, this, &AdminWindow::onDeleteUserClicked);
    connect(ui.btnResetUser, &QPushButton::clicked, this, &AdminWindow::onResetUserClicked);
    connect(ui.comboType, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &AdminWindow::onQuestionTypeChanged);
    connect(ui.btnUpdateUser, &QPushButton::clicked, this, &AdminWindow::onUpdateUserClicked);
    connect(ui.listUsers, &QListWidget::itemSelectionChanged, this, &AdminWindow::onUserSelectionChanged);
    ui.comboType->addItem("Multiple Choice");
    ui.comboType->addItem("True / False");

    refreshQuestionList();
    refreshUserList();
}




AdminWindow::~AdminWindow() {}

void AdminWindow::onQuestionTypeChanged(int index) {
    bool isMCQ = (index == 0);
    ui.lineA->setVisible(isMCQ);
    ui.lineB->setVisible(isMCQ);
    ui.lineC->setVisible(isMCQ);
    ui.lineD->setVisible(isMCQ);
    
    if (isMCQ) {
        ui.lineCorrect->setPlaceholderText("Correct Answer (Must match one option below)");
    } else {
        ui.lineCorrect->setPlaceholderText("Correct Answer (Type exactly 'True' or 'False')");
    }
}



void AdminWindow::refreshQuestionList() {
    ui.listQuestions->clear();
    auto questions = gameManager->getAllQuestions();
    for (Question* q : questions) {
        ui.listQuestions->addItem(QString("[%1] %2").arg(q->getId()).arg(q->getQuestionText()));
    }
}

void AdminWindow::refreshUserList() {
    ui.listUsers->clear();
    auto& users = gameManager->getAllUsers();
    for (const auto& u : users) {
        QString info = QString("User: %1 | Role: %2 | Coins: %3 | Rank: %4")
                           .arg(u.getUsername())
                           .arg(u.isAdmin() ? "Admin" : "Student")
                           .arg(u.getCoins())
                           .arg(u.getRank());
        ui.listUsers->addItem(info);
    }
}


void AdminWindow::onAddQuestionClicked() {
    QString qId = ui.lineId->text().trimmed();
    QString qText = ui.lineQuestion->text().trimmed();
    QString correct = ui.lineCorrect->text().trimmed();
    int qType = ui.comboType->currentIndex();

    if (qId.isEmpty() || qText.isEmpty() || correct.isEmpty()) {
        QMessageBox::warning(this, "Error", "ID, Question Text, and Correct Answer are required!");
        return;
    }

    // ID Duplication Check
    for (auto* q : gameManager->getAllQuestions()) {
        if (q->getId() == qId) {
            QMessageBox::warning(this, "Error", "A question with this ID already exists!");
            return;
        }
    }

    // MCQ Logic
    if (qType == 0) {
        QString oA = ui.lineA->text().trimmed();
        QString oB = ui.lineB->text().trimmed();
        QString oC = ui.lineC->text().trimmed();
        QString oD = ui.lineD->text().trimmed();

        if (oA.isEmpty() || oB.isEmpty() || oC.isEmpty() || oD.isEmpty()) {
            QMessageBox::warning(this, "Error", "Please fill all 4 options for Multiple Choice.");
            return;
        }
        std::vector<QString> opts = {oA, oB, oC, oD};
        gameManager->addQuestion(new MultipleChoiceQuestion(qId, qText, correct, opts));
    } 
    // True/False Logic
    else {
        if (correct != "True" && correct != "False") {
            QMessageBox::warning(this, "Error", "For this type, the correct answer must be exactly 'True' or 'False'.");
            return;
        }
        gameManager->addQuestion(new TrueFalseQuestion(qId, qText, correct));
    }

    try {
        gameManager->saveQuestionsToFile("data/questions.txt");
        QMessageBox::information(this, "Success", "Question added successfully.");
        
        ui.lineId->clear(); ui.lineQuestion->clear(); ui.lineCorrect->clear();
        ui.lineA->clear(); ui.lineB->clear(); ui.lineC->clear(); ui.lineD->clear();
        
        refreshQuestionList();
    } catch (const GameException& e) {
        QMessageBox::critical(this, "File Error", e.what());
    }
}

void AdminWindow::onDeleteQuestionClicked() {
    int row = ui.listQuestions->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Error", "Please select a question to delete.");
        return;
    }

    gameManager->deleteQuestion(row);

    try {
        gameManager->saveQuestionsToFile("data/questions.txt");
        refreshQuestionList();
    } catch (const GameException& e) {
        QMessageBox::critical(this, "Error", e.what());
    }
}

void AdminWindow::onDeleteUserClicked() {
    int row = ui.listUsers->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Error", "Please select a user.");
        return;
    }

    auto& users = gameManager->getAllUsers();
    if (users[row].getUsername() == "admin") {
        QMessageBox::warning(this, "Protection", "You cannot delete the root admin account!");
        return;
    }

    if (gameManager->getCurrentUser()->getUsername() == users[row].getUsername()) {
        QMessageBox::warning(this, "Error", "You cannot delete yourself while logged in!");
        return;
    }

    gameManager->deleteUser(row);
    gameManager->saveUsersToFile("data/users.txt");
    refreshUserList();
}

void AdminWindow::onResetUserClicked() {
    int row = ui.listUsers->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Error", "Please select a user.");
        return;
    }

    auto& users = gameManager->getAllUsers();
    users[row].resetProgress();
    gameManager->saveUsersToFile("data/users.txt");
    
    refreshUserList();
    QMessageBox::information(this, "Success", "User progress has been completely reset.");
}


// Auto-fills the text boxes when the admin clicks on a user in the list
void AdminWindow::onUserSelectionChanged() {
    int row = ui.listUsers->currentRow();
    if (row < 0) return;

    auto& users = gameManager->getAllUsers();
    ui.lineEditUser->setText(users[row].getUsername());
    ui.lineEditPass->setText(users[row].getPassword());
}

// Saves the updated credentials
void AdminWindow::onUpdateUserClicked() {
    int row = ui.listUsers->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Error", "Please select a user to update.");
        return;
    }

    QString newName = ui.lineEditUser->text().trimmed();
    QString newPass = ui.lineEditPass->text().trimmed();

    if (newName.isEmpty() || newPass.isEmpty()) {
        QMessageBox::warning(this, "Error", "Username and Password cannot be empty!");
        return;
    }

    auto& users = gameManager->getAllUsers();

    if (users[row].getUsername() == "admin") {
        QMessageBox::warning(this, "Protection", "You cannot edit the root admin credentials!");
        return;
    }

    // Check if the new username is already taken by someone else
    for (size_t i = 0; i < users.size(); ++i) {
        if (static_cast<int>(i) != row && users[i].getUsername() == newName) {
            QMessageBox::warning(this, "Error", "This username is already taken by another user!");
            return;
        }
    }

    // Update and Save
    users[row].setUsername(newName);
    users[row].setPassword(newPass);
    gameManager->saveUsersToFile("data/users.txt");
    
    refreshUserList();
    QMessageBox::information(this, "Success", "User credentials updated successfully!");
}