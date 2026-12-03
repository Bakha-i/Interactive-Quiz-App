#pragma once
#include <QString>
#include <vector>

class IShopCustomer {
public:
    virtual bool spendCoins(int amount) = 0;
    virtual ~IShopCustomer() = default;
};

class Player : public IShopCustomer {
private:
    QString username;
    QString password;
    bool isAdminRole;
    int coins;
    int rank;
    std::vector<QString> passedQuestions;
    std::vector<QString> achievements;

public:
    Player();
    Player(QString u, QString p, bool admin = false, int c = 0, int r = 1);
    ~Player();

    void operator+=(int earnedCoins);
    void operator++(int); 
    
    void addCoins(int amount);
    void addCoins(int amount, double bonusMultiplier);
    void setUsername(QString u);
    void setPassword(QString p);
    QString getRankTitle() const; 

    bool spendCoins(int amount) override;

    QString getUsername() const;
    QString getPassword() const;
    bool isAdmin() const;
    int getCoins() const;
    int getRank() const;
    
    std::vector<QString> getPassedQuestions() const;
    void setCoins(int c);
    void setRank(int r);
    void resetProgress();
    
    bool hasPassedQuestion(QString qId) const;
    void addPassedQuestion(QString qId);
    void clearPassedQuestions();

    void addAchievement(QString achievement);
    bool hasAchievement(QString achievement) const;
    QString getAchievementsString() const;
};