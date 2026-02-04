cmake_minimum_required(VERSION 3.10)
project(PersonalFinanceTracker)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compiler flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")

# Source files
set(SOURCES
    main.cpp
    Transaction.cpp
    Income.cpp
    Expense.cpp
    Budget.cpp
    FinanceManager.cpp
    ReportGenerator.cpp
    FileManager.cpp
    ConsoleUI.cpp
)

# Header files
set(HEADERS
    Transaction.h
    Income.h
    Expense.h
    Budget.h
    FinanceManager.h
    ReportGenerator.h
    FileManager.h
    ConsoleUI.h
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Set output directory (optional)
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)
