#ifndef CONSOLEUI_H
#define CONSOLEUI_H

#include "FinanceManager.h"
#include "ReportGenerator.h"
#include "FileManager.h"
#include <string>

/**
 * Handles all user interface operations.
 * Displays menus, reads input, and displays results.
 * Does not store any business data.
 */
class ConsoleUI {
private:
    FinanceManager& financeManager;
    ReportGenerator reportGenerator;
    FileManager& fileManager;
    
    // Input helpers
    double getDoubleInput(const std::string& prompt) const;
    int getIntInput(const std::string& prompt) const;
    std::string getStringInput(const std::string& prompt) const;
    std::string getDateInput(const std::string& prompt) const;
    void pause() const;
    void clearScreen() const;
    
    // Menu displays
    void displayMainMenu() const;
    void displayIncomeMenu() const;
    void displayExpenseMenu() const;
    void displayBudgetMenu() const;
    void displayReportMenu() const;
    
    // Income operations
    void handleAddIncome();
    void handleUpdateIncome();
    void handleDeleteIncome();
    void handleListIncomes() const;
    
    // Expense operations
    void handleAddExpense();
    void handleUpdateExpense();
    void handleDeleteExpense();
    void handleListExpenses() const;
    
    // Budget operations
    void handleSetBudget();
    void handleUpdateBudget();
    void handleDeleteBudget();
    void handleListBudgets() const;
    void handleBudgetWarnings() const;
    
    // Report operations
    void handleFinancialSummary() const;
    void handleExpensesByCategory() const;
    void handleBudgetReport() const;
    void handleDateRangeReport() const;

public:
    // Constructor
    ConsoleUI(FinanceManager& manager, FileManager& fileManager);
    
    // Main run method
    void run();
};

#endif // CONSOLEUI_H
