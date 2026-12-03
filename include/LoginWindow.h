#pragma once
#include <QtWidgets/QDialog>
#include "ui_LoginWindow.h"
#include "GameManager.h"

class LoginWindow : public QDialog {
    Q_OBJECT

public:
    LoginWindow(GameManager* gm, QWidget *parent = nullptr);
    ~LoginWindow();

private slots:
    void onLoginClicked();
    void onRegisterClicked();

private:
    Ui::LoginWindowClass ui;
    GameManager* gameManager;
};