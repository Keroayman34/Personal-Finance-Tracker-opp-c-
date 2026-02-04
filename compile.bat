@echo off
echo Compiling Personal Finance Tracker...
echo.

REM Try g++ first
where g++ >nul 2>&1
if %errorlevel% == 0 (
    echo Using g++ compiler...
    g++ -std=c++17 -Wall -Wextra -O2 -o finance_tracker.exe main.cpp Transaction.cpp Income.cpp Expense.cpp Budget.cpp FinanceManager.cpp ReportGenerator.cpp FileManager.cpp ConsoleUI.cpp
    if %errorlevel% == 0 (
        echo.
        echo Compilation successful! Run finance_tracker.exe to start the program.
    ) else (
        echo Compilation failed!
        exit /b 1
    )
    goto :end
)

REM Try clang++ second
where clang++ >nul 2>&1
if %errorlevel% == 0 (
    echo Using clang++ compiler...
    clang++ -std=c++17 -Wall -Wextra -O2 -o finance_tracker.exe main.cpp Transaction.cpp Income.cpp Expense.cpp Budget.cpp FinanceManager.cpp ReportGenerator.cpp FileManager.cpp ConsoleUI.cpp
    if %errorlevel% == 0 (
        echo.
        echo Compilation successful! Run finance_tracker.exe to start the program.
    ) else (
        echo Compilation failed!
        exit /b 1
    )
    goto :end
)

REM Try MSVC cl compiler
where cl >nul 2>&1
if %errorlevel% == 0 (
    echo Using MSVC compiler...
    cl /EHsc /std:c++17 /O2 /Fe:finance_tracker.exe main.cpp Transaction.cpp Income.cpp Expense.cpp Budget.cpp FinanceManager.cpp ReportGenerator.cpp FileManager.cpp ConsoleUI.cpp
    if %errorlevel% == 0 (
        echo.
        echo Compilation successful! Run finance_tracker.exe to start the program.
    ) else (
        echo Compilation failed!
        exit /b 1
    )
    goto :end
)

echo ERROR: No C++ compiler found!
echo.
echo Please install one of the following:
echo 1. MinGW-w64 (recommended): https://www.mingw-w64.org/
echo 2. Visual Studio Build Tools: https://visualstudio.microsoft.com/downloads/
echo 3. Clang: https://releases.llvm.org/
echo.
echo Or open Visual Studio Developer Command Prompt if you have Visual Studio installed.
exit /b 1

:end
