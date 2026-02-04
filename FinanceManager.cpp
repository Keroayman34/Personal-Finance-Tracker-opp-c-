#include "FinanceManager.h"
#include <algorithm>
#include <cmath>

FinanceManager::FinanceManager() {
}

FinanceManager::~FinanceManager() {
    // Smart pointers will handle cleanup automatically
}

void FinanceManager::updateBudgetSpending() {
    // Reset all budget spending
    for (auto& budget : budgets) {
        budget->resetSpending();
    }
    
    // Recalculate spending for each category
    for (const auto& expense : expenses) {
        Budget* budget = getBudget(expense->getCategory());
        if (budget) {
            budget->addExpense(expense->getAmount());
        }
    }
}

int FinanceManager::findIncomeIndex(int id) const {
    if (id < 0 || id >= static_cast<int>(incomes.size())) {
        return -1;
    }
    return id;
}

int FinanceManager::findExpenseIndex(int id) const {
    if (id < 0 || id >= static_cast<int>(expenses.size())) {
        return -1;
    }
    return id;
}

int FinanceManager::findBudgetIndex(const std::string& category) const {
    for (size_t i = 0; i < budgets.size(); ++i) {
        if (budgets[i]->getCategory() == category) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// Income operations
int FinanceManager::addIncome(double amount, const std::string& date, const std::string& source) {
    if (amount < 0) {
        return -1; // Invalid amount
    }
    
    auto income = std::make_unique<Income>(amount, date, source);
    int id = static_cast<int>(incomes.size());
    incomes.push_back(std::move(income));
    return id;
}

bool FinanceManager::updateIncome(int id, double amount, const std::string& date, const std::string& source) {
    int index = findIncomeIndex(id);
    if (index == -1 || amount < 0) {
        return false;
    }
    
    incomes[index]->setAmount(amount);
    incomes[index]->setDate(date);
    incomes[index]->setSource(source);
    return true;
}

bool FinanceManager::deleteIncome(int id) {
    int index = findIncomeIndex(id);
    if (index == -1) {
        return false;
    }
    
    incomes.erase(incomes.begin() + index);
    return true;
}

const std::vector<std::unique_ptr<Income>>& FinanceManager::getAllIncomes() const {
    return incomes;
}

Income* FinanceManager::getIncome(int id) const {
    int index = findIncomeIndex(id);
    if (index == -1) {
        return nullptr;
    }
    return incomes[index].get();
}

int FinanceManager::getIncomeCount() const {
    return static_cast<int>(incomes.size());
}

// Expense operations
int FinanceManager::addExpense(double amount, const std::string& date, const std::string& category) {
    if (amount < 0) {
        return -1; // Invalid amount
    }
    
    auto expense = std::make_unique<Expense>(amount, date, category);
    int id = static_cast<int>(expenses.size());
    expenses.push_back(std::move(expense));
    
    // Update budget if exists
    Budget* budget = getBudget(category);
    if (budget) {
        budget->addExpense(amount);
    }
    
    return id;
}

bool FinanceManager::updateExpense(int id, double amount, const std::string& date, const std::string& category) {
    int index = findExpenseIndex(id);
    if (index == -1 || amount < 0) {
        return false;
    }
    
    std::string oldCategory = expenses[index]->getCategory();
    double oldAmount = expenses[index]->getAmount();
    
    expenses[index]->setAmount(amount);
    expenses[index]->setDate(date);
    expenses[index]->setCategory(category);
    
    // Update budgets
    updateBudgetSpending();
    
    return true;
}

bool FinanceManager::deleteExpense(int id) {
    int index = findExpenseIndex(id);
    if (index == -1) {
        return false;
    }
    
    expenses.erase(expenses.begin() + index);
    
    // Update budgets
    updateBudgetSpending();
    
    return true;
}

const std::vector<std::unique_ptr<Expense>>& FinanceManager::getAllExpenses() const {
    return expenses;
}

Expense* FinanceManager::getExpense(int id) const {
    int index = findExpenseIndex(id);
    if (index == -1) {
        return nullptr;
    }
    return expenses[index].get();
}

int FinanceManager::getExpenseCount() const {
    return static_cast<int>(expenses.size());
}

// Budget operations
bool FinanceManager::setBudget(const std::string& category, double spendingLimit) {
    if (spendingLimit < 0) {
        return false;
    }
    
    // Check if budget already exists
    if (findBudgetIndex(category) != -1) {
        return false; // Budget already exists, use updateBudget instead
    }
    
    auto budget = std::make_unique<Budget>(category, spendingLimit);
    
    // Calculate current spending for this category
    double currentSpent = getExpensesByCategory(category);
    budget->setCurrentSpent(currentSpent);
    
    budgets.push_back(std::move(budget));
    return true;
}

bool FinanceManager::updateBudget(const std::string& category, double spendingLimit) {
    if (spendingLimit < 0) {
        return false;
    }
    
    int index = findBudgetIndex(category);
    if (index == -1) {
        return false;
    }
    
    budgets[index]->setSpendingLimit(spendingLimit);
    updateBudgetSpending();
    return true;
}

bool FinanceManager::deleteBudget(const std::string& category) {
    int index = findBudgetIndex(category);
    if (index == -1) {
        return false;
    }
    
    budgets.erase(budgets.begin() + index);
    return true;
}

Budget* FinanceManager::getBudget(const std::string& category) const {
    int index = findBudgetIndex(category);
    if (index == -1) {
        return nullptr;
    }
    return budgets[index].get();
}

const std::vector<std::unique_ptr<Budget>>& FinanceManager::getAllBudgets() const {
    return budgets;
}

std::vector<Budget*> FinanceManager::getBudgetsWithWarnings(double warningThreshold) const {
    std::vector<Budget*> warnings;
    for (const auto& budget : budgets) {
        if (budget->getPercentageUsed() >= warningThreshold) {
            warnings.push_back(budget.get());
        }
    }
    return warnings;
}

// Calculation methods
double FinanceManager::getTotalIncome() const {
    double total = 0.0;
    for (const auto& income : incomes) {
        total += income->getAmount();
    }
    return total;
}

double FinanceManager::getTotalExpenses() const {
    double total = 0.0;
    for (const auto& expense : expenses) {
        total += expense->getAmount();
    }
    return total;
}

double FinanceManager::getNetBalance() const {
    return getTotalIncome() - getTotalExpenses();
}

double FinanceManager::getExpensesByCategory(const std::string& category) const {
    double total = 0.0;
    for (const auto& expense : expenses) {
        if (expense->getCategory() == category) {
            total += expense->getAmount();
        }
    }
    return total;
}

// Data management
void FinanceManager::clearAllData() {
    incomes.clear();
    expenses.clear();
    budgets.clear();
}

void FinanceManager::setIncomes(const std::vector<std::unique_ptr<Income>>& incomeList) {
    incomes.clear();
    for (const auto& income : incomeList) {
        incomes.push_back(std::make_unique<Income>(
            income->getAmount(),
            income->getDate(),
            income->getSource()
        ));
    }
}

void FinanceManager::setExpenses(const std::vector<std::unique_ptr<Expense>>& expenseList) {
    expenses.clear();
    for (const auto& expense : expenseList) {
        expenses.push_back(std::make_unique<Expense>(
            expense->getAmount(),
            expense->getDate(),
            expense->getCategory()
        ));
    }
    updateBudgetSpending();
}

void FinanceManager::setBudgets(const std::vector<std::unique_ptr<Budget>>& budgetList) {
    budgets.clear();
    for (const auto& budget : budgetList) {
        budgets.push_back(std::make_unique<Budget>(
            budget->getCategory(),
            budget->getSpendingLimit(),
            budget->getCurrentSpent()
        ));
    }
}

std::vector<std::unique_ptr<Income>> FinanceManager::getIncomesCopy() const {
    std::vector<std::unique_ptr<Income>> copy;
    for (const auto& income : incomes) {
        copy.push_back(std::make_unique<Income>(
            income->getAmount(),
            income->getDate(),
            income->getSource()
        ));
    }
    return copy;
}

std::vector<std::unique_ptr<Expense>> FinanceManager::getExpensesCopy() const {
    std::vector<std::unique_ptr<Expense>> copy;
    for (const auto& expense : expenses) {
        copy.push_back(std::make_unique<Expense>(
            expense->getAmount(),
            expense->getDate(),
            expense->getCategory()
        ));
    }
    return copy;
}

std::vector<std::unique_ptr<Budget>> FinanceManager::getBudgetsCopy() const {
    std::vector<std::unique_ptr<Budget>> copy;
    for (const auto& budget : budgets) {
        copy.push_back(std::make_unique<Budget>(
            budget->getCategory(),
            budget->getSpendingLimit(),
            budget->getCurrentSpent()
        ));
    }
    return copy;
}
