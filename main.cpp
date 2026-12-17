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
const string BROWN     = "\033[38;5;130m";
const string DARK_BLUE = "\033[34m";

string userName;
string userPin;
double balance = 0.0;
double monthlyLimit = 0.0;
int currentDay = 1;
int daysInMonth = 30;
bool hideBalance = false;

const int MAX_EXPENSES = 200;

string expenseTitle[MAX_EXPENSES];
double expenseAmount[MAX_EXPENSES];
int expenseDay[MAX_EXPENSES];
int expenseCategory[MAX_EXPENSES];
int expenseCount = 0;

double dailyCategory[32][6] = {};
double categoryLimit[6] = {0, 0, 0, 0, 0, 0};

string getCategoryName(int category) {
    switch (category) {
        case 1: return "Food";
        case 2: return "Transport";
        case 3: return "Shopping";
        case 4: return "Fun";
        case 5: return "Study";
        default: return "Unknown";
    }
}

double totalForDay(int day) {
    double total = 0;
    for (int c = 1; c <= 5; c++) {
        total += dailyCategory[day][c];
    }
    return total;
}

double totalForCategory(int category) {
    double total = 0;
    for (int d = 1; d <= daysInMonth; d++) {
        total += dailyCategory[d][category];
    }
    return total;
}

bool saveData() {
    ofstream file("mypocket_data.txt");
    if (!file) {
        cout << "\t   " << Red << "Error: could not save data.\n" << Reset;
        return false;
    }

    file << quoted(userName) << '\n';
    file << quoted(userPin) << '\n';
    file << setprecision(17);
    file << balance << ' ' << monthlyLimit << ' ' << currentDay << ' ' << daysInMonth << ' ' << hideBalance << '\n';

    for (int c = 1; c <= 5; c++) file << categoryLimit[c] << ' ';
    file << '\n';

    file << expenseCount << '\n';
    for (int i = 0; i < expenseCount; i++) {
        file << quoted(expenseTitle[i]) << ' ' << expenseAmount[i] << ' '
             << expenseDay[i] << ' ' << expenseCategory[i] << '\n';
    }

    return true;
}

bool loadData() {
    ifstream file("mypocket_data.txt");
    if (!file) return false;

    for (int d = 0; d < 32; d++) {
        for (int c = 0; c < 6; c++) {
            dailyCategory[d][c] = 0;
        }
    }

    file >> quoted(userName);
    file >> quoted(userPin);
    file >> balance >> monthlyLimit >> currentDay >> daysInMonth >> hideBalance;

    for (int c = 1; c <= 5; c++) file >> categoryLimit[c];
    file >> expenseCount;

    if (!file || expenseCount < 0 || expenseCount > MAX_EXPENSES) {
        cout << "\t   " << Red << "Error: data file is damaged.\n" << Reset;
        exit(1);
    }

    for (int i = 0; i < expenseCount; i++) {
        file >> quoted(expenseTitle[i]) >> expenseAmount[i]
             >> expenseDay[i] >> expenseCategory[i];

        if (expenseDay[i] >= 1 && expenseDay[i] <= 31 &&
            expenseCategory[i] >= 1 && expenseCategory[i] <= 5) {
            dailyCategory[expenseDay[i]][expenseCategory[i]] += expenseAmount[i];
        }
    }

    return true;
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    cout << "\033[2J\033[H";
#endif
}

void showLoadingScreen() {
    clearScreen();
    cout << "\033[?25l";

    cout << "\n\n";
    cout << "\t " << Cyan << "╭────────────────────────────────────────────────────────────────────╮\n";
    cout << "\t │" << Dim << Gray << "                                                             [v1.0] " << Reset << Cyan << "│\n";
    cout << "\t │                                                                    │\n";
    cout << "\t │" << Bold << Red << "                     $$  M Y   P O C K E T  $$                      " << Cyan << "│\n";
    cout << "\t │" << White << "                   SMART STUDENT EXPENSE TRACKER                    " << Cyan << "│\n";
    cout << "\t │                                                                    │\n";
    cout << "\t ├────────────────────────────────────────────────────────────────────┤\n";
    cout << "\t │" << Gray << "         Track Daily Spending  |  Save Smart  |  Stay Ahead         " << Cyan   << "│\n";
    cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

    string statusText[] = {"Initializing workspace...", "Loading expense records...", "Preparing bento dashboard...", "Almost ready..."};

    int totalBlocks = 50;

    for (int step = 0; step <= totalBlocks; step += 2) {
        if (step > totalBlocks) step = totalBlocks;
        int percent = (step * 100) / totalBlocks;
        int statusIndex = (step * 3) / totalBlocks;
        if (step == totalBlocks) statusIndex = 3;

        cout << "\r\t   " << White << left << setw(49) << statusText[statusIndex] << ORANGE << right << setw(3) << percent << "%" << Reset << "\n";

        cout << "\t   " << Gray << "╭────────────────────────────────────────────────────╮\n";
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

        for (long d = 0; d < 1200000; d++);

        if (step < totalBlocks) {
            cout << "\033[3A";
        }
    }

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

    bool pinOk = false;
    while (!pinOk) {
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Enter a 4-digit PIN: " << Reset << Gray;
        getline(cin, userPin);
        cout << Reset;
        if(userPin.length() == 4) {
            pinOk = true;
        } else {
            cout << "\t     " << Red << "✖ PIN must contain exactly four digits (0-9).\n" << Reset;
        }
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

    cout << "\t   " << Cyan << "▸ " << Bold << White << "Monthly Limit " << Dim << "(0 for balance-based)" << Reset << Bold << White << " (Rs): " << Reset << Green;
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

double calculateDailyLimit() {
    int remainingDays = daysInMonth - currentDay;
    if (remainingDays < 1) remainingDays = 1;

    return monthlyLimit / remainingDays;
}

int chooseCategory() {
    cout << "\n\t " << Gray << "╭─────────────────────────────────────────────────────────────────────────╮\n";
    cout << "\t │  " << Bold << Cyan << "SELECT CATEGORY                                                   " << Gray << "     │\n";
    cout << "\t │  " << Yellow << "[1] " << White << "Food     "
         << Yellow << "[2] " << White << "Transport     "
         << Yellow << "[3] " << White << "Shopping     "
         << Yellow << "[4] " << White << "Fun     "
         << Yellow << "[5] " << White << "Study  " << Gray << "│\n";
    cout << "\t ╰─────────────────────────────────────────────────────────────────────────╯\n" << Reset;

    int choice;
    cout << "\t   " << Cyan << "▸ " << Bold << White << "Choose Category (1-5): " << Reset << Yellow;
    cin >> choice;
    cout << Reset;
    while (cin.fail() || choice < 1 || choice > 5) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "\t     " << Red << "✖ Invalid category. Enter 1 to 5.\n" << Reset;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Choose Category (1-5): " << Reset << Yellow;
        cin >> choice;
        cout << Reset;
    }
    cin.ignore(1000, '\n');
    return choice;
}

void manageBudgets() {
    while (true) {
        clearScreen();
        cout << "\n\n";
        cout << "\t " << Cyan << "╭────────────────────────────────────────────────────────────────────╮\n";
        cout << "\t │  " << Bold << White << "CATEGORY BUDGETS" << Reset << "                                  " << Yellow << "● LIVE LIMITS   " << Cyan << "│\n";
        cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

        cout << "\t " << Cyan << "╭────────────────────────────────────────────────────────────────────╮\n";
        for (int c = 1; c <= 5; c++) {
            double spent = totalForCategory(c);

            cout << "\t " << Cyan << "│  " << Yellow << "[" << c << "] " << Bold << White
                 << left << setw(10) << getCategoryName(c) << Reset
                 << Gray << "Rs." << White << right << setw(9) << fixed << setprecision(2) << spent
                 << Gray << " / ";

            if (categoryLimit[c] > 0) {
                cout << Green << "Rs." << right << setw(9) << fixed << setprecision(2) << categoryLimit[c];
            } else {
                cout << Dim << Gray << "No limit    " << Reset;
            }

            int pct = 0;
            int barFill = 0;
            int barLen = 16;
            if (categoryLimit[c] > 0) {
                pct = (int)((spent / categoryLimit[c]) * 100);
                barFill = (pct * barLen) / 100;
                if (barFill > barLen) barFill = barLen;
                if (barFill < 0) barFill = 0;
            }

            cout << "  ";
            for (int b = 0; b < barLen; b++) {
                if (categoryLimit[c] <= 0) cout << Gray << "─";
                else if (b < barFill) cout << (pct >= 100 ? Red : (pct >= 80 ? Yellow : Green)) << "━";
                else cout << Gray << "─";
            }

            if (categoryLimit[c] > 0) {
                cout << " " << Bold << (pct >= 100 ? Red : (pct >= 80 ? Yellow : Cyan))
                     << right << setw(3) << pct << "%";
            } else {
                cout << Dim << Gray << "  -- " << Reset;
            }
            cout << "  " << Cyan << "│\n" << Reset;
        }
        cout << "\t " << Cyan << "╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

        cout << "\t   " << Dim << White << "[0] Back to Dashboard\n\n" << Reset;

        int pick;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Select category to edit (0-5): " << Reset << Yellow;
        cin >> pick;
        cout << Reset;
        while (cin.fail() || pick < 0 || pick > 5) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\t     " << Red << "✖ Invalid choice. Enter 0 to 5.\n" << Reset;
            cout << "\t   " << Cyan << "▸ " << Bold << White << "Select category to edit (0-5): " << Reset << Yellow;
            cin >> pick;
            cout << Reset;
        }
        cin.ignore(1000, '\n');

        if (pick == 0) return;

        double limit;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "New limit for "
             << getCategoryName(pick) << " (0 = no limit): Rs. " << Reset << Green;
        cin >> limit;
        cout << Reset;
        while (cin.fail() || limit < 0) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\t     " << Red << "✖ Invalid amount. Enter 0 or more.\n" << Reset;
            cout << "\t   " << Cyan << "▸ " << Bold << White << "New limit (Rs): " << Reset << Green;
            cin >> limit;
            cout << Reset;
        }
        cin.ignore(1000, '\n');

        categoryLimit[pick] = limit;
        saveData();
    }
}

void addExpense() {
    clearScreen();
    cout << "\n\n";
    cout << "\t " << Cyan << "╭────────────────────────────────────────────────────────────────────╮\n";
    cout << "\t │  " << Bold << White << "ADD NEW EXPENSE" << Reset << "                                   " << Green << "● QUICK ENTRY   " << Cyan << "│\n";
    cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

    if (expenseCount == MAX_EXPENSES) {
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
    while (cin.fail() || amount <= 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "\t     " << Red << "✖ Invalid amount. Enter more than 0.\n" << Reset;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Amount (Rs): " << Reset << Green;
        cin >> amount;
        cout << Reset;
    }
    cin.ignore(1000, '\n');

    int category = chooseCategory();

    if (amount > balance) {
        cout << "\n\t     " << Red << "✖ Not enough balance. Expense was not saved.\n" << Reset;
        cout << "\t   " << Dim << White << "Press Enter to go back..." << Reset;
        cin.get();
        return;
    }

    expenseTitle[expenseCount] = title;
    expenseAmount[expenseCount] = amount;
    expenseDay[expenseCount] = currentDay;
    expenseCategory[expenseCount] = category;
    expenseCount++;

    balance -= amount;
    dailyCategory[currentDay][category] += amount;
    saveData();

    cout << "\n\t " << Cyan << "╭────────────────────────────────────────────────────────────────────╮\n";
    cout << "\t │  " << Bold << Green << "✔ Expense Added!  " << Reset << White << "Rs. " << fixed << setprecision(2)
         << left << setw(12) << amount << "in " << Bold << Gold << left << setw(25) << getCategoryName(category) << "  " << Cyan << "  │\n";
    cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;
    cout << "\t   " << Dim << White << "Press Enter to go back..." << Reset;
    cin.get();
}

void pocketAdvisor() {
    while (true) {
        clearScreen();
        cout << "\n\n";
        cout << "\t " << Purple << "╭────────────────────────────────────────────────────────────────────╮\n";
        cout << "\t │  " << Bold << White << "POCKET AI ADVISOR" << Reset << "                              " << Cyan << "● LIVE ANALYTICS   " << Purple << "│\n";
        cout << "\t │  " << Gray << "Ask a smart question - Powered by your live budget data           " << Purple << "│\n";
        cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

        cout << "\t " << Gray << "╭────────────────────────────────────────────────────────────────────╮\n";
        cout << "\t │  " << Bold << Cyan << "ASK POCKET AI:                                                    " << Gray << "│\n";
        cout << "\t │    " << Yellow << "[1] " << White << "Can I afford a purchase right now?                          " << Gray << "│\n";
        cout << "\t │    " << Yellow << "[2] " << White << "Where am I spending the most money?                         " << Gray << "│\n";
        cout << "\t │    " << Yellow << "[3] " << White << "Am I on track for the rest of this month?                   " << Gray << "│\n";
        cout << "\t │    " << Yellow << "[4] " << White << "How can I save more money right now?                        " << Gray << "│\n";
        cout << "\t │    " << Dim << White << "[0] Back to Dashboard                                           " << Reset << Gray << "│\n";
        cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

        int qChoice;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Ask Question (0-4): " << Reset << Yellow;
        cin >> qChoice;
        cout << Reset;

        while (cin.fail() || qChoice < 0 || qChoice > 4) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\t     " << Red << "✖ Invalid option. Enter 0 to 4.\n" << Reset;
            cout << "\t   " << Cyan << "▸ " << Bold << White << "Ask Question (0-4): " << Reset << Yellow;
            cin >> qChoice;
            cout << Reset;
        }
        cin.ignore(1000, '\n');

        if (qChoice == 0) return;

        cout << "\n\t   " << Purple << "● Pocket AI is analyzing your expenses...\n\n" << Reset;
        cout << fixed << setprecision(2);

        if (qChoice == 1) {
            double amount;
            cout << "\t   " << Cyan << "▸ " << Bold << White << "What does it cost? (Rs): " << Reset << Green;
            cin >> amount;
            cout << Reset;
            while (cin.fail() || amount <= 0) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "\t     " << Red << "✖ Invalid amount. Enter more than 0.\n" << Reset;
                cout << "\t   " << Cyan << "▸ " << Bold << White << "What does it cost? (Rs): " << Reset << Green;
                cin >> amount;
                cout << Reset;
            }
            cin.ignore(1000, '\n');

            int category = chooseCategory();
            double todayRemaining = calculateDailyLimit() - totalForDay(currentDay);
            double categorySpent = totalForCategory(category);
            double balanceAfter = balance - amount;
            double todayAfter = todayRemaining - amount;
            bool categoryExceeded = (categoryLimit[category] > 0 && (categoryLimit[category] - categorySpent - amount) < 0);

            cout << "\n\t " << Cyan << "╭────────────────────────────────────────────────────────────────────╮\n";
            cout << "\t │  " << Bold << Cyan << "AI RESPONSE: " << Reset << White << "Purchase Check                                       " << Cyan << "│\n";
            cout << "\t ├────────────────────────────────────────────────────────────────────┤\n";
            cout << "\t │  " << Reset << White << "Balance after purchase:    Rs. " << left << setw(33) << balanceAfter << "  " << Cyan << "│\n";
            cout << "\t │  " << Reset << White << "Today's limit left after:  Rs. " << left << setw(33) << todayAfter << "  " << Cyan << "│\n";
            if (categoryLimit[category] > 0) {
                cout << "\t │  " << Reset << White << "Category budget left:      Rs. " << left << setw(33) << (categoryLimit[category] - categorySpent - amount) << "  " << Cyan << "│\n";
            }
            cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

            if (amount > balance) {
                cout << "\t   " << Bold << Red << "AI Advice: Skip it! You do not have enough balance right now.\n" << Reset;
            } else if (categoryExceeded || todayAfter < 0) {
                cout << "\t   " << Bold << Yellow << "AI Advice: Wait if you can. This breaks your daily or category limit.\n" << Reset;
            } else {
                cout << "\t   " << Bold << Green << "AI Advice: Go ahead! It fits safely inside your balance and limits.\n" << Reset;
            }
        } else if (qChoice == 2) {
            int topCategory = 1;
            double maxSpent = 0;
            double grandTotal = 0;

            for (int c = 1; c <= 5; c++) {
                double catTotal = totalForCategory(c);
                grandTotal += catTotal;
                if (catTotal > maxSpent) {
                    maxSpent = catTotal;
                    topCategory = c;
                }
            }

            if (grandTotal == 0) {
                cout << "\t   " << Yellow << "AI Advice: You haven't added any expenses yet, " << userName << "!\n" << Reset;
            } else {
                double share = (maxSpent / grandTotal) * 100.0;
                cout << "\t   " << Bold << Cyan << "AI Advice:\n" << Reset;
                cout << "\t   " << White << "Your biggest spending category is " << Bold << Yellow
                     << getCategoryName(topCategory) << Reset << White << ".\n";
                cout << "\t   " << White << "You spent " << Red << "Rs. " << maxSpent << White
                     << " there (" << Yellow << share << "%" << White << " of your total spending).\n";
            }
        } else if (qChoice == 3) {
            int remainingDays = daysInMonth - currentDay + 1;
            if (remainingDays < 1) remainingDays = 1;

            double totalSpent = 0;
            for (int day = 1; day <= currentDay; day++) {
                totalSpent += totalForDay(day);
            }

            double avgDaily = totalSpent / currentDay;
            double dailyLimit = calculateDailyLimit();

            cout << "\t   " << Bold << Cyan << "AI Advice:\n" << Reset;
            cout << "\t   " << White << "Your average spending is " << Yellow << "Rs. " << avgDaily
                 << White << "/day across " << currentDay << " day(s).\n";
            cout << "\t   " << White << "Your daily allowance is " << Green << "Rs. " << dailyLimit
                 << White << "/day for " << remainingDays << " remaining day(s).\n\n";

            if (avgDaily <= dailyLimit) {
                cout << "\t   " << Bold << Green << "Status: On track! At this pace your money will last.\n" << Reset;
            } else {
                cout << "\t   " << Bold << Yellow << "Status: Careful! You are spending above your daily allowance.\n" << Reset;
            }
        } else if (qChoice == 4) {
            double wantSpent = totalForCategory(3) + totalForCategory(4);
            cout << "\t   " << Bold << Cyan << "AI Savings Tips for " << userName << ":\n" << Reset;
            cout << "\t   " << White << "1. Shopping & Fun spending so far: Rs. " << Yellow << wantSpent << "\n" << Reset;
            cout << "\t   " << White << "2. Set limits in [3] Budgets before spending.\n" << Reset;
        }

        cout << "\n\t   " << Dim << White << "Press Enter to ask another question..." << Reset;
        cin.get();
    }
}

void settings() {
    while (true) {
        clearScreen();
        cout << "\n\n";
        cout << "\t " << Cyan << "╭────────────────────────────────────────────────────────────────────╮\n";
        cout << "\t │  " << Bold << White << "SETTINGS" << Reset << "                                          " << Yellow << "● PREFERENCES   " << Cyan << "│\n";
        cout << "\t │  " << Gray << "Manage your profile, security PIN, balance, and day progress      " << Cyan << "│\n";
        cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

        cout << "\t " << Gray << "╭────────────────────────────────────────────────────────────────────╮\n";
        cout << "\t │  " << Yellow << "[1] " << White << "Change Name                       "
             << Gray << "(" << Cyan << userName.substr(0, 24) << Gray << ")                      │\n";
        cout << "\t │  " << Yellow << "[2] " << White << "Change 4-Digit PIN                                           " << Gray << " │\n";
        cout << "\t │  " << Yellow << "[3] " << White << "Add Money to Balance      "
             << Gray << "(Current: " << Green << "Rs. " << fixed << setprecision(2) << balance << Gray << ")             │\n";
        cout << "\t │  " << Yellow << "[4] " << White << "Change Monthly Limit      "
             << Gray << "(Current: " << White << "Rs. " << fixed << setprecision(2) << monthlyLimit << Gray << ")             │\n";
        cout << "\t │  " << Yellow << "[5] " << White << "Advance Current Day       "
             << Gray << "(Day " << White << currentDay << Gray << "/" << White << daysInMonth << Gray << ")                         │\n";
        cout << "\t │  " << Yellow << "[6] " << White << "Toggle Hide Balance       "
             << Gray << "(" << Yellow << (hideBalance ? "HIDDEN" : "VISIBLE") << Gray << ")                           │\n";
        cout << "\t │  " << Dim << White << "[0] Back to Dashboard                                           " << Reset << Gray << "  │\n";
        cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

        int choice;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Select Option (0-6): " << Reset << Yellow;
        cin >> choice;
        cout << Reset;

        while (cin.fail() || choice < 0 || choice > 6) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\t     " << Red << "✖ Invalid choice. Enter a number from 0 to 6.\n" << Reset;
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
            bool pinOk = false;
            while (!pinOk) {
                cout << "\n\t   " << Cyan << "▸ " << Bold << White << "New 4-Digit PIN: " << Reset << Yellow;
                getline(cin, userPin);
                cout << Reset;
                pinOk = (userPin.length() == 4);
                for (int i = 0; i < 4 && pinOk; i++) {
                    if (userPin[i] < '0' || userPin[i] > '9') pinOk = false;
                }
                if (!pinOk) {
                    cout << "\t     " << Red << "✖ PIN must be 4 digits.\n" << Reset;
                }
            }
            saveData();
        } else if (choice == 3) {
            double addAmt;
            cout << "\n\t   " << Cyan << "▸ " << Bold << White << "Amount to Add (Rs): " << Reset << Green;
            cin >> addAmt;
            cout << Reset;
            while (cin.fail() || addAmt <= 0) {
                cin.clear();
                cin.ignore(1000, '\n');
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
            while (cin.fail() || monthlyLimit < 0) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "\t     " << Red << "✖ Enter 0 or more.\n" << Reset;
                cout << "\t   " << Cyan << "▸ " << Bold << White << "New Monthly Limit (Rs): " << Reset << Green;
                cin >> monthlyLimit;
                cout << Reset;
            }
            cin.ignore(1000, '\n');
            saveData();
        } else if (choice == 5) {
            if (currentDay >= daysInMonth) {
                cout << "\n\t     " << Yellow << "Already on the last day of the month.\n" << Reset;
            } else {
                cout << "\n\t   " << Cyan << "▸ " << Bold << White << "New Day (" << currentDay << "-" << daysInMonth << "): " << Reset << Yellow;
                cin >> currentDay;
                cout << Reset;
                while (cin.fail() || currentDay < 1 || currentDay > daysInMonth) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "\t     " << Red << "✖ Invalid day.\n" << Reset;
                    cout << "\t   " << Cyan << "▸ " << Bold << White << "New Day: " << Reset << Yellow;
                    cin >> currentDay;
                    cout << Reset;
                }
                cin.ignore(1000, '\n');
                saveData();
            }
        } else if (choice == 6) {
            hideBalance = !hideBalance;
            saveData();
        }

        cout << "\n\t   " << Bold << Green << "✔ Updated!\n" << Reset;
        cout << "\t   " << Dim << White << "Press Enter to continue..." << Reset;
        cin.get();
    }
}

void deleteExpenseAt(int index) {
    if (index < 0 || index >= expenseCount) return;

    balance += expenseAmount[index];

    for (int i = index; i < expenseCount - 1; i++) {
        expenseTitle[i] = expenseTitle[i + 1];
        expenseAmount[i] = expenseAmount[i + 1];
        expenseDay[i] = expenseDay[i + 1];
        expenseCategory[i] = expenseCategory[i + 1];
    }
    expenseCount--;

    for (int d = 0; d < 32; d++) {
        for (int c = 0; c < 6; c++) {
            dailyCategory[d][c] = 0;
        }
    }

    for (int i = 0; i < expenseCount; i++) {
        int d = expenseDay[i];
        int c = expenseCategory[i];
        if (d >= 1 && d <= 31 && c >= 1 && c <= 5) {
            dailyCategory[d][c] += expenseAmount[i];
        }
    }
}

void searchDayAndDelete() {
    clearScreen();
    cout << "\n\n";
    cout << "\t " << Cyan << "╭────────────────────────────────────────────────────────────────────╮\n";
    cout << "\t │  " << Bold << White << "SEARCH DAY & DELETE EXPENSE" << Reset << "                       " << Yellow << "● DAY LEDGER    " << Cyan << "│\n";
    cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

    int targetDay;
    cout << "\t   " << Cyan << "▸ " << Bold << White << "Enter Day to Search (1-" << currentDay << "): " << Reset << Yellow;
    cin >> targetDay;
    cout << Reset;

    while (cin.fail() || targetDay < 1 || targetDay > currentDay) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "\t     " << Red << "✖ Invalid day. Enter a day from 1 to " << currentDay << ".\n" << Reset;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Enter Day to Search (1-" << currentDay << "): " << Reset << Yellow;
        cin >> targetDay;
        cout << Reset;
    }
    cin.ignore(1000, '\n');

    clearScreen();
    cout << "\n\n";
    cout << "\t " << Cyan << "╭────────────────────────────────────────────────────────────────────╮\n";
    cout << "\t │  " << Bold << White << "EXPENSES FOR DAY " << Yellow << targetDay << Reset << "                                               " << Cyan << "│\n";
    cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n\n" << Reset;

    cout << fixed << setprecision(2);
    bool foundAny = false;

    for (int i = 0; i < expenseCount; i++) {
        if (expenseDay[i] == targetDay) {
            foundAny = true;
            cout << "\t   " << Bold << Cyan << "[" << (i + 1) << "] " << Reset
                 << White << left << setw(22) << expenseTitle[i].substr(0, 22)
                 << Yellow << left << setw(12) << getCategoryName(expenseCategory[i])
                 << Green << "Rs. " << right << setw(9) << expenseAmount[i] << "\n" << Reset;
        }
    }

    cout << "\n\t   " << Gray << "Total on Day " << targetDay << ": "
         << Bold << White << "Rs. " << totalForDay(targetDay) << "\n" << Reset;

    if (!foundAny) {
        cout << "\t     " << Yellow << "No expenses recorded on Day " << targetDay << ".\n" << Reset;
        cout << "\n\t   " << Dim << White << "Press Enter to return to dashboard..." << Reset;
        cin.get();
        return;
    }

    int delChoice;
    cout << "\n\t   " << Cyan << "▸ " << Bold << White << "Enter Expense # to Delete (0 to cancel): " << Reset << Yellow;
    cin >> delChoice;
    cout << Reset;

    while (cin.fail() || delChoice < 0 || delChoice > expenseCount) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "\t     " << Red << "✖ Invalid number. Enter 0 or a shown expense #.\n" << Reset;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Enter Expense # to Delete (0 to cancel): " << Reset << Yellow;
        cin >> delChoice;
        cout << Reset;
    }
    cin.ignore(1000, '\n');

    if (delChoice == 0) return;

    int idx = delChoice - 1;
    if (expenseDay[idx] != targetDay) {
        cout << "\n\t     " << Red << "✖ Expense #" << delChoice << " does not belong to Day " << targetDay << ".\n" << Reset;
        cout << "\n\t   " << Dim << White << "Press Enter to return to dashboard..." << Reset;
        cin.get();
        return;
    }

    string confirm;
    cout << "\t   " << Red << "▸ " << Bold << White << "Delete \"" << expenseTitle[idx]
         << "\" (Rs. " << expenseAmount[idx] << ") and refund balance? (y/n): " << Reset << Yellow;
    getline(cin, confirm);
    cout << Reset;

    if (confirm == "y" || confirm == "Y") {
        deleteExpenseAt(idx);
        saveData();
        cout << "\n\t   " << Bold << Green << "✔ Expense deleted and balance refunded!\n" << Reset;
    } else {
        cout << "\n\t   " << Yellow << "Deletion cancelled.\n" << Reset;
    }

    cout << "\n\t   " << Dim << White << "Press Enter to return to dashboard..." << Reset;
    cin.get();
}

void showDashboard() {
    int choice;

    while (true) {
        clearScreen();

        double dailyLimit = calculateDailyLimit();
        double todaySpent = totalForDay(currentDay);
        int remainingDays = daysInMonth - currentDay;
        if (remainingDays < 1) remainingDays = 1;

        int todayCount = 0;
        for (int i = 0; i < expenseCount; i++) {
            if (expenseDay[i] == currentDay) todayCount++;
        }

        int recentIdx[3] = {-1, -1, -1};
        int foundToday = 0;
        for (int i = expenseCount - 1; i >= 0 && foundToday < 3; i--) {
            if (expenseDay[i] == currentDay) {
                recentIdx[foundToday] = i;
                foundToday++;
            }
        }

        int usagePercent = 0;
        if (dailyLimit > 0) usagePercent = (int)((todaySpent / dailyLimit) * 100);
        else if (todaySpent > 0) usagePercent = 100;

        int barWidth = 34;
        int filled = (usagePercent * barWidth) / 100;
        if (filled > barWidth) filled = barWidth;
        if (filled < 0) filled = 0;

        cout << "\n";
        cout << "\t " << Cyan << "╭────────────────────────────────────────────────────────────────────╮\n";
        cout << "\t │  " << Bold << White << "MY POCKET" << Reset << Gray << "  |  "
             << Cyan << left << setw(20) << userName.substr(0, 20)
             << Reset << Gray << "  Day " << White << right << setw(2) << currentDay
             << Gray << "/" << White << right << setw(2) << daysInMonth
             << Gray << " (" << Cyan << Gray << setw(2) << remainingDays << Gray << "d left)   "
             << Green << "● LIVE " << Cyan << "│\n";
        cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n" << Reset;

        cout << "\t " << Purple << "╭────────────────────╮  "
             << Yellow << "╭────────────────────╮  "
             << Cyan  << "╭────────────────────╮\n";

        cout << "\t " << Purple << "│  " << Gray << "WALLET BALANCE    " << Purple << "│  "
             << Yellow << "│  " << Gray << "SPENT TODAY       " << Yellow << "│  "
             << Cyan  << "│  " << Gray << "DAILY ALLOWANCE   " << Cyan << "│\n";

        cout << "\t " << Purple << "│  " << Bold << White << "Rs. ";
        if (hideBalance) cout << left << setw(11) << "    ****";
        else cout << right << setw(11) << fixed << setprecision(2) << balance;
        cout << "   " << Purple << "│  "
             << Yellow << "│  " << Bold << (todaySpent > dailyLimit ? Red : White) << "Rs. "
             << right << setw(11) << fixed << setprecision(2) << todaySpent << "   " << Yellow << "│  "
             << Cyan << "│  " << Bold << White << "Rs. "
             << right << setw(11) << fixed << setprecision(2) << dailyLimit << "   " << Cyan << "│\n";

        cout << "\t " << Purple << "│  " << Gray;
        if (monthlyLimit > 0) cout << "Cap: " << White << right << setw(10) << fixed << setprecision(2) << monthlyLimit << "   ";
        else cout << "Mode: Balance     ";
        cout << Purple << "│  "
             << Yellow << "│ " << White << right << setw(2) << todayCount << Gray << " item(s) today   " << Yellow << "│  "
             << Cyan  << "│  " << (todaySpent > dailyLimit ? Red : Green)
             << (todaySpent > dailyLimit ? "STATUS: OVER      " : "STATUS: ON TRACK  ") << Cyan << "│\n";

        cout << "\t " << Purple << "╰────────────────────╯  "
             << Yellow << "╰────────────────────╯  "
             << Cyan << "╰────────────────────╯\n\n" << Reset;

        cout << "\t   " << Bold << White << "DAILY METER  " << Gray << "[";
        for (int i = 0; i < barWidth; i++) {
            if (i < filled) cout << (usagePercent > 100 ? Red : (usagePercent >= 80 ? Yellow : Green)) << "━";
            else cout << Gray << "─";
        }
        cout << Gray << "] " << Bold << Cyan << right << setw(3) << usagePercent << "%  ";
        double leftToday = dailyLimit - todaySpent;
        if (leftToday >= 0) cout << Green << "(Left: Rs. " << fixed << setprecision(2) << leftToday << ")\n\n" << Reset;
        else cout << Red << "(Over by Rs. " << fixed << setprecision(2) << (-leftToday) << ")\n\n" << Reset;

        cout << "\t " << Gray << "╭───────────────────────────────────────────┬────────────────────────╮\n";
        cout << "\t │  " << Bold << Cyan << "TODAY'S EXPENSES (" << White << right << setw(2) << todayCount << Cyan << ")"
             << "                    " << Gray << "│  " << Bold << Cyan << "RECENT DAYS           " << Gray << "│\n";

        for (int r = 0; r < 3; r++) {
            cout << "\t " << Gray << "│";
            if (todayCount == 0 && r == 0) {
                cout << Dim << Gray << "  No expenses added today.                 " << Reset;
            } else if (recentIdx[r] != -1) {
                int idx = recentIdx[r];
                cout << "  " << White << left << setw(18) << expenseTitle[idx].substr(0, 17)
                     << " " << Yellow << left << setw(9) << getCategoryName(expenseCategory[idx])
                     << Gray << " Rs." << Green << right << setw(8) << fixed << setprecision(2) << expenseAmount[idx] << " ";
            } else {
                cout << "                                           ";
            }

            cout << Gray << "│";
            int d = currentDay - 1 - r;
            if (currentDay == 1 && r == 0) {
                cout << Dim << Gray << "  No previous days      " << Reset;
            } else if (d >= 1) {
                cout << "  " << Gray << "Day " << White << right << setw(2) << d
                     << Gray << "  Rs. " << Purple << right << setw(8) << fixed << setprecision(2) << totalForDay(d) << "  ";
            } else {
                cout << "                        ";
            }
            cout << Gray << "│\n";
        }

        cout << "\t ╰───────────────────────────────────────────┴────────────────────────╯\n" << Reset;
        if (todayCount > 3) {
            cout << "\t   " << Dim << Gray << "+ " << (todayCount - 3) << " more expense(s) recorded today.\n" << Reset;
        }

        cout << "\n\t " << Cyan << "╭────────────────────────────────────────────────────────────────────╮\n";
        cout << "\t │  " << Bold << Purple   << "[1] " << Reset << White << "Refresh       "
             << Bold << Purple  << "[2] " << Reset << White << "Add Expense     "
             << Bold << Purple << "[3] " << Reset << White << "Budgets                 " << Cyan << "│\n";

        cout << "\t │  " << Bold << Purple << "[4] " << Reset << White << "AI Advisor    "
             << Bold << Purple << "[5] " << Reset << White << "Hide Balance    "
             << Bold << Purple << "[6] " << Reset << White << "Settings                " << Cyan << "│\n";

        cout << "\t │  " << Bold << Purple << "[7] " << Reset << White << "Day Search    "
             << Bold << Purple << "[0] " << Reset << White << "Save & Exit                                 " << Cyan << "│\n";
        cout << "\t ╰────────────────────────────────────────────────────────────────────╯\n" << Reset;

        cout << "\n\t   " << Cyan << "▸ " << Bold << White << "Command " << Gray << "[0-6]: " << Reset << Cyan;
        cin >> choice;
        cout << Reset;

        if (cin.fail()) {
            cout << "\n\t   " << Red << Bold << "✖ INVALID INPUT" << Reset << Gray << " - Enter a number from 0 to 6." << Reset;
            for (long d = 0; d < 30000000; d++);
            continue;
        }
        cin.ignore(1000, '\n');

        if (choice == 1) {    
        } else if (choice == 2) {
            addExpense();
        } else if (choice == 3) {
            manageBudgets();
        } else if (choice == 4) {
            pocketAdvisor();
        } else if (choice == 5) {
            hideBalance = !hideBalance;
            saveData();
        } else if (choice == 6) {
            settings();
        } else if (choice == 7) {
            searchDayAndDelete();
        } else if (choice == 0) {
            clearScreen();
            cout << "\n\n\n";
            cout << Cyan << "\t       ╭──────────────────────────────────────────────╮\n";
            cout << Cyan << "\t       │" << Bold << White << "                LOGOUT SESSION                " << Reset << Cyan << "│\n";
            cout << Cyan << "\t       ├──────────────────────────────────────────────┤\n";
            cout << Cyan << "\t       │                                              │\n";
            cout << Cyan << "\t       │       " << Gray << "Are you sure you want to leave?        " << Cyan << "│\n";
            cout << Cyan << "\t       │                                              │\n";
            cout << Cyan << "\t       │       " << Cyan << "[1] " << White << "Return to Dashboard                " << Cyan << "│\n";
            cout << Cyan << "\t       │       " << Red << "[0] " << White << "Save & Exit My Pocket              " << Cyan << "│\n";
            cout << Cyan << "\t       │                                              │\n";
            cout << Cyan << "\t       ╰──────────────────────────────────────────────╯\n" << Reset;

            int exitChoice;
            cout << "\n\t   " << Purple << "▸ " << White << "YOUR SELECTION: " << Cyan;
            cin >> exitChoice;
            cout << Reset;

            if (cin.fail()) {
                cout << "\n\t   " << Red << "Invalid input! Returning to dashboard." << Reset;
                for (long d = 0; d < 30000000; d++);
                continue;
            }


            if (exitChoice == 1) {
                showDashboard();
            } else if (exitChoice == 0) {
                saveData();
                clearScreen();
                cout << "\n\n\n";
                cout << Cyan << "\t       ╭──────────────────────────────────────────────╮\n";
                cout << Cyan  << "\t       │                                              │\n";
                cout << Cyan  << "\t       │" << Bold << Green << "                  THANK YOU                   " << Reset << Cyan  << "│\n";
                cout << Cyan  << "\t       │" << Bold << White << "              M Y   P O C K E T               " << Reset << Cyan  << "│\n";
                cout << Cyan  << "\t       │                                              │\n";
                cout << Cyan  << "\t       │      " << Gray << "   Your finances, your control.         " << Cyan  << "│\n";
                cout << Cyan  << "\t       │" << Dim << Gray << "          SESSION ENDED SUCCESSFULLY          " << Reset << Cyan  << "│\n";
                cout << Cyan  << "\t       │                                              │\n";
                cout << Cyan  << "\t       ╰──────────────────────────────────────────────╯\n" << Reset;
                cout << "\n\n";
                break;
            } else {
                cout << "\n\t   " << Red << "Invalid option! Returning to dashboard." << Reset;
                for (long d = 0; d < 30000000; d++);
            }
        } else {
            cout << "\n\t   " << Red << Bold << "✖ INVALID OPTION!" << Reset << Gray << " Please select 0 to 6." << Reset;
            for (long d = 0; d < 30000000; d++);
        }
    }
}

int main() {
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif

    showLoadingScreen();

    ifstream checkFile("mypocket_data.txt");
    if (checkFile) {
        checkFile.close();
        loadData();
        if (login()) {} else {
            return 0;
        }
    } else {
        setupProfile();
    }

    showDashboard();
    return 0;
}