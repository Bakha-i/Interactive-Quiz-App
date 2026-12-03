#pragma once
#include <QtWidgets/QMainWindow>
#include "ui_AdminWindow.h"
#include "GameManager.h"

class AdminWindow : public QMainWindow {
    Q_OBJECT
public:
    AdminWindow(GameManager* gm, QWidget *parent = nullptr);
    ~AdminWindow();

private slots:
    void onAddQuestionClicked();
    void onDeleteQuestionClicked();
    void onDeleteUserClicked();
    void onResetUserClicked();
    void onQuestionTypeChanged(int index); 
    void onUpdateUserClicked();
    void onUserSelectionChanged();

private:
    Ui::AdminWindowClass ui;
    GameManager* gameManager;

    void refreshQuestionList();
    void refreshUserList();
};