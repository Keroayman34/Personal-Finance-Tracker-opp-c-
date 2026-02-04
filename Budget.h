#ifndef BUDGET_H
#define BUDGET_H

#include <string>

/**
 * Represents a budget for a specific category.
 * Tracks spending limit and current spent amount.
 */
class Budget {
private:
    std::string category;
    double spendingLimit;
    double currentSpent;

public:
    // Constructor
    Budget(const std::string& category, double spendingLimit);
    Budget(const std::string& category, double spendingLimit, double currentSpent);
    
    // Getters
    std::string getCategory() const;
    double getSpendingLimit() const;
    double getCurrentSpent() const;
    double getRemaining() const;
    double getPercentageUsed() const;
    bool isExceeded() const;
    
    // Setters
    void setCategory(const std::string& category);
    void setSpendingLimit(double limit);
    void setCurrentSpent(double spent);
    
    // Methods to update spending
    void addExpense(double amount);
    void resetSpending();
};

#endif // BUDGET_H
