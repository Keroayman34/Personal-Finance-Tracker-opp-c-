#include "ConsoleUI.h"
#include "FinanceManager.h"
#include "FileManager.h"
#include <iostream>

/**
 * Personal Finance Tracker - Main Entry Point
 * 
 * This is a console-based application for managing personal finances.
 * It allows users to track income, expenses, budgets, and generate reports.
 */
int main() {
    try {
        // Create core system components
        FinanceManager financeManager;
        FileManager fileManager("finance_data.txt");
        
        // Create and run the user interface
        ConsoleUI ui(financeManager, fileManager);
        ui.run();
        
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Unknown error occurred." << std::endl;
        return 1;
    }
}
