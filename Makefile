# Makefile for Personal Finance Tracker
# Compatible with g++ and clang++

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET = finance_tracker
SOURCES = main.cpp Transaction.cpp Income.cpp Expense.cpp Budget.cpp FinanceManager.cpp ReportGenerator.cpp FileManager.cpp ConsoleUI.cpp
OBJECTS = $(SOURCES:.cpp=.o)
HEADERS = Transaction.h Income.h Expense.h Budget.h FinanceManager.h ReportGenerator.h FileManager.h ConsoleUI.h

# Default target
all: $(TARGET)

# Build the executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

# Compile source files to object files
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	rm -f $(OBJECTS) $(TARGET)

# Run the program
run: $(TARGET)
	./$(TARGET)

# Phony targets
.PHONY: all clean run
