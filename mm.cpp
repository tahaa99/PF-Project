#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <cstdlib>

using namespace std;

const string Reset     = "\033[0m";
const string Bold      = "\033[1m";
const string Dim       = "\033[2m";
const string Red       = "\033[31m";
const string Green     = "\033[32m";
const string Yellow    = "\033[33m";
const string Cyan      = "\033[36m";
const string White     = "\033[97m";
const string Gray      = "\033[90m";
const string Gold      = "\033[38;5;220m";
const string Purple    = "\033[35m";
const string ORANGE    = "\033[38;5;208m";
const string DARK_BLUE = "\033[34m";

const int MAX_EXPENSES = 100;

string userName = "";
string userPin = "";
double balance = 0.0;
double monthlyLimit = 0.0;
int currentDay = 1;
int daysInMonth = 30;
bool hideBalance = false;

string expenseTitle[MAX_EXPENSES];
double expenseAmount[MAX_EXPENSES];
int expenseDay[MAX_EXPENSES];
int expenseCategory[MAX_EXPENSES];
int expenseCount = 0;

void clearScreen() {
#ifdef _WIN32
    system("cls");
#endif
}

string getCategoryName(int category) {
    switch (category) {
        case 1: return "Food";
        case 2: return "Transport";
        case 3: return "Shopping";
        case 4: return "Fun";
        case 5: return "Study";
        default: return "Other";
    }
}

double totalSpentToday() {
    double total = 0.0;
    for (int i = 0; i < expenseCount; i++) {
        if (expenseDay[i] == currentDay) {
            total += expenseAmount[i];
        }
    }
    return total;
}

double totalSpentAll() {
    double total = 0.0;
    for (int i = 0; i < expenseCount; i++) {
        total += expenseAmount[i];
    }
    return total;
}

double totalSpentInCategory(int category) {
    double total = 0.0;
    for (int i = 0; i < expenseCount; i++) {
        if (expenseCategory[i] == category) {
            total += expenseAmount[i];
        }
    }
    return total;
}

double calculateDailyLimit() {
    if (monthlyLimit <= 0.0) {
        return 0.0;
    }
    return monthlyLimit/daysInMonth;
}

void saveData() {
    ofstream file("mypocket_data.txt");
    if (!file) {
        cout << "\t   " << Red << "Error: could not save data.\n" << Reset;
        return;
    }

    file << userName << "\n";
    file << userPin << "\n";
    file << balance << " " << monthlyLimit << " " << currentDay << " " << daysInMonth << " " << hideBalance << "\n";
    file << expenseCount << "\n";

    for (int i = 0; i < expenseCount; i++) {
        file << expenseDay[i] << " " << expenseCategory[i] << " " << expenseAmount[i] << " " << expenseTitle[i] << "\n";
    }
}

bool loadData() {
    ifstream file("mypocket_data.txt");
    if (!file) return false;

    getline(file, userName);
    getline(file, userPin);
    file >> balance >> monthlyLimit >> currentDay >> daysInMonth >> hideBalance;
    file >> expenseCount;
    file.ignore(1000, '\n');

    if (!file || expenseCount < 0 || expenseCount > MAX_EXPENSES) {
        expenseCount = 0;
        return false;
    }

    for (int i = 0; i < expenseCount; i++) {
        file >> expenseDay[i] >> expenseCategory[i] >> expenseAmount[i];
        file.ignore(1, ' ');
        getline(file, expenseTitle[i]);
    }
    return true;
}

void showLoadingScreen() {
    clearScreen();
    cout << "\033[?25l";

    cout << "\n\n";
    cout << "\t " << Cyan;
    cout <<    "╭────────────────────────────────────────────────────────────────────╮\n";
    cout << "\t │" << Dim << Gray << "                                                             [v1.0] " << Reset << Cyan << "│\n";
    cout << "\t │                                                                    │\n";
    cout << "\t │" << Bold << Red << "                     $$  M Y   P O C K E T  $$                      " << Cyan << "│\n";
    cout << "\t │" << White << "                   SMART STUDENT EXPENSE TRACKER                    " << Cyan << "│\n";
    cout << "\t │                                                                    │\n";
    cout << "\t ├────────────────────────────────────────────────────────────────────┤\n";
    cout << "\t │" << Gray << "         Track Daily Spending  |  Save Smart  |  Stay Ahead         " << Cyan   << "│\n";
    cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

    string statusText[] = {
        "Initializing workspace...",
        "Loading expense records...",
        "Preparing dashboard...",
        "Almost ready..."
    };

    int totalBlocks = 50;

    for (int step = 0; step <= totalBlocks; step += 2) {
        int percent = (step * 100) / totalBlocks;
        int statusIndex = (step * 3) / totalBlocks;
        if (step == totalBlocks) statusIndex = 3;

        cout << "\r\t   " << White << left << setw(49) << statusText[statusIndex]
             << ORANGE << right << setw(3) << percent << "%" << Reset << "\n";

        cout << "\t   " << Gray;
        cout <<      "╭────────────────────────────────────────────────────╮\n";
        cout << "\t   │ " << Reset;

        for (int i = 0; i < totalBlocks; i++) {
            if (i < step) {
                cout << Green << "━";
            } else {
                cout << Gray << "─";
            }
        }

        cout << Gray << " │\n";
        cout << "\t   ╰────────────────────────────────────────────────────╯" << Reset << flush;

        for (long d = 0; d < 9999998 ; d++);

        if (step < totalBlocks) {
            cout << "\033[3A";
        }
    }

    cout << "\033[?25h";
    cout << "\n\n\t   " << Bold << Green << "✔ System Ready! " << Reset << White << "Press Enter to continue..." << Reset;
    cin.get();
}

void setupProfile() {
    clearScreen();
    cout << "\n\n";
    cout << "\t " << DARK_BLUE << "╭────────────────────────────────────────────────────────────────────╮\n";
    cout << "\t │  " << Bold << White << "FIRST-TIME SETUP" << Reset << "                                        " << Yellow << "● SETUP   " << DARK_BLUE << "│\n";
    cout << "\t │  " << Gray << "Create your personal student wallet & monthly budget              " << Cyan << "│\n";
    cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

    cout << "\t   " << Cyan << "▸ " << Bold << White << "Your Name: " << Reset << Gray;
    getline(cin, userName);
    cout << Reset;
    while (userName == "") {
        cout << "\t     " << Red << "✖ Name cannot be empty.\n" << Reset;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Your Name: " << Reset << Gray;
        getline(cin, userName);
        cout << Reset;
    }

    cout << "\t   " << Cyan << "▸ " << Bold << White << "Enter a 4-digit PIN: " << Reset << Gray;
    getline(cin, userPin);
    cout << Reset;
    while (userPin.length() != 4) {
        cout << "\t     " << Red << "✖ PIN must contain 4 characters.\n" << Reset;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Enter a 4-digit PIN: " << Reset << Gray;
        getline(cin, userPin);
        cout << Reset;
    }

    cout << "\t   " << Cyan << "▸ " << Bold << White << "Starting Balance (Rs): " << Reset << Green;
    cin >> balance;
    cout << Reset;
    while (balance < 0) {
        cout << "\t     " << Red << "✖ Invalid amount. Enter 0 or more.\n" << Reset;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Starting Balance (Rs): " << Reset << Green;
        cin >> balance;
        cout << Reset;
    }

    cout << "\t   " << Cyan << "▸ " << Bold << White << "Monthly Limit " << Dim << "(0 for none)" << Reset << Bold << White << " (Rs): " << Reset << Green;
    cin >> monthlyLimit;
    cout << Reset;
    while (monthlyLimit < 0) {
        cout << "\t     " << Red << "✖ Invalid limit. Enter 0 or more.\n" << Reset;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Monthly Limit (Rs): " << Reset << Green;
        cin >> monthlyLimit;
        cout << Reset;
    }

    cout << "\t   " << Cyan << "▸ " << Bold << White << "Days in this Month " << Dim << "(28-31)" << Reset << Bold << White << ": " << Reset << DARK_BLUE;
    cin >> daysInMonth;
    cout << Reset;
    while (daysInMonth < 28 || daysInMonth > 31) {
        cout << "\t     " << Red << "✖ Invalid days. Enter between 28 and 31.\n" << Reset;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Days in this Month (28-31): " << Reset << Yellow;
        cin >> daysInMonth;
        cout << Reset;
    }

    cout << "\t   " << Cyan << "▸ " << Bold << White << "Current Day " << Dim << "(1-" << daysInMonth << ")" << Reset << Bold << White << ": " << Reset << DARK_BLUE;
    cin >> currentDay;
    cout << Reset;
    while (currentDay < 1 || currentDay > daysInMonth) {
        cout << "\t     " << Red << "✖ Invalid day. Enter between 1 and " << daysInMonth << ".\n" << Reset;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Current Day: " << Reset << Yellow;
        cin >> currentDay;
        cout << Reset;
    }
    cin.ignore(1000, '\n');

    saveData();

    cout << "\n\t " << Cyan << "╭────────────────────────────────────────────────────────────────────╮\n";
    cout << "\t │  " << Bold << Green << "✔ Profile Created!  " << Reset << Bold << White << "Welcome, "
         << Cyan << left << setw(34) << userName << "  " << Cyan << " │\n";
    cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;
    cout << "\t   " << Dim << White << "Press Enter to open your dashboard..." << Reset;
    cin.get();
}

bool login() {
    clearScreen();
    cout << "\n\n";
    cout << "\t " << Cyan << "╭────────────────────────────────────────────────────────────────────╮\n";
    cout << "\t │  " << Bold << White << "USER LOGIN" << Reset << "                                              " << Yellow << "● LOCKED  " << Cyan << "│\n";
    cout << "\t ├────────────────────────────────────────────────────────────────────┤\n";
    cout << "\t │  " << Bold << White << "User: " << Reset << Cyan << left << setw(45) << userName
         << Reset << "    " << Green << " ● ONLINE  " << Cyan << "│\n";
    cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

    for (int attempt = 1; attempt <= 3; attempt++) {
        string enteredPin;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Enter your 4-digit PIN: " << Reset << Cyan;
        getline(cin, enteredPin);
        cout << Reset;

        if (enteredPin == userPin) {
            cout << "\n\t   " << Bold << Green << "✔ Login Successful! " << Reset << White
                 << "Welcome back, " << Bold << Gold << userName << Reset << White << "...\n" << Reset;
            for (long d = 0; d < 150000000; d++);
            return true;
        }

        cout << "\t     " << Red << "✖ Incorrect PIN. " << Gray << "Attempts remaining: "
             << Bold << Yellow << (3 - attempt) << "\n\n" << Reset;
    }

    cout << "\t " << Red << "╭────────────────────────────────────────────────────────────────────╮\n";
    cout << "\t │  " << Bold << Red << "✖ ACCESS DENIED: " << Reset << White << "Too many incorrect PIN attempts. Exiting...      " << Red << "│\n";
    cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;
    return false;
}

void addExpense() {
    clearScreen();
    cout << "\n\n";
    cout << "\t " << Cyan << "╭────────────────────────────────────────────────────────────────────╮\n";
    cout << "\t │  " << Bold << White << "ADD NEW EXPENSE" << Reset << "                                   " << Green << "● QUICK ENTRY   " << Cyan << "│\n";
    cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

    if (expenseCount >= MAX_EXPENSES) {
        cout << "\t     " << Red << "✖ Expense storage is full.\n" << Reset;
        cout << "\t   " << Dim << White << "Press Enter to go back..." << Reset;
        cin.get();
        return;
    }

    string title;
    cout << "\t   " << Cyan << "▸ " << Bold << White << "Expense Title: " << Reset << Yellow;
    getline(cin, title);
    cout << Reset;
    while (title == "") {
        cout << "\t     " << Red << "✖ Title cannot be empty.\n" << Reset;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Expense Title: " << Reset << Yellow;
        getline(cin, title);
        cout << Reset;
    }

    double amount;
    cout << "\t   " << Cyan << "▸ " << Bold << White << "Amount (Rs): " << Reset << Green;
    cin >> amount;
    cout << Reset;
    while (amount <= 0) {
        cout << "\t     " << Red << "✖ Invalid amount. Enter more than 0.\n" << Reset;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Amount (Rs): " << Reset << Green;
        cin >> amount;
        cout << Reset;
    }

    if (amount > balance) {
        cout << "\n\t     " << Red << "✖ Not enough balance. Expense was not saved.\n" << Reset;
        cout << "\t   " << Dim << White << "Press Enter to go back..." << Reset;
        cin.get();
        return;
    }

    cout << "\n\t " << Gray << "╭─────────────────────────────────────────────────────────────────────────╮\n";
    cout << "\t │  " << Bold << Cyan << "SELECT CATEGORY                                                      " << Gray << "  │\n";
    cout << "\t │  " << Yellow << "[1] " << White << "Food     "
         << Yellow << "[2] " << White << "Transport     "
         << Yellow << "[3] " << White << "Shopping     "
         << Yellow << "[4] " << White << "Fun     "
         << Yellow << "[5] " << White << "Study  " << Gray << "│\n";
    cout << "\t ╰─────────────────────────────────────────────────────────────────────────╯\n" << Reset;

    int category;
    cout << "\t   " << Cyan << "▸ " << Bold << White << "Choose Category (1-5): " << Reset << Yellow;
    cin >> category;
    cout << Reset;
    while (category < 1 || category > 5) {
        cout << "\t     " << Red << "✖ Invalid category. Enter 1 to 5.\n" << Reset;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Choose Category (1-5): " << Reset << Yellow;
        cin >> category;
        cout << Reset;
    }


    expenseTitle[expenseCount] = title;
    expenseAmount[expenseCount] = amount;
    expenseDay[expenseCount] = currentDay;
    expenseCategory[expenseCount] = category;
    expenseCount++;

    balance -= amount;
    saveData();

    cout << "\n\t " << Cyan << "╭────────────────────────────────────────────────────────────────────╮\n";
    cout << "\t │  " << Bold << Green << "✔ Expense Added!  " << Reset << White << "Rs. " << fixed << setprecision(2)
         << left << setw(12) << amount << "in " << Bold << Gold << left << setw(25) << getCategoryName(category) << "  " << Cyan << "  │\n";
    cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;
    cout << "\t   " << Dim << White << "Press Enter to go back..." << Reset;
    cin.get();
}

void viewExpenses() {
    clearScreen();
    cout << "\n\n";
    cout << "\t " << Cyan << "╭────────────────────────────────────────────────────────────────────╮\n";
    cout << "\t │  " << Bold << White << "ALL EXPENSES" << Reset << "                                      " << Yellow << "● LEDGER      " << Cyan << "│\n";
    cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

    if (expenseCount == 0) {
        cout << "\t     " << Yellow << "No expenses recorded yet.\n\n" << Reset;
    } else {
        cout << fixed << setprecision(2);
        for (int i = 0; i < expenseCount; i++) {
            cout << "\t   " << Bold << Cyan << "[" << (i + 1) << "] " << Reset
                 << Gray << "Day " << White << setw(2) << expenseDay[i] << Gray << " | "
                 << White << left << setw(19) << expenseTitle[i].substr(0, 18)
                 << Yellow << left << setw(11) << getCategoryName(expenseCategory[i])
                 << Green << "Rs. " << right << setw(8) << expenseAmount[i] << "\n" << Reset;
        }
        cout << "\n\t   " << Gray << "Total Spent: " << Bold << White << "Rs. " << totalSpentAll() << "\n\n" << Reset;
    }

    cout << "\t   " << Dim << White << "Press Enter to go back..." << Reset;
    cin.get();
}

void deleteExpense() {
    clearScreen();
    cout << "\n\n";
    cout << "\t " << Cyan << "╭────────────────────────────────────────────────────────────────────╮\n";
    cout << "\t │  " << Bold << White << "DELETE EXPENSE" << Reset << "                                      " << Red << "● REMOVE      " << Cyan << "│\n";
    cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

    if (expenseCount == 0) {
        cout << "\t     " << Yellow << "No expenses to delete.\n\n" << Reset;
        cout << "\t   " << Dim << White << "Press Enter to go back..." << Reset;
        cin.get();
        return;
    }

    cout << fixed << setprecision(2);
    for (int i = 0; i < expenseCount; i++) {
        cout << "\t   " << Bold << Cyan << "[" << (i + 1) << "] " << Reset
             << White << left << setw(22) << expenseTitle[i]
             << Yellow << left << setw(11) << getCategoryName(expenseCategory[i])
             << Green << "Rs. " << right << setw(8) << expenseAmount[i] << "\n" << Reset;
    }

    int choice;
    cout << "\n\t   " << Cyan << "▸ " << Bold << White << "Enter # to delete (0 to cancel): " << Reset << Yellow;
    cin >> choice;
    cout << Reset;
    while (choice < 0 || choice > expenseCount) {
        cout << "\t     " << Red << "✖ Invalid number. Enter 0 to " << expenseCount << ".\n" << Reset;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Enter # to delete (0 to cancel): " << Reset << Yellow;
        cin >> choice;
        cout << Reset;
    }
    cin.ignore(1000, '\n');

    if (choice == 0) return;

    int idx = choice - 1;
    balance += expenseAmount[idx];

    for (int i = idx; i < expenseCount - 1; i++) {
        expenseTitle[i] = expenseTitle[i + 1];
        expenseAmount[i] = expenseAmount[i + 1];
        expenseDay[i] = expenseDay[i + 1];
        expenseCategory[i] = expenseCategory[i + 1];
    }
    expenseCount--;

    saveData();
    cout << "\n\t   " << Bold << Green << "✔ Expense deleted and balance refunded!\n" << Reset;
    cout << "\t   " << Dim << White << "Press Enter to continue..." << Reset;
    cin.get();
}

void pocketAdvisor() {
    while (true) {
        clearScreen();
        cout << "\n\n";
        cout << "\t " << Purple << "╭────────────────────────────────────────────────────────────────────╮\n";
        cout << "\t │  " << Bold << White << "POCKET ADVISOR" << Reset << "                                    " << Cyan << "● HELPER      " << Purple << "│\n";
        cout << "\t │  " << Gray << "Simple budget tips based on your expenses                        " << Purple << "│\n";
        cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

        cout << "\t " << Gray << "╭────────────────────────────────────────────────────────────────────╮\n";
        cout << "\t │  " << Yellow << "[1] " << White << "Check if I can afford an item                                   " << Gray << "│\n";
        cout << "\t │  " << Yellow << "[2] " << White << "Show my highest spending category                               " << Gray << "│\n";
        cout << "\t │  " << Yellow << "[3] " << White << "Check if I am on track for the month                            " << Gray << "│\n";
        cout << "\t │  " << Yellow << "[4] " << White << "Quick saving tip                                                " << Gray << "│\n";
        cout << "\t │  " << Dim << White << "[0] Back to Dashboard                                           " << Reset << Gray << "│\n";
        cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

        int qChoice;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Choose Option (0-4): " << Reset << Yellow;
        cin >> qChoice;
        cout << Reset;
        while (qChoice < 0 || qChoice > 4) {
            cout << "\t     " << Red << "✖ Invalid choice. Enter 0 to 4.\n" << Reset;
            cout << "\t   " << Cyan << "▸ " << Bold << White << "Choose Option (0-4): " << Reset << Yellow;
            cin >> qChoice;
            cout << Reset;
        }
        cin.ignore(1000, '\n');

        if (qChoice == 0) return;

        cout << "\n\t " << Cyan << "╭────────────────────────────────────────────────────────────────────╮\n";
        cout << "\t │  " << Bold << Cyan << "ADVISOR RESULT                                                      " << Cyan << "│\n";
        cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

        cout << fixed << setprecision(2);

        if (qChoice == 1) {
            double cost;
            cout << "\t   " << Cyan << "▸ " << Bold << White << "Item price (Rs): " << Reset << Green;
            cin >> cost;
            cout << Reset;
            while (cost <= 0) {
                cout << "\t     " << Red << "✖ Enter amount greater than 0: " << Reset << Green;
                cin >> cost;
                cout << Reset;
            }
            cin.ignore(1000, '\n');

            if (cost <= balance) {
                cout << "\n\t   " << Bold << Green << "✔ Yes, you can afford it! " << Reset << White
                     << "Balance left after buying: Rs. " << (balance - cost) << "\n\n" << Reset;
            } else {
                cout << "\n\t   " << Bold << Red << "✖ Not enough balance. " << Reset << White
                     << "You need Rs. " << (cost - balance) << " more.\n\n" << Reset;
            }
        } else if (qChoice == 2) {
            int topCat = 1;
            double maxAmt = totalSpentInCategory(1);
            for (int c = 2; c <= 5; c++) {
                double catAmt = totalSpentInCategory(c);
                if (catAmt > maxAmt) {
                    maxAmt = catAmt;
                    topCat = c;
                }
            }

            if (maxAmt == 0) {
                cout << "\t   " << Yellow << "You have not spent anything yet.\n\n" << Reset;
            } else {
                cout << "\t   " << White << "Top Category: " << Bold << Yellow << getCategoryName(topCat)
                     << Reset << White << " (Rs. " << maxAmt << ")\n\n" << Reset;
            }
        } else if (qChoice == 3) {
            double spentAll = totalSpentAll();
            if (monthlyLimit <= 0) {
                cout << "\t   " << Yellow << "No monthly limit set. You have spent Rs. " << spentAll << " so far.\n\n" << Reset;
            } else if (spentAll <= monthlyLimit) {
                cout << "\t   " << Bold << Green << "✔ On track! " << Reset << White
                     << "Spent Rs. " << spentAll << " out of Rs. " << monthlyLimit << ".\n\n" << Reset;
            } else {
                cout << "\t   " << Bold << Red << "✖ Over monthly limit! " << Reset << White
                     << "Spent Rs. " << spentAll << " out of Rs. " << monthlyLimit << ".\n\n" << Reset;
            }
        } else if (qChoice == 4) {
            double funAndShop = totalSpentInCategory(3) + totalSpentInCategory(4);
            cout << "\t   " << White << "Shopping + Fun spent: " << Yellow << "Rs. " << funAndShop << "\n" << Reset;
            cout << "\t   " << Gray << "Tip: Cut small daily extras to stretch your balance.\n\n" << Reset;
        }

        cout << "\t   " << Dim << White << "Press Enter to continue..." << Reset;
        cin.get();
    }
}

void settingsMenu() {
    while (true) {
        clearScreen();
        cout << "\n\n";
        cout << "\t " << Cyan << "╭────────────────────────────────────────────────────────────────────╮\n";
        cout << "\t │  " << Bold << White << "SETTINGS" << Reset << "                                          " << Yellow << "● PREFERENCES   " << Cyan << "│\n";
        cout << "\t │  " << Gray << "Manage your name, PIN, balance, limit, and day progress          " << Cyan << "│\n";
        cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

        cout << "\t " << Gray << "╭────────────────────────────────────────────────────────────────────╮\n";
        cout << "\t │  " << Yellow << "[1] " << White << "Change Name                       "
             << Gray << "(" << Cyan << left << setw(20) << userName.substr(0, 20) << Gray << ")     │\n";
        cout << "\t │  " << Yellow << "[2] " << White << "Change 4-Digit PIN                                              " << Gray << "│\n";
        cout << "\t │  " << Yellow << "[3] " << White << "Add Money to Balance      "
             << Gray << "(Current: " << Green << "Rs. " << fixed << setprecision(2) << (hideBalance ? 0.0 : balance) << Gray << ")             │\n";
        cout << "\t │  " << Yellow << "[4] " << White << "Change Monthly Limit      "
             << Gray << "(Current: " << White << "Rs. " << fixed << setprecision(2) << monthlyLimit << Gray << ")             │\n";
        cout << "\t │  " << Yellow << "[5] " << White << "Advance Current Day       "
             << Gray << "(Day " << White << currentDay << Gray << "/" << White << daysInMonth << Gray << ")                         │\n";
        cout << "\t │  " << Yellow << "[6] " << White << "Toggle Hide Balance       "
             << Gray << "(" << Yellow << (hideBalance ? "HIDDEN " : "VISIBLE") << Gray << ")                           │\n";
        cout << "\t │  " << Dim << White << "[0] Back to Dashboard                                           " << Reset << Gray << "│\n";
        cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

        int choice;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Select Option (0-6): " << Reset << Yellow;
        cin >> choice;
        cout << Reset;
        while (choice < 0 || choice > 6) {
            cout << "\t     " << Red << "✖ Invalid choice. Enter 0 to 6.\n" << Reset;
            cout << "\t   " << Cyan << "▸ " << Bold << White << "Select Option (0-6): " << Reset << Yellow;
            cin >> choice;
            cout << Reset;
        }
        cin.ignore(1000, '\n');

        if (choice == 0) {
            return;
        } else if (choice == 1) {
            cout << "\n\t   " << Cyan << "▸ " << Bold << White << "New Name: " << Reset << Yellow;
            getline(cin, userName);
            cout << Reset;
            while (userName == "") {
                cout << "\t     " << Red << "✖ Name cannot be empty.\n" << Reset;
                cout << "\t   " << Cyan << "▸ " << Bold << White << "New Name: " << Reset << Yellow;
                getline(cin, userName);
                cout << Reset;
            }
            saveData();
        } else if (choice == 2) {
            cout << "\n\t   " << Cyan << "▸ " << Bold << White << "New 4-Digit PIN: " << Reset << Yellow;
            getline(cin, userPin);
            cout << Reset;
            while (userPin.length() != 4) {
                cout << "\t     " << Red << "✖ PIN must contain 4 characters.\n" << Reset;
                cout << "\t   " << Cyan << "▸ " << Bold << White << "New 4-Digit PIN: " << Reset << Yellow;
                getline(cin, userPin);
                cout << Reset;
            }
            saveData();
        } else if (choice == 3) {
            double addAmt;
            cout << "\n\t   " << Cyan << "▸ " << Bold << White << "Amount to Add (Rs): " << Reset << Green;
            cin >> addAmt;
            cout << Reset;
            while (addAmt <= 0) {
                cout << "\t     " << Red << "✖ Enter a number greater than 0.\n" << Reset;
                cout << "\t   " << Cyan << "▸ " << Bold << White << "Amount to Add (Rs): " << Reset << Green;
                cin >> addAmt;
                cout << Reset;
            }
            cin.ignore(1000, '\n');
            balance += addAmt;
            saveData();
        } else if (choice == 4) {
            cout << "\n\t   " << Cyan << "▸ " << Bold << White << "New Monthly Limit (Rs): " << Reset << Green;
            cin >> monthlyLimit;
            cout << Reset;
            while (monthlyLimit < 0) {
                cout << "\t     " << Red << "✖ Enter 0 or more.\n" << Reset;
                cout << "\t   " << Cyan << "▸ " << Bold << White << "New Monthly Limit (Rs): " << Reset << Green;
                cin >> monthlyLimit;
                cout << Reset;
            }
            cin.ignore(1000, '\n');
            saveData();
        } else if (choice == 5) {
            cout << "\n\t   " << Cyan << "▸ " << Bold << White << "New Day (1-" << daysInMonth << "): " << Reset << Yellow;
            cin >> currentDay;
            cout << Reset;
            while (currentDay < 1 || currentDay > daysInMonth) {
                cout << "\t     " << Red << "✖ Invalid day.\n" << Reset;
                cout << "\t   " << Cyan << "▸ " << Bold << White << "New Day: " << Reset << Yellow;
                cin >> currentDay;
                cout << Reset;
            }
            cin.ignore(1000, '\n');
            saveData();
        } else if (choice == 6) {
            hideBalance = !hideBalance;
            saveData();
        }

        cout << "\n\t   " << Bold << Green << "✔ Updated!\n" << Reset;
        cout << "\t   " << Dim << White << "Press Enter to continue..." << Reset;
        cin.get();
    }
}

void showDashboard() {
    do {
        clearScreen();

        double spentToday = totalSpentToday();
        double dailyLimit = calculateDailyLimit();
        double leftToday = dailyLimit - spentToday;

        int todayCount = 0;
        for (int i = 0; i < expenseCount; i++) {
            if (expenseDay[i] == currentDay) {
                todayCount++;
            }
        }

        cout << "\n";
        cout << "\t " << Cyan << "╭────────────────────────────────────────────────────────────────────╮\n";
        cout << "\t │  " << Bold << White << "MY POCKET" << Reset << Gray << "  |  "
             << Cyan << left << setw(24) << userName << Reset << Gray << "         Day " << White << currentDay << Gray << "/" << White << daysInMonth
             << "   " << Green << "● LIVE " << Cyan << "│\n";
        cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n" << Reset;

        cout << fixed << setprecision(2);
        cout << "\t " << Purple << "╭────────────────────╮  "
             << Yellow << "╭────────────────────╮  "
             << Cyan   << "╭────────────────────╮\n";

        cout << "\t " << Purple << "│  " << Gray << "WALLET BALANCE    " << Purple << "│  "
             << Yellow << "│  " << Gray << "SPENT TODAY       " << Yellow << "│  "
             << Cyan   << "│  " << Gray << "DAILY LIMIT       " << Cyan   << "│\n";

        cout << "\t " << Purple << "│  " << Bold << White << "Rs. ";
        if (hideBalance) {
            cout << left << setw(11) << "    ****";
        } else {
            cout << right << setw(11) << balance;
        }
        cout << "   " << Purple << "│  "
             << Yellow << "│  " << Bold << White << "Rs. " << right << setw(11) << spentToday << "   " << Yellow << "│  "
             << Cyan   << "│  " << Bold << White << "Rs. " << right << setw(11) << dailyLimit << "   " << Cyan   << "│\n";

        cout << "\t " << Purple << "│  " << Gray;
        if (monthlyLimit > 0) {
            cout << "Limit: " << White << right << setw(8) << monthlyLimit << "   ";
        } else {
            cout << "Limit: None       ";
        }
        cout << Purple << "│  "
             << Yellow << "│ " << White << right << setw(2) << todayCount << Gray << " item(s) today   " << Yellow << "│  "
             << Cyan   << "│  ";
        if (monthlyLimit <= 0) {
            cout << Gray << "Left: No limit    ";
        } else if (leftToday >= 0) {
            cout << Green << "Left: " << right << setw(8) << leftToday << "    ";
        } else {
            cout << Red << "Status: " << right << setw(8) << "Over" << "  ";
        }
        cout << Cyan << "│\n";

        cout << "\t " << Purple << "╰────────────────────╯  "
             << Yellow << "╰────────────────────╯  "
             << Cyan   << "╰────────────────────╯\n\n" << Reset;

        cout << "\t " << Gray << "╭────────────────────────────────────────────────────────────────────╮\n";
        cout << "\t │  " << Bold << Cyan << "TODAY'S EXPENSES (" << White << todayCount << Cyan << ")"
             << "                                              " << Gray << "│\n";
        cout << "\t ├────────────────────────────────────────────────────────────────────┤\n";

        if (todayCount == 0) {
            cout << "\t │  " << Dim << Gray << "No expenses recorded today.                                     " << Reset << Gray << "  │\n";
        } else {
            for (int i = 0; i < expenseCount; i++) {
                if (expenseDay[i] == currentDay) {
                    cout << "\t │  " << White << left << setw(24) << expenseTitle[i]
                         << Yellow << left << setw(14) << getCategoryName(expenseCategory[i])
                         << Green << "Rs. " << right << setw(10) << expenseAmount[i]
                         << "             " << Gray << " │\n";
                }
            }
        }
        cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

        cout << "\t " << Cyan << "╭────────────────────────────────────────────────────────────────────╮\n";
        cout << "\t │  " << Bold << Purple << "[1] " << Reset << White << "Add Expense       "
             << Bold << Purple << "[2] " << Reset << White << "View Expenses     "
             << Bold << Purple << "[3] " << Reset << White << "Delete Expense    " << Cyan << "│\n";
        cout << "\t │  " << Bold << Purple << "[4] " << Reset << White << "Pocket Advisor    "
             << Bold << Purple << "[5] " << Reset << White << "Settings          "
             << Bold << Purple << "[0] " << Reset << White << "Save & Exit       " << Cyan << "│\n";
        cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

        int choice;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Command " << Gray << "[0-5]: " << Reset << Cyan;
        cin >> choice;
        cout << Reset;
        while (choice < 0 || choice > 5) {
            cout << "\t     " << Red << "✖ INVALID OPTION!" << Reset << Gray << " Please select 0 to 5.\n" << Reset;
            cout << "\t   " << Cyan << "▸ " << Bold << White << "Command " << Gray << "[0-5]: " << Reset << Cyan;
            cin >> choice;
            cout << Reset;
        }

        if (choice == 1) {
            addExpense();
        } else if (choice == 2) {
            viewExpenses();
        } else if (choice == 3) {
            deleteExpense();
        } else if (choice == 4) {
            pocketAdvisor();
        } else if (choice == 5) {
            settingsMenu();
        } else if (choice == 0) {
            saveData();
            clearScreen();
            cout << "\n\n\n";
            cout << Cyan << "\t       ╭──────────────────────────────────────────────╮\n";
            cout << Cyan << "\t       │                                              │\n";
            cout << Cyan << "\t       │" << Bold << Green << "                  THANK YOU                   " << Reset << Cyan << "│\n";
            cout << Cyan << "\t       │" << Bold << White << "              M Y   P O C K E T               " << Reset << Cyan << "│\n";
            cout << Cyan << "\t       │                                              │\n";
            cout << Cyan << "\t       │      " << Gray << "   Your finances, your control.         " << Cyan << "│\n";
            cout << Cyan << "\t       │" << Dim << Gray << "          SESSION ENDED SUCCESSFULLY          " << Reset << Cyan << "│\n";
            cout << Cyan << "\t       │                                              │\n";
            cout << Cyan << "\t       ╰──────────────────────────────────────────────╯\n" << Reset;
            cout << "\n\n";
            break;
        }
    } while (true);
}

int main() {
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif

    showLoadingScreen();

    if (loadData()) {
        if (!login()) {
            return 0;
        }
    } else {
        setupProfile();
    }

    showDashboard();
    return 0;
}