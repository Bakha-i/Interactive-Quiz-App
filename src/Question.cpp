#include "../include/Question.h"

Question::Question(QString qId, QString qText, QString correct) 
    : id(qId), questionText(qText), correctAnswer(correct) {}

Question::~Question() {}

QString Question::getId() const { return id; }
QString Question::getQuestionText() const { return questionText; }
QString Question::getCorrectAnswer() const { return correctAnswer; }
bool Question::checkAnswer(QString answer) const { return answer == correctAnswer; }

MultipleChoiceQuestion::MultipleChoiceQuestion(QString qId, QString qText, QString correct, std::vector<QString> opts) 
    : Question(qId, qText, correct), options(opts) {}

MultipleChoiceQuestion::~MultipleChoiceQuestion() {}

std::vector<QString> MultipleChoiceQuestion::getOptions() const { return options; }

TrueFalseQuestion::TrueFalseQuestion(QString qId, QString qText, QString correct)
    : Question(qId, qText, correct) {}

TrueFalseQuestion::~TrueFalseQuestion() {}

std::vector<QString> TrueFalseQuestion::getOptions() const { 
    return {"True", "False", "-", "-"}; 
}