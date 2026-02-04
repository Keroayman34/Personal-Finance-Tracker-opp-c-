#ifndef INCOME_H
#define INCOME_H

#include "Transaction.h"
#include <string>

/**
 * Represents an income transaction.
 * Inherits from Transaction and adds a source field.
 */
class Income : public Transaction {
private:
    std::string source;

public:
    // Constructor
    Income(double amount, const std::string& date, const std::string& source);
    
    // Override virtual function
    std::string getType() const override;
    
    // Getters
    std::string getSource() const;
    
    // Setters
    void setSource(const std::string& source);
};

#endif // INCOME_H
