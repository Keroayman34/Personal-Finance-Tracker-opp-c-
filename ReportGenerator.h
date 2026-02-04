#ifndef REPORTGENERATOR_H
#define REPORTGENERATOR_H

#include "FinanceManager.h"
#include <string>
#include <map>
#include <vector>

/**
 * Responsible for generating financial reports and summaries.
 * Reads data from FinanceManager but does not modify it.
 */
class ReportGenerator {
private:
    const FinanceManager& financeManager;
    
    // Helper methods
    bool isDateInRange(const std::string& date, const std::string& startDate, const std::string& endDate) const;

public:
    // Constructor
    explicit ReportGenerator(const FinanceManager& manager);
    
    // Summary reports
    struct FinancialSummary {
        double totalIncome;
        double totalExpenses;
        double netBalance;
    };
    
    FinancialSummary generateSummary() const;
    FinancialSummary generateSummary(const std::string& startDate, const std::string& endDate) const;
    
    // Category-based reports
    std::map<std::string, double> getExpensesByCategory() const;
    std::map<std::string, double> getExpensesByCategory(const std::string& startDate, const std::string& endDate) const;
    
    // Budget reports
    struct BudgetReport {
        std::string category;
        double limit;
        double spent;
        double remaining;
        double percentageUsed;
        bool exceeded;
    };
    
    std::vector<BudgetReport> generateBudgetReport() const;
    
    // Detailed transaction reports (for display purposes)
    struct TransactionReport {
        int id;
        std::string type;
        double amount;
        std::string date;
        std::string detail; // source for income, category for expense
    };
    
    std::vector<TransactionReport> getAllTransactionsReport() const;
    std::vector<TransactionReport> getTransactionsReport(const std::string& startDate, const std::string& endDate) const;
};

#endif // REPORTGENERATOR_H
