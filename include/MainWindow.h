#pragma once
#include <QtWidgets/QMainWindow>
#include <QTimer>
#include "ui_MainWindow.h"
#include "GameManager.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(GameManager* gm, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onAnswerClicked();
    void onAdminClicked();
    void onResetProgressClicked();
    void onRestartGameClicked();
    void onLogoutClicked();
    void onShopClicked();
    void onModeChanged(int index);
    void updateTimer();

private:
    Ui::MainWindowClass ui;
    GameManager* gameManager;
    QTimer* timer;
    int timeLeft;

    void updateUI();
    void loadData();
    void checkAchievements();
};