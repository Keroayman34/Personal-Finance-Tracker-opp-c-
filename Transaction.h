#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include <ctime>

/**
 * Abstract base class representing a financial transaction.
 * Provides common attributes and interface for Income and Expense classes.
 */
class Transaction {
protected:
    double amount;
    std::string date;  // Format: YYYY-MM-DD

public:
    // Constructor
    Transaction(double amount, const std::string& date);
    
    // Virtual destructor for proper cleanup
    virtual ~Transaction() = default;
    
    // Pure virtual functions - must be implemented by derived classes
    virtual std::string getType() const = 0;
    
    // Getters
    double getAmount() const;
    std::string getDate() const;
    
    // Setters
    void setAmount(double amount);
    void setDate(const std::string& date);
    
    // Utility function to validate date format (YYYY-MM-DD)
    static bool isValidDate(const std::string& date);
    
    // Utility function to get current date as string
    static std::string getCurrentDate();
};

#endif // TRANSACTION_H
