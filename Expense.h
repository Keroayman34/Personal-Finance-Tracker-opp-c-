#ifndef EXPENSE_H
#define EXPENSE_H

#include "Transaction.h"
#include <string>

/**
 * Represents an expense transaction.
 * Inherits from Transaction and adds a category field.
 */
class Expense : public Transaction {
private:
    std::string category;

public:
    // Constructor
    Expense(double amount, const std::string& date, const std::string& category);
    
    // Override virtual function
    std::string getType() const override;
    
    // Getters
    std::string getCategory() const;
    
    // Setters
    void setCategory(const std::string& category);
};

#endif // EXPENSE_H
