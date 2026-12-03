#include "../include/LoginWindow.h"
#include <QMessageBox>

LoginWindow::LoginWindow(GameManager* gm, QWidget *parent) 
    : QDialog(parent), gameManager(gm) {
    ui.setupUi(this);

    connect(ui.btnLogin, &QPushButton::clicked, this, &LoginWindow::onLoginClicked);
    connect(ui.btnRegister, &QPushButton::clicked, this, &LoginWindow::onRegisterClicked);
}

LoginWindow::~LoginWindow() {}

void LoginWindow::onLoginClicked() {
    QString user = ui.editUsername->text().trimmed();
    QString pass = ui.editPassword->text().trimmed();

    if (user.isEmpty() || pass.isEmpty()) {
        QMessageBox::warning(this, "Error", "Please fill in all fields!");
        return;
    }

    Player* p = gameManager->login(user, pass);
    if (p) {
        accept();
    } else {
        QMessageBox::critical(this, "Error", "Invalid username or password!");
    }
}

void LoginWindow::onRegisterClicked() {
    QString user = ui.editUsername->text().trimmed();
    QString pass = ui.editPassword->text().trimmed();

    if (user.isEmpty() || pass.isEmpty()) {
        QMessageBox::warning(this, "Error", "Please fill in all fields to register!");
        return;
    }

    if (gameManager->registerNewUser(user, pass)) {
        QMessageBox::information(this, "Success", "Registration successful! You can now log in.");
    } else {
        QMessageBox::warning(this, "Error", "A user with this username already exists!");
    }
}