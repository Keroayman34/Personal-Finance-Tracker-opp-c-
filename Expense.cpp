#include "Expense.h"

Expense::Expense(double amount, const std::string& date, const std::string& category)
    : Transaction(amount, date), category(category) {
}

std::string Expense::getType() const {
    return "Expense";
}

std::string Expense::getCategory() const {
    return category;
}

void Expense::setCategory(const std::string& category) {
    this->category = category;
}
