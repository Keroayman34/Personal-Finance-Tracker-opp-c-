#include "FileManager.h"
#include "Income.h"
#include "Expense.h"
#include "Budget.h"
#include <fstream>
#include <sstream>
#include <iostream>

FileManager::FileManager(const std::string& filename) 
    : filename(filename) {
}

bool FileManager::parseIncomeLine(const std::string& line, double& amount, std::string& date, std::string& source) const {
    std::istringstream iss(line);
    std::string token;
    
    // Format: amount|date|source
    if (!std::getline(iss, token, '|')) return false;
    amount = std::stod(token);
    
    if (!std::getline(iss, token, '|')) return false;
    date = token;
    
    if (!std::getline(iss, token, '|')) return false;
    source = token;
    
    return true;
}

bool FileManager::parseExpenseLine(const std::string& line, double& amount, std::string& date, std::string& category) const {
    std::istringstream iss(line);
    std::string token;
    
    // Format: amount|date|category
    if (!std::getline(iss, token, '|')) return false;
    amount = std::stod(token);
    
    if (!std::getline(iss, token, '|')) return false;
    date = token;
    
    if (!std::getline(iss, token, '|')) return false;
    category = token;
    
    return true;
}

bool FileManager::parseBudgetLine(const std::string& line, std::string& category, double& limit, double& spent) const {
    std::istringstream iss(line);
    std::string token;
    
    // Format: category|limit|spent
    if (!std::getline(iss, token, '|')) return false;
    category = token;
    
    if (!std::getline(iss, token, '|')) return false;
    limit = std::stod(token);
    
    if (!std::getline(iss, token, '|')) return false;
    spent = std::stod(token);
    
    return true;
}

bool FileManager::saveData(const FinanceManager& manager) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    try {
        // Save incomes
        file << "[INCOMES]\n";
        const auto& incomes = manager.getAllIncomes();
        for (const auto& income : incomes) {
            file << income->getAmount() << "|"
                 << income->getDate() << "|"
                 << income->getSource() << "\n";
        }
        
        // Save expenses
        file << "[EXPENSES]\n";
        const auto& expenses = manager.getAllExpenses();
        for (const auto& expense : expenses) {
            file << expense->getAmount() << "|"
                 << expense->getDate() << "|"
                 << expense->getCategory() << "\n";
        }
        
        // Save budgets
        file << "[BUDGETS]\n";
        const auto& budgets = manager.getAllBudgets();
        for (const auto& budget : budgets) {
            file << budget->getCategory() << "|"
                 << budget->getSpendingLimit() << "|"
                 << budget->getCurrentSpent() << "\n";
        }
        
        file.close();
        return true;
    } catch (...) {
        file.close();
        return false;
    }
}

bool FileManager::loadData(FinanceManager& manager) const {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false; // File doesn't exist yet, which is okay for first run
    }
    
    try {
        std::vector<std::unique_ptr<Income>> incomes;
        std::vector<std::unique_ptr<Expense>> expenses;
        std::vector<std::unique_ptr<Budget>> budgets;
        
        std::string line;
        std::string currentSection;
        
        while (std::getline(file, line)) {
            // Skip empty lines
            if (line.empty()) continue;
            
            // Check for section headers
            if (line == "[INCOMES]") {
                currentSection = "INCOMES";
                continue;
            } else if (line == "[EXPENSES]") {
                currentSection = "EXPENSES";
                continue;
            } else if (line == "[BUDGETS]") {
                currentSection = "BUDGETS";
                continue;
            }
            
            // Parse based on current section
            if (currentSection == "INCOMES") {
                double amount;
                std::string date, source;
                if (parseIncomeLine(line, amount, date, source)) {
                    incomes.push_back(std::make_unique<Income>(amount, date, source));
                }
            } else if (currentSection == "EXPENSES") {
                double amount;
                std::string date, category;
                if (parseExpenseLine(line, amount, date, category)) {
                    expenses.push_back(std::make_unique<Expense>(amount, date, category));
                }
            } else if (currentSection == "BUDGETS") {
                std::string category;
                double limit, spent;
                if (parseBudgetLine(line, category, limit, spent)) {
                    budgets.push_back(std::make_unique<Budget>(category, limit, spent));
                }
            }
        }
        
        file.close();
        
        // Load data into manager
        manager.setIncomes(incomes);
        manager.setExpenses(expenses);
        manager.setBudgets(budgets);
        
        return true;
    } catch (...) {
        file.close();
        return false;
    }
}

std::string FileManager::getFilename() const {
    return filename;
}

void FileManager::setFilename(const std::string& filename) {
    this->filename = filename;
}
