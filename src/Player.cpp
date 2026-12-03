#include "../include/Player.h"

Player::Player() : username(""), password(""), isAdminRole(false), coins(0), rank(1) {}

Player::Player(QString u, QString p, bool admin, int c, int r) 
    : username(u), password(p), isAdminRole(admin), coins(c), rank(r) {}

Player::~Player() {}

void Player::operator+=(int earnedCoins) {
    addCoins(earnedCoins);
}

// Postfix operator overloading implementation
void Player::operator++(int) {
    this->rank++; // Simply increases the player's rank
}

void Player::addCoins(int amount) {
    this->coins += amount;
    if (this->coins >= 100 * rank) {
        this->rank++;
    }
}

// Function Overloading implementation
void Player::addCoins(int amount, double bonusMultiplier) {
    addCoins(static_cast<int>(amount * bonusMultiplier));
}

bool Player::spendCoins(int amount) {
    if (this->coins >= amount) {
        this->coins -= amount;
        return true;
    }
    return false;
}

void Player::setUsername(QString u) { username = u; }

void Player::setPassword(QString p) { password = p; }

QString Player::getRankTitle() const {
    if (rank == 1) return "Novice 🥚";
    if (rank == 2) return "Apprentice 🐣";
    if (rank == 3) return "Scholar 🐥";
    if (rank == 4) return "Master 🦅";
    return "Grandmaster 👑"; // Rank 5 and above
}


QString Player::getUsername() const { return username; }
QString Player::getPassword() const { return password; }
bool Player::isAdmin() const { return isAdminRole; }
int Player::getCoins() const { return coins; }
int Player::getRank() const { return rank; }

std::vector<QString> Player::getPassedQuestions() const { return passedQuestions; }

void Player::setCoins(int c) { coins = c; }
void Player::setRank(int r) { rank = r; }

void Player::resetProgress() {
    coins = 0;
    rank = 1;
    clearPassedQuestions();
    achievements.clear();
}

bool Player::hasPassedQuestion(QString qId) const {
    for (const auto& id : passedQuestions) {
        if (id == qId) return true;
    }
    return false;
}

void Player::addPassedQuestion(QString qId) {
    if (!hasPassedQuestion(qId)) {
        passedQuestions.push_back(qId);
    }
}

void Player::clearPassedQuestions() { passedQuestions.clear(); }

void Player::addAchievement(QString achievement) {
    if (!hasAchievement(achievement)) {
        achievements.push_back(achievement);
    }
}

bool Player::hasAchievement(QString achievement) const {
    for (const auto& ach : achievements) {
        if (ach == achievement) return true;
    }
    return false;
}

QString Player::getAchievementsString() const {
    QString result = "";
    for (const auto& ach : achievements) {
        result += ach + ", ";
    }
    return result.isEmpty() ? "None" : result;
}