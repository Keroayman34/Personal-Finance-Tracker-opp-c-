#include "ConsoleUI.h"
#include "Transaction.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <map>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <cstdlib>
#endif

ConsoleUI::ConsoleUI(FinanceManager& manager, FileManager& fileManager)
    : financeManager(manager), 
      reportGenerator(manager),
      fileManager(fileManager) {
}

void ConsoleUI::clearScreen() const {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void ConsoleUI::pause() const {
    std::cout << "\nPress Enter to continue...";
    std::cin.ignore();
    std::cin.get();
}

double ConsoleUI::getDoubleInput(const std::string& prompt) const {
    double value;
    std::cout << prompt;
    while (!(std::cin >> value) || value < 0) {
        std::cout << "Invalid input. Please enter a non-negative number: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cin.ignore();
    return value;
}

int ConsoleUI::getIntInput(const std::string& prompt) const {
    int value;
    std::cout << prompt;
    while (!(std::cin >> value) || value < 0) {
        std::cout << "Invalid input. Please enter a non-negative integer: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cin.ignore();
    return value;
}

std::string ConsoleUI::getStringInput(const std::string& prompt) const {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}

std::string ConsoleUI::getDateInput(const std::string& prompt) const {
    std::string date;
    while (true) {
        std::cout << prompt << " (YYYY-MM-DD, or press Enter for today): ";
        std::getline(std::cin, date);
        
        if (date.empty()) {
            return Transaction::getCurrentDate();
        }
        
        if (Transaction::isValidDate(date)) {
            return date;
        }
        
        std::cout << "Invalid date format. Please use YYYY-MM-DD format.\n";
    }
}

void ConsoleUI::displayMainMenu() const {
    clearScreen();
    std::cout << "========================================\n";
    std::cout << "   Personal Finance Tracker\n";
    std::cout << "========================================\n";
    std::cout << "1. Income Management\n";
    std::cout << "2. Expense Management\n";
    std::cout << "3. Budget Management\n";
    std::cout << "4. Reports\n";
    std::cout << "5. Save and Exit\n";
    std::cout << "========================================\n";
    std::cout << "Select an option: ";
}

void ConsoleUI::displayIncomeMenu() const {
    clearScreen();
    std::cout << "========================================\n";
    std::cout << "   Income Management\n";
    std::cout << "========================================\n";
    std::cout << "1. Add Income\n";
    std::cout << "2. Update Income\n";
    std::cout << "3. Delete Income\n";
    std::cout << "4. List All Incomes\n";
    std::cout << "5. Back to Main Menu\n";
    std::cout << "========================================\n";
    std::cout << "Select an option: ";
}

void ConsoleUI::displayExpenseMenu() const {
    clearScreen();
    std::cout << "========================================\n";
    std::cout << "   Expense Management\n";
    std::cout << "========================================\n";
    std::cout << "1. Add Expense\n";
    std::cout << "2. Update Expense\n";
    std::cout << "3. Delete Expense\n";
    std::cout << "4. List All Expenses\n";
    std::cout << "5. Back to Main Menu\n";
    std::cout << "========================================\n";
    std::cout << "Select an option: ";
}

void ConsoleUI::displayBudgetMenu() const {
    clearScreen();
    std::cout << "========================================\n";
    std::cout << "   Budget Management\n";
    std::cout << "========================================\n";
    std::cout << "1. Set Budget\n";
    std::cout << "2. Update Budget\n";
    std::cout << "3. Delete Budget\n";
    std::cout << "4. List All Budgets\n";
    std::cout << "5. View Budget Warnings\n";
    std::cout << "6. Back to Main Menu\n";
    std::cout << "========================================\n";
    std::cout << "Select an option: ";
}

void ConsoleUI::displayReportMenu() const {
    clearScreen();
    std::cout << "========================================\n";
    std::cout << "   Reports\n";
    std::cout << "========================================\n";
    std::cout << "1. Financial Summary\n";
    std::cout << "2. Expenses by Category\n";
    std::cout << "3. Budget Report\n";
    std::cout << "4. Date Range Report\n";
    std::cout << "5. Back to Main Menu\n";
    std::cout << "========================================\n";
    std::cout << "Select an option: ";
}

void ConsoleUI::handleAddIncome() {
    clearScreen();
    std::cout << "Add Income\n";
    std::cout << "----------\n";
    
    double amount = getDoubleInput("Amount: $");
    std::string date = getDateInput("Date");
    std::string source = getStringInput("Source: ");
    
    if (source.empty()) {
        source = "Unknown";
    }
    
    int id = financeManager.addIncome(amount, date, source);
    if (id >= 0) {
        std::cout << "\nIncome added successfully! ID: " << id << "\n";
    } else {
        std::cout << "\nError: Failed to add income.\n";
    }
    
    pause();
}

void ConsoleUI::handleUpdateIncome() {
    clearScreen();
    std::cout << "Update Income\n";
    std::cout << "-------------\n";
    
    int id = getIntInput("Enter Income ID to update: ");
    Income* income = financeManager.getIncome(id);
    
    if (!income) {
        std::cout << "\nError: Income with ID " << id << " not found.\n";
        pause();
        return;
    }
    
    std::cout << "\nCurrent Income Details:\n";
    std::cout << "Amount: $" << std::fixed << std::setprecision(2) << income->getAmount() << "\n";
    std::cout << "Date: " << income->getDate() << "\n";
    std::cout << "Source: " << income->getSource() << "\n\n";
    
    double amount = getDoubleInput("New Amount (or -1 to keep current): $");
    if (amount < 0) {
        amount = income->getAmount();
    }
    
    std::string date = getStringInput("New Date (YYYY-MM-DD, or press Enter to keep current): ");
    if (date.empty()) {
        date = income->getDate();
    } else if (!Transaction::isValidDate(date)) {
        std::cout << "Invalid date format. Keeping current date.\n";
        date = income->getDate();
    }
    
    std::string source = getStringInput("New Source (or press Enter to keep current): ");
    if (source.empty()) {
        source = income->getSource();
    }
    
    if (financeManager.updateIncome(id, amount, date, source)) {
        std::cout << "\nIncome updated successfully!\n";
    } else {
        std::cout << "\nError: Failed to update income.\n";
    }
    
    pause();
}

void ConsoleUI::handleDeleteIncome() {
    clearScreen();
    std::cout << "Delete Income\n";
    std::cout << "-------------\n";
    
    int id = getIntInput("Enter Income ID to delete: ");
    
    if (financeManager.deleteIncome(id)) {
        std::cout << "\nIncome deleted successfully!\n";
    } else {
        std::cout << "\nError: Income with ID " << id << " not found.\n";
    }
    
    pause();
}

void ConsoleUI::handleListIncomes() const {
    clearScreen();
    std::cout << "All Incomes\n";
    std::cout << "-----------\n\n";
    
    const auto& incomes = financeManager.getAllIncomes();
    
    if (incomes.empty()) {
        std::cout << "No incomes recorded.\n";
    } else {
        std::cout << std::left << std::setw(6) << "ID" 
                  << std::setw(12) << "Amount" 
                  << std::setw(12) << "Date" 
                  << std::setw(20) << "Source" << "\n";
        std::cout << std::string(50, '-') << "\n";
        
        for (size_t i = 0; i < incomes.size(); ++i) {
            std::cout << std::left << std::setw(6) << i
                      << "$" << std::fixed << std::setprecision(2) << std::setw(11) << incomes[i]->getAmount()
                      << std::setw(12) << incomes[i]->getDate()
                      << std::setw(20) << incomes[i]->getSource() << "\n";
        }
        
        std::cout << "\nTotal Income: $" << std::fixed << std::setprecision(2) 
                  << financeManager.getTotalIncome() << "\n";
    }
    
    pause();
}

void ConsoleUI::handleAddExpense() {
    clearScreen();
    std::cout << "Add Expense\n";
    std::cout << "-----------\n";
    
    double amount = getDoubleInput("Amount: $");
    std::string date = getDateInput("Date");
    std::string category = getStringInput("Category: ");
    
    if (category.empty()) {
        category = "Uncategorized";
    }
    
    int id = financeManager.addExpense(amount, date, category);
    if (id >= 0) {
        std::cout << "\nExpense added successfully! ID: " << id << "\n";
    } else {
        std::cout << "\nError: Failed to add expense.\n";
    }
    
    pause();
}

void ConsoleUI::handleUpdateExpense() {
    clearScreen();
    std::cout << "Update Expense\n";
    std::cout << "--------------\n";
    
    int id = getIntInput("Enter Expense ID to update: ");
    Expense* expense = financeManager.getExpense(id);
    
    if (!expense) {
        std::cout << "\nError: Expense with ID " << id << " not found.\n";
        pause();
        return;
    }
    
    std::cout << "\nCurrent Expense Details:\n";
    std::cout << "Amount: $" << std::fixed << std::setprecision(2) << expense->getAmount() << "\n";
    std::cout << "Date: " << expense->getDate() << "\n";
    std::cout << "Category: " << expense->getCategory() << "\n\n";
    
    double amount = getDoubleInput("New Amount (or -1 to keep current): $");
    if (amount < 0) {
        amount = expense->getAmount();
    }
    
    std::string date = getStringInput("New Date (YYYY-MM-DD, or press Enter to keep current): ");
    if (date.empty()) {
        date = expense->getDate();
    } else if (!Transaction::isValidDate(date)) {
        std::cout << "Invalid date format. Keeping current date.\n";
        date = expense->getDate();
    }
    
    std::string category = getStringInput("New Category (or press Enter to keep current): ");
    if (category.empty()) {
        category = expense->getCategory();
    }
    
    if (financeManager.updateExpense(id, amount, date, category)) {
        std::cout << "\nExpense updated successfully!\n";
    } else {
        std::cout << "\nError: Failed to update expense.\n";
    }
    
    pause();
}

void ConsoleUI::handleDeleteExpense() {
    clearScreen();
    std::cout << "Delete Expense\n";
    std::cout << "--------------\n";
    
    int id = getIntInput("Enter Expense ID to delete: ");
    
    if (financeManager.deleteExpense(id)) {
        std::cout << "\nExpense deleted successfully!\n";
    } else {
        std::cout << "\nError: Expense with ID " << id << " not found.\n";
    }
    
    pause();
}

void ConsoleUI::handleListExpenses() const {
    clearScreen();
    std::cout << "All Expenses\n";
    std::cout << "------------\n\n";
    
    const auto& expenses = financeManager.getAllExpenses();
    
    if (expenses.empty()) {
        std::cout << "No expenses recorded.\n";
    } else {
        std::cout << std::left << std::setw(6) << "ID" 
                  << std::setw(12) << "Amount" 
                  << std::setw(12) << "Date" 
                  << std::setw(20) << "Category" << "\n";
        std::cout << std::string(50, '-') << "\n";
        
        for (size_t i = 0; i < expenses.size(); ++i) {
            std::cout << std::left << std::setw(6) << i
                      << "$" << std::fixed << std::setprecision(2) << std::setw(11) << expenses[i]->getAmount()
                      << std::setw(12) << expenses[i]->getDate()
                      << std::setw(20) << expenses[i]->getCategory() << "\n";
        }
        
        std::cout << "\nTotal Expenses: $" << std::fixed << std::setprecision(2) 
                  << financeManager.getTotalExpenses() << "\n";
    }
    
    pause();
}

void ConsoleUI::handleSetBudget() {
    clearScreen();
    std::cout << "Set Budget\n";
    std::cout << "----------\n";
    
    std::string category = getStringInput("Category: ");
    if (category.empty()) {
        std::cout << "\nError: Category cannot be empty.\n";
        pause();
        return;
    }
    
    double limit = getDoubleInput("Spending Limit: $");
    
    if (financeManager.setBudget(category, limit)) {
        std::cout << "\nBudget set successfully!\n";
    } else {
        std::cout << "\nError: Budget for category '" << category << "' already exists. Use Update Budget instead.\n";
    }
    
    pause();
}

void ConsoleUI::handleUpdateBudget() {
    clearScreen();
    std::cout << "Update Budget\n";
    std::cout << "-------------\n";
    
    std::string category = getStringInput("Category: ");
    Budget* budget = financeManager.getBudget(category);
    
    if (!budget) {
        std::cout << "\nError: Budget for category '" << category << "' not found.\n";
        pause();
        return;
    }
    
    std::cout << "\nCurrent Budget Details:\n";
    std::cout << "Category: " << budget->getCategory() << "\n";
    std::cout << "Limit: $" << std::fixed << std::setprecision(2) << budget->getSpendingLimit() << "\n";
    std::cout << "Spent: $" << std::fixed << std::setprecision(2) << budget->getCurrentSpent() << "\n\n";
    
    double limit = getDoubleInput("New Spending Limit: $");
    
    if (financeManager.updateBudget(category, limit)) {
        std::cout << "\nBudget updated successfully!\n";
    } else {
        std::cout << "\nError: Failed to update budget.\n";
    }
    
    pause();
}

void ConsoleUI::handleDeleteBudget() {
    clearScreen();
    std::cout << "Delete Budget\n";
    std::cout << "-------------\n";
    
    std::string category = getStringInput("Category: ");
    
    if (financeManager.deleteBudget(category)) {
        std::cout << "\nBudget deleted successfully!\n";
    } else {
        std::cout << "\nError: Budget for category '" << category << "' not found.\n";
    }
    
    pause();
}

void ConsoleUI::handleListBudgets() const {
    clearScreen();
    std::cout << "All Budgets\n";
    std::cout << "-----------\n\n";
    
    const auto& budgets = financeManager.getAllBudgets();
    
    if (budgets.empty()) {
        std::cout << "No budgets set.\n";
    } else {
        std::cout << std::left << std::setw(20) << "Category" 
                  << std::setw(15) << "Limit" 
                  << std::setw(15) << "Spent" 
                  << std::setw(15) << "Remaining"
                  << std::setw(12) << "Used %" << "\n";
        std::cout << std::string(77, '-') << "\n";
        
        for (const auto& budget : budgets) {
            std::cout << std::left << std::setw(20) << budget->getCategory()
                      << "$" << std::fixed << std::setprecision(2) << std::setw(14) << budget->getSpendingLimit()
                      << "$" << std::setw(14) << budget->getCurrentSpent()
                      << "$" << std::setw(14) << budget->getRemaining()
                      << std::setw(12) << std::fixed << std::setprecision(1) << budget->getPercentageUsed() << "%\n";
        }
    }
    
    pause();
}

void ConsoleUI::handleBudgetWarnings() const {
    clearScreen();
    std::cout << "Budget Warnings (>= 80% used)\n";
    std::cout << "-----------------------------\n\n";
    
    auto warnings = financeManager.getBudgetsWithWarnings(80.0);
    
    if (warnings.empty()) {
        std::cout << "No budget warnings. All budgets are within limits.\n";
    } else {
        std::cout << std::left << std::setw(20) << "Category" 
                  << std::setw(15) << "Limit" 
                  << std::setw(15) << "Spent" 
                  << std::setw(15) << "Used %"
                  << std::setw(12) << "Status" << "\n";
        std::cout << std::string(77, '-') << "\n";
        
        for (auto* budget : warnings) {
            std::string status = budget->isExceeded() ? "EXCEEDED" : "WARNING";
            std::cout << std::left << std::setw(20) << budget->getCategory()
                      << "$" << std::fixed << std::setprecision(2) << std::setw(14) << budget->getSpendingLimit()
                      << "$" << std::setw(14) << budget->getCurrentSpent()
                      << std::setw(15) << std::fixed << std::setprecision(1) << budget->getPercentageUsed() << "%"
                      << std::setw(12) << status << "\n";
        }
    }
    
    pause();
}

void ConsoleUI::handleFinancialSummary() const {
    clearScreen();
    std::cout << "Financial Summary\n";
    std::cout << "----------------\n\n";
    
    auto summary = reportGenerator.generateSummary();
    
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Total Income:    $" << std::setw(15) << summary.totalIncome << "\n";
    std::cout << "Total Expenses:  $" << std::setw(15) << summary.totalExpenses << "\n";
    std::cout << std::string(35, '-') << "\n";
    std::cout << "Net Balance:     $" << std::setw(15) << summary.netBalance << "\n";
    
    if (summary.netBalance >= 0) {
        std::cout << "\nStatus: Positive balance\n";
    } else {
        std::cout << "\nStatus: Negative balance (deficit)\n";
    }
    
    pause();
}

void ConsoleUI::handleExpensesByCategory() const {
    clearScreen();
    std::cout << "Expenses by Category\n";
    std::cout << "--------------------\n\n";
    
    auto categoryMap = reportGenerator.getExpensesByCategory();
    
    if (categoryMap.empty()) {
        std::cout << "No expenses recorded.\n";
    } else {
        std::cout << std::left << std::setw(25) << "Category" << "Amount\n";
        std::cout << std::string(40, '-') << "\n";
        
        double total = 0.0;
        for (const auto& pair : categoryMap) {
            std::cout << std::left << std::setw(25) << pair.first
                      << "$" << std::fixed << std::setprecision(2) << pair.second << "\n";
            total += pair.second;
        }
        
        std::cout << std::string(40, '-') << "\n";
        std::cout << std::left << std::setw(25) << "Total" 
                  << "$" << std::fixed << std::setprecision(2) << total << "\n";
    }
    
    pause();
}

void ConsoleUI::handleBudgetReport() const {
    clearScreen();
    std::cout << "Budget Report\n";
    std::cout << "-------------\n\n";
    
    auto reports = reportGenerator.generateBudgetReport();
    
    if (reports.empty()) {
        std::cout << "No budgets set.\n";
    } else {
        std::cout << std::left << std::setw(20) << "Category" 
                  << std::setw(15) << "Limit" 
                  << std::setw(15) << "Spent" 
                  << std::setw(15) << "Remaining"
                  << std::setw(12) << "Used %"
                  << std::setw(12) << "Status" << "\n";
        std::cout << std::string(89, '-') << "\n";
        
        for (const auto& report : reports) {
            std::string status = report.exceeded ? "EXCEEDED" : "OK";
            std::cout << std::left << std::setw(20) << report.category
                      << "$" << std::fixed << std::setprecision(2) << std::setw(14) << report.limit
                      << "$" << std::setw(14) << report.spent
                      << "$" << std::setw(14) << report.remaining
                      << std::setw(12) << std::fixed << std::setprecision(1) << report.percentageUsed << "%"
                      << std::setw(12) << status << "\n";
        }
    }
    
    pause();
}

void ConsoleUI::handleDateRangeReport() const {
    clearScreen();
    std::cout << "Date Range Report\n";
    std::cout << "-----------------\n\n";
    
    std::string startDate = getDateInput("Start Date");
    std::string endDate = getDateInput("End Date");
    
    if (startDate > endDate) {
        std::cout << "\nError: Start date must be before or equal to end date.\n";
        pause();
        return;
    }
    
    auto summary = reportGenerator.generateSummary(startDate, endDate);
    
    std::cout << "\nFinancial Summary (" << startDate << " to " << endDate << ")\n";
    std::cout << std::string(50, '-') << "\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Total Income:    $" << std::setw(15) << summary.totalIncome << "\n";
    std::cout << "Total Expenses:  $" << std::setw(15) << summary.totalExpenses << "\n";
    std::cout << std::string(35, '-') << "\n";
    std::cout << "Net Balance:     $" << std::setw(15) << summary.netBalance << "\n";
    
    pause();
}

void ConsoleUI::run() {
    // Load data on startup
    if (fileManager.loadData(financeManager)) {
        std::cout << "Data loaded successfully.\n";
    } else {
        std::cout << "Starting with empty data.\n";
    }
    pause();
    
    bool running = true;
    
    while (running) {
        displayMainMenu();
        int choice = getIntInput("");
        
        switch (choice) {
            case 1: { // Income Management
                bool inIncomeMenu = true;
                while (inIncomeMenu) {
                    displayIncomeMenu();
                    int incomeChoice = getIntInput("");
                    switch (incomeChoice) {
                        case 1: handleAddIncome(); break;
                        case 2: handleUpdateIncome(); break;
                        case 3: handleDeleteIncome(); break;
                        case 4: handleListIncomes(); break;
                        case 5: inIncomeMenu = false; break;
                        default: std::cout << "Invalid option.\n"; pause(); break;
                    }
                }
                break;
            }
            case 2: { // Expense Management
                bool inExpenseMenu = true;
                while (inExpenseMenu) {
                    displayExpenseMenu();
                    int expenseChoice = getIntInput("");
                    switch (expenseChoice) {
                        case 1: handleAddExpense(); break;
                        case 2: handleUpdateExpense(); break;
                        case 3: handleDeleteExpense(); break;
                        case 4: handleListExpenses(); break;
                        case 5: inExpenseMenu = false; break;
                        default: std::cout << "Invalid option.\n"; pause(); break;
                    }
                }
                break;
            }
            case 3: { // Budget Management
                bool inBudgetMenu = true;
                while (inBudgetMenu) {
                    displayBudgetMenu();
                    int budgetChoice = getIntInput("");
                    switch (budgetChoice) {
                        case 1: handleSetBudget(); break;
                        case 2: handleUpdateBudget(); break;
                        case 3: handleDeleteBudget(); break;
                        case 4: handleListBudgets(); break;
                        case 5: handleBudgetWarnings(); break;
                        case 6: inBudgetMenu = false; break;
                        default: std::cout << "Invalid option.\n"; pause(); break;
                    }
                }
                break;
            }
            case 4: { // Reports
                bool inReportMenu = true;
                while (inReportMenu) {
                    displayReportMenu();
                    int reportChoice = getIntInput("");
                    switch (reportChoice) {
                        case 1: handleFinancialSummary(); break;
                        case 2: handleExpensesByCategory(); break;
                        case 3: handleBudgetReport(); break;
                        case 4: handleDateRangeReport(); break;
                        case 5: inReportMenu = false; break;
                        default: std::cout << "Invalid option.\n"; pause(); break;
                    }
                }
                break;
            }
            case 5: // Save and Exit
                if (fileManager.saveData(financeManager)) {
                    std::cout << "\nData saved successfully. Goodbye!\n";
                } else {
                    std::cout << "\nWarning: Failed to save data.\n";
                }
                running = false;
                break;
            default:
                std::cout << "Invalid option. Please try again.\n";
                pause();
                break;
        }
    }
}
