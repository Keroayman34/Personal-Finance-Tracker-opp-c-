#include "Transaction.h"
#include <sstream>
#include <iomanip>
#include <ctime>
#include <regex>
#include <cstdio>

Transaction::Transaction(double amount, const std::string& date) 
    : amount(amount), date(date) {
}

double Transaction::getAmount() const {
    return amount;
}

std::string Transaction::getDate() const {
    return date;
}

void Transaction::setAmount(double amount) {
    this->amount = amount;
}

void Transaction::setDate(const std::string& date) {
    if (isValidDate(date)) {
        this->date = date;
    }
}

bool Transaction::isValidDate(const std::string& date) {
    // Simple validation: YYYY-MM-DD format
    std::regex datePattern(R"(\d{4}-\d{2}-\d{2})");
    if (!std::regex_match(date, datePattern)) {
        return false;
    }
    
    // Basic range validation
    int year, month, day;
    if (sscanf(date.c_str(), "%d-%d-%d", &year, &month, &day) != 3) {
        return false;
    }
    
    if (year < 1900 || year > 2100) return false;
    if (month < 1 || month > 12) return false;
    if (day < 1 || day > 31) return false;
    
    return true;
}

std::string Transaction::getCurrentDate() {
    std::time_t now = std::time(nullptr);
    std::tm* timeInfo = std::localtime(&now);
    
    std::ostringstream oss;
    oss << std::setfill('0') 
        << (1900 + timeInfo->tm_year) << "-"
        << std::setw(2) << (timeInfo->tm_mon + 1) << "-"
        << std::setw(2) << timeInfo->tm_mday;
    
    return oss.str();
}
