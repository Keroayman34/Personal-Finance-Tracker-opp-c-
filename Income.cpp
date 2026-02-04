#include "Income.h"

Income::Income(double amount, const std::string& date, const std::string& source)
    : Transaction(amount, date), source(source) {
}

std::string Income::getType() const {
    return "Income";
}

std::string Income::getSource() const {
    return source;
}

void Income::setSource(const std::string& source) {
    this->source = source;
}
