#include "ReportGenerator.h"
#include <algorithm>

ReportGenerator::ReportGenerator(const FinanceManager& manager) 
    : financeManager(manager) {
}

bool ReportGenerator::isDateInRange(const std::string& date, const std::string& startDate, const std::string& endDate) const {
    // Simple string comparison works for YYYY-MM-DD format
    return date >= startDate && date <= endDate;
}

ReportGenerator::FinancialSummary ReportGenerator::generateSummary() const {
    FinancialSummary summary;
    summary.totalIncome = financeManager.getTotalIncome();
    summary.totalExpenses = financeManager.getTotalExpenses();
    summary.netBalance = financeManager.getNetBalance();
    return summary;
}

ReportGenerator::FinancialSummary ReportGenerator::generateSummary(const std::string& startDate, const std::string& endDate) const {
    FinancialSummary summary;
    summary.totalIncome = 0.0;
    summary.totalExpenses = 0.0;
    
    // Calculate income in date range
    const auto& incomes = financeManager.getAllIncomes();
    for (const auto& income : incomes) {
        if (isDateInRange(income->getDate(), startDate, endDate)) {
            summary.totalIncome += income->getAmount();
        }
    }
    
    // Calculate expenses in date range
    const auto& expenses = financeManager.getAllExpenses();
    for (const auto& expense : expenses) {
        if (isDateInRange(expense->getDate(), startDate, endDate)) {
            summary.totalExpenses += expense->getAmount();
        }
    }
    
    summary.netBalance = summary.totalIncome - summary.totalExpenses;
    return summary;
}

std::map<std::string, double> ReportGenerator::getExpensesByCategory() const {
    std::map<std::string, double> categoryMap;
    
    const auto& expenses = financeManager.getAllExpenses();
    for (const auto& expense : expenses) {
        categoryMap[expense->getCategory()] += expense->getAmount();
    }
    
    return categoryMap;
}

std::map<std::string, double> ReportGenerator::getExpensesByCategory(const std::string& startDate, const std::string& endDate) const {
    std::map<std::string, double> categoryMap;
    
    const auto& expenses = financeManager.getAllExpenses();
    for (const auto& expense : expenses) {
        if (isDateInRange(expense->getDate(), startDate, endDate)) {
            categoryMap[expense->getCategory()] += expense->getAmount();
        }
    }
    
    return categoryMap;
}

std::vector<ReportGenerator::BudgetReport> ReportGenerator::generateBudgetReport() const {
    std::vector<BudgetReport> reports;
    
    const auto& budgets = financeManager.getAllBudgets();
    for (const auto& budget : budgets) {
        BudgetReport report;
        report.category = budget->getCategory();
        report.limit = budget->getSpendingLimit();
        report.spent = budget->getCurrentSpent();
        report.remaining = budget->getRemaining();
        report.percentageUsed = budget->getPercentageUsed();
        report.exceeded = budget->isExceeded();
        reports.push_back(report);
    }
    
    return reports;
}

std::vector<ReportGenerator::TransactionReport> ReportGenerator::getAllTransactionsReport() const {
    std::vector<TransactionReport> reports;
    int id = 0;
    
    // Add all incomes
    const auto& incomes = financeManager.getAllIncomes();
    for (const auto& income : incomes) {
        TransactionReport report;
        report.id = id++;
        report.type = "Income";
        report.amount = income->getAmount();
        report.date = income->getDate();
        report.detail = income->getSource();
        reports.push_back(report);
    }
    
    // Add all expenses (continue ID sequence)
    const auto& expenses = financeManager.getAllExpenses();
    for (const auto& expense : expenses) {
        TransactionReport report;
        report.id = id++;
        report.type = "Expense";
        report.amount = expense->getAmount();
        report.date = expense->getDate();
        report.detail = expense->getCategory();
        reports.push_back(report);
    }
    
    return reports;
}

std::vector<ReportGenerator::TransactionReport> ReportGenerator::getTransactionsReport(const std::string& startDate, const std::string& endDate) const {
    std::vector<TransactionReport> reports;
    int id = 0;
    
    // Add incomes in date range
    const auto& incomes = financeManager.getAllIncomes();
    for (const auto& income : incomes) {
        if (isDateInRange(income->getDate(), startDate, endDate)) {
            TransactionReport report;
            report.id = id++;
            report.type = "Income";
            report.amount = income->getAmount();
            report.date = income->getDate();
            report.detail = income->getSource();
            reports.push_back(report);
        }
    }
    
    // Add expenses in date range
    const auto& expenses = financeManager.getAllExpenses();
    for (const auto& expense : expenses) {
        if (isDateInRange(expense->getDate(), startDate, endDate)) {
            TransactionReport report;
            report.id = id++;
            report.type = "Expense";
            report.amount = expense->getAmount();
            report.date = expense->getDate();
            report.detail = expense->getCategory();
            reports.push_back(report);
        }
    }
    
    return reports;
}
