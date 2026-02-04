#include "Budget.h"
#include <algorithm>

Budget::Budget(const std::string& category, double spendingLimit)
    : category(category), spendingLimit(spendingLimit), currentSpent(0.0) {
}

Budget::Budget(const std::string& category, double spendingLimit, double currentSpent)
    : category(category), spendingLimit(spendingLimit), currentSpent(currentSpent) {
}

std::string Budget::getCategory() const {
    return category;
}

double Budget::getSpendingLimit() const {
    return spendingLimit;
}

double Budget::getCurrentSpent() const {
    return currentSpent;
}

double Budget::getRemaining() const {
    return std::max(0.0, spendingLimit - currentSpent);
}

double Budget::getPercentageUsed() const {
    if (spendingLimit <= 0) return 0.0;
    return (currentSpent / spendingLimit) * 100.0;
}

bool Budget::isExceeded() const {
    return currentSpent > spendingLimit;
}

void Budget::setCategory(const std::string& category) {
    this->category = category;
}

void Budget::setSpendingLimit(double limit) {
    this->spendingLimit = limit;
}

void Budget::setCurrentSpent(double spent) {
    this->currentSpent = std::max(0.0, spent);
}

void Budget::addExpense(double amount) {
    if (amount > 0) {
        currentSpent += amount;
    }
}

void Budget::resetSpending() {
    currentSpent = 0.0;
}
