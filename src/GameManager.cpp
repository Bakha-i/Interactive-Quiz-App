#include "../include/GameManager.h"
#include <fstream>
#include <sstream>

int GameManager::totalQuestionsLoaded = 0;

GameManager::GameManager() : currentUser(nullptr), currentIndex(0), currentMode(NORMAL) {}

GameManager::~GameManager() {
    questionPool.clear();
}

int GameManager::getTotalLoaded() { return totalQuestionsLoaded; }

void GameManager::loadQuestionsFromFile(const std::string& filename) {
    questionPool.clear();
    totalQuestionsLoaded = 0;
    std::ifstream file(filename);
    
    if (!file.is_open()) throw GameException("Failed to load questions file: " + filename);

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string item;
        std::vector<QString> parts;
        
        while (std::getline(ss, item, '|')) {
            parts.push_back(QString::fromStdString(item));
        }
        
        // Load Multiple Choice Question (7 parts)
        if (parts.size() == 7) {
            std::vector<QString> opts = {parts[3], parts[4], parts[5], parts[6]};
            questionPool.add(new MultipleChoiceQuestion(parts[0], parts[2], parts[1], opts));
            totalQuestionsLoaded++;
        } 
        // Load True/False Question (4 parts, tagged with "TF")
        else if (parts.size() == 4 && parts[3] == "TF") {
            questionPool.add(new TrueFalseQuestion(parts[0], parts[2], parts[1]));
            totalQuestionsLoaded++;
        }
    }
    file.close();
}

void GameManager::saveQuestionsToFile(const std::string& filename) {
    std::ofstream file(filename, std::ios::out | std::ios::trunc);
    if (!file.is_open()) throw GameException("Failed to save questions to file!");

    for (Question* q : questionPool.getAll()) {
        if (auto mcq = dynamic_cast<MultipleChoiceQuestion*>(q)) {
            file << mcq->getId().toStdString() << "|"
                 << mcq->getCorrectAnswer().toStdString() << "|"
                 << mcq->getQuestionText().toStdString() << "|";
            auto opts = mcq->getOptions();
            for (size_t i = 0; i < opts.size(); ++i) {
                file << opts[i].toStdString() << (i == 3 ? "" : "|");
            }
            file << "\n";
        } 
        else if (auto tfq = dynamic_cast<TrueFalseQuestion*>(q)) {
            file << tfq->getId().toStdString() << "|"
                 << tfq->getCorrectAnswer().toStdString() << "|"
                 << tfq->getQuestionText().toStdString() << "|TF\n";
        }
    }
    file.close();
}

void GameManager::addQuestion(Question* q) {
    questionPool.add(q);
    totalQuestionsLoaded++;
}

void GameManager::deleteQuestion(size_t index) {
    questionPool.remove(index);
    totalQuestionsLoaded--;
}

std::vector<Question*> GameManager::getAllQuestions() const { return questionPool.getAll(); }

void GameManager::loadUsersFromFile(const std::string& filename) {
    users.clear();
    std::ifstream file(filename);
    if (!file.is_open()) {
        users.push_back(Player("admin", "admin123", true, 0, 1));
        saveUsersToFile(filename);
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string u, p, roleStr, coinsStr, rankStr, passedStr;
        std::getline(ss, u, '|');
        std::getline(ss, p, '|');
        std::getline(ss, roleStr, '|');
        std::getline(ss, coinsStr, '|');
        std::getline(ss, rankStr, '|');
        std::getline(ss, passedStr, '|');

        bool admin = (roleStr == "1");
        int c = std::stoi(coinsStr);
        int r = std::stoi(rankStr);
        Player playerObj(QString::fromStdString(u), QString::fromStdString(p), admin, c, r);

        std::stringstream ssPassed(passedStr);
        std::string qId;
        while (std::getline(ssPassed, qId, ',')) {
            if (!qId.empty()) {
                playerObj.addPassedQuestion(QString::fromStdString(qId));
            }
        }
        users.push_back(playerObj);
    }
    file.close();
}

void GameManager::saveUsersToFile(const std::string& filename) {
    std::ofstream file(filename, std::ios::out | std::ios::trunc);
    if (!file.is_open()) return;

    for (const auto& u : users) {
        file << u.getUsername().toStdString() << "|"
             << u.getPassword().toStdString() << "|"
             << (u.isAdmin() ? "1" : "0") << "|"
             << u.getCoins() << "|" << u.getRank() << "|";
        auto passed = u.getPassedQuestions();
        for (size_t i = 0; i < passed.size(); ++i) {
            file << passed[i].toStdString() << (i == passed.size() - 1 ? "" : ",");
        }
        file << "\n";
    }
    file.close();
}

std::vector<Player>& GameManager::getAllUsers() { return users; }

void GameManager::deleteUser(size_t index) {
    if (index < users.size()) {
        users.erase(users.begin() + index);
    }
}

Player* GameManager::login(QString username, QString password) {
    for (auto& u : users) {
        if (u.getUsername() == username && u.getPassword() == password) {
            currentUser = &u;
            return currentUser;
        }
    }
    return nullptr;
}

bool GameManager::registerNewUser(QString username, QString password) {
    for (const auto& u : users) {
        if (u.getUsername() == username) return false;
    }
    users.push_back(Player(username, password, false, 0, 1));
    saveUsersToFile("data/users.txt");
    return true;
}

Player* GameManager::getCurrentUser() { return currentUser; }
void GameManager::logout() { currentUser = nullptr; }

void GameManager::setGameMode(GameMode mode) { currentMode = mode; }
GameMode GameManager::getGameMode() const { return currentMode; }

void GameManager::resetGame() { currentIndex = 0; }
Question* GameManager::getCurrentQuestion() { return questionPool.get(currentIndex); }

bool GameManager::nextQuestion() {
    if (currentMode == ENDLESS) {
        // Loops infinitely back to 0 when it hits the end
        if (questionPool.size() > 0) {
            currentIndex = (currentIndex + 1) % questionPool.size(); 
        }
        return true;
    } else {
        // Now it properly increments to the end of the pool
        if (currentIndex < static_cast<int>(questionPool.size())) {
            currentIndex++;
            return true;
        }
    }
    return false;
}

bool GameManager::isEnd() const {
    if (currentMode == ENDLESS) return false;
    // Game ends when index reaches the total number of questions
    return currentIndex >= static_cast<int>(questionPool.size());
}