#pragma once
#include "Question.h"
#include "Player.h"
#include <vector>
#include <string>
#include <stdexcept>

// Custom Exception implementation
class GameException : public std::exception {
private:
    std::string message;
public:
    explicit GameException(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

enum GameMode { NORMAL, TIMED, ENDLESS };

template <typename T>
class ObjectPool {
private:
    std::vector<T*> pool;
public:
    void add(T* obj) { pool.push_back(obj); }
    T* get(size_t index) { return (index < pool.size()) ? pool.at(index) : nullptr; }
    size_t size() const { return pool.size(); }
    void remove(size_t index) {
        if (index < pool.size()) {
            delete pool[index];
            pool.erase(pool.begin() + index);
        }
    }
    std::vector<T*> getAll() const { return pool; }
    void clear() {
        for (T* obj : pool) delete obj;
        pool.clear();
    }
};

class GameManager {
private:
    ObjectPool<Question> questionPool;
    std::vector<Player> users;
    Player* currentUser;
    int currentIndex;
    GameMode currentMode;
    static int totalQuestionsLoaded;

public:
    GameManager();
    ~GameManager();

    static int getTotalLoaded();

    void loadQuestionsFromFile(const std::string& filename);
    void saveQuestionsToFile(const std::string& filename);
    void addQuestion(Question* q);
    void deleteQuestion(size_t index);
    std::vector<Question*> getAllQuestions() const;

    void loadUsersFromFile(const std::string& filename);
    void saveUsersToFile(const std::string& filename);
    std::vector<Player>& getAllUsers();
    void deleteUser(size_t index);

    Player* login(QString username, QString password);
    bool registerNewUser(QString username, QString password);
    Player* getCurrentUser();
    void logout();

    void setGameMode(GameMode mode);
    GameMode getGameMode() const;
    void resetGame();
    Question* getCurrentQuestion();
    bool nextQuestion();
    bool isEnd() const;
};