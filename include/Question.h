#pragma once
#include <QString>
#include <vector>

class Question {
protected:
    QString id;
    QString questionText;
    QString correctAnswer;
public:
    Question(QString qId, QString qText, QString correct);
    virtual ~Question() = 0; 
    
    QString getId() const;
    QString getQuestionText() const;
    QString getCorrectAnswer() const;
    bool checkAnswer(QString answer) const;
    virtual std::vector<QString> getOptions() const = 0;
};

// Hierarchical Inheritance: Question -> MultipleChoiceQuestion
class MultipleChoiceQuestion : public Question {
private:
    std::vector<QString> options;
public:
    MultipleChoiceQuestion(QString qId, QString qText, QString correct, std::vector<QString> opts);
    ~MultipleChoiceQuestion() override;
    std::vector<QString> getOptions() const override;
};

// Hierarchical Inheritance: Question -> TrueFalseQuestion
class TrueFalseQuestion : public Question {
public:
    TrueFalseQuestion(QString qId, QString qText, QString correct);
    ~TrueFalseQuestion() override;
    std::vector<QString> getOptions() const override;
};