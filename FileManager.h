#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "FinanceManager.h"
#include <string>

/**
 * Handles saving and loading all system data to/from files.
 * Uses a simple structured text format for persistence.
 */
class FileManager {
private:
    std::string filename;
    
    // Helper methods for parsing
    bool parseIncomeLine(const std::string& line, double& amount, std::string& date, std::string& source) const;
    bool parseExpenseLine(const std::string& line, double& amount, std::string& date, std::string& category) const;
    bool parseBudgetLine(const std::string& line, std::string& category, double& limit, double& spent) const;

public:
    // Constructor
    explicit FileManager(const std::string& filename = "finance_data.txt");
    
    // Save and load operations
    bool saveData(const FinanceManager& manager) const;
    bool loadData(FinanceManager& manager) const;
    
    // Getters and setters
    std::string getFilename() const;
    void setFilename(const std::string& filename);
};

#endif // FILEMANAGER_H
