#include <QtWidgets/QApplication>
#include <QMessageBox>
#include "../include/LoginWindow.h"
#include "../include/MainWindow.h"
#include "../include/GameManager.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    GameManager gm;

    try {
        gm.loadQuestionsFromFile("data/questions.txt");
        gm.loadUsersFromFile("data/users.txt");
    } catch (const GameException& e) {
        // Utilizing our custom Exception handling
        QMessageBox::critical(nullptr, "Critical Initialization Error", e.what());
    } catch (...) {
        QMessageBox::critical(nullptr, "Unknown Error", "An unknown error occurred during startup.");
    }

    LoginWindow loginWin(&gm);
    if (loginWin.exec() == QDialog::Accepted) {
        MainWindow mainWin(&gm);
        mainWin.show();
        return app.exec();
    }

    return 0;
}