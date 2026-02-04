#ifndef FINANCEMANAGER_H
#define FINANCEMANAGER_H

#include "Transaction.h"
#include "Income.h"
#include "Expense.h"
#include "Budget.h"
#include <vector>
#include <memory>
#include <string>

/**
 * Core business logic class that manages all financial data.
 * Provides operations for incomes, expenses, and budgets.
 * Does not perform any input/output operations.
 */
class FinanceManager {
private:
    std::vector<std::unique_ptr<Income>> incomes;
    std::vector<std::unique_ptr<Expense>> expenses;
    std::vector<std::unique_ptr<Budget>> budgets;
    
    // Helper methods
    void updateBudgetSpending();
    int findIncomeIndex(int id) const;
    int findExpenseIndex(int id) const;
    int findBudgetIndex(const std::string& category) const;

public:
    FinanceManager();
    ~FinanceManager();
    
    // Income operations
    int addIncome(double amount, const std::string& date, const std::string& source);
    bool updateIncome(int id, double amount, const std::string& date, const std::string& source);
    bool deleteIncome(int id);
    const std::vector<std::unique_ptr<Income>>& getAllIncomes() const;
    Income* getIncome(int id) const;
    int getIncomeCount() const;
    
    // Expense operations
    int addExpense(double amount, const std::string& date, const std::string& category);
    bool updateExpense(int id, double amount, const std::string& date, const std::string& category);
    bool deleteExpense(int id);
    const std::vector<std::unique_ptr<Expense>>& getAllExpenses() const;
    Expense* getExpense(int id) const;
    int getExpenseCount() const;
    
    // Budget operations
    bool setBudget(const std::string& category, double spendingLimit);
    bool updateBudget(const std::string& category, double spendingLimit);
    bool deleteBudget(const std::string& category);
    Budget* getBudget(const std::string& category) const;
    const std::vector<std::unique_ptr<Budget>>& getAllBudgets() const;
    std::vector<Budget*> getBudgetsWithWarnings(double warningThreshold = 80.0) const;
    
    // Calculation methods
    double getTotalIncome() const;
    double getTotalExpenses() const;
    double getNetBalance() const;
    double getExpensesByCategory(const std::string& category) const;
    
    // Data management (for FileManager)
    void clearAllData();
    void setIncomes(const std::vector<std::unique_ptr<Income>>& incomeList);
    void setExpenses(const std::vector<std::unique_ptr<Expense>>& expenseList);
    void setBudgets(const std::vector<std::unique_ptr<Budget>>& budgetList);
    
    // Get data for persistence (create copies)
    std::vector<std::unique_ptr<Income>> getIncomesCopy() const;
    std::vector<std::unique_ptr<Expense>> getExpensesCopy() const;
    std::vector<std::unique_ptr<Budget>> getBudgetsCopy() const;
};

#endif // FINANCEMANAGER_H
