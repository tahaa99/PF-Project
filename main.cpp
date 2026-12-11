    #include <iostream>
    #include <iomanip>
    #include <string>
    #include <fstream>
    #include <cstdlib>

    using namespace std;

    const string Reset  = "\033[0m";
    const string Bold   = "\033[1m";
    const string Dim    = "\033[2m";
    const string Red    = "\033[31m";
    const string Green  = "\033[32m";
    const string Yellow = "\033[33m";
    const string Cyan   = "\033[36m";
    const string White  = "\033[97m";
    const string Gray   = "\033[90m";
    const string Gold   = "\033[38;5;220m";
    const string Purple = "\033[35m";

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
            total = total + dailyCategory[day][c];
        }
        return total;
    }


    double totalForCategory(int category) {
        double total = 0;
        for (int d = 1; d <= daysInMonth; d++) {
            total = total + dailyCategory[d][category];
        }
        return total;
    }


    bool saveData() {
        ofstream file("mypocket_data.txt");
        if (!file) {
            cout << "Error: could not save data.\n";
            return false;
        }

        file << quoted(userName) << '\n';
        file << quoted(userPin) << '\n';
        file << balance << ' ' << monthlyLimit << ' ' << currentDay << ' '
            << daysInMonth << ' ' << hideBalance << '\n';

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

        file >> quoted(userName);
        file >> quoted(userPin);
        file >> balance >> monthlyLimit >> currentDay >> daysInMonth >> hideBalance;
        file >> expenseCount;

        for (int c = 1; c <= 5; c++) file >> categoryLimit[c];


        if (!file || expenseCount < 0 || expenseCount > MAX_EXPENSES) {
            cout << "Error: data file is damaged.\n";
            exit(1);
        }

        for (int i = 0; i < expenseCount; i++) {
            file >> quoted(expenseTitle[i]) >> expenseAmount[i]
                >> expenseDay[i] >> expenseCategory[i];

            // har expense ko 2D table mein bhi daal do
            dailyCategory[expenseDay[i]][expenseCategory[i]] += expenseAmount[i];
        }

        return true;
    }


    void setupProfile() {
        cout << "\n\n";
        cout << Gold << "\t ╔══════════════════════════════════════════════════════════════════════╗\n";
        cout << Gold << "\t ║" << Bold << Cyan << "                           FIRST-TIME SETUP                           " << Reset << Gold << "║\n";
        cout << Gold << "\t ╠══════════════════════════════════════════════════════════════════════╣\n";
        cout << Gold << "\t ║" << Bold << White << left << setw(52) << " New Student Profile" 
            << Bold << Yellow << "          ● " << Reset << White << "Setup " << Gold << "║\n";
        cout << Gold << "\t ╚══════════════════════════════════════════════════════════════════════╝\n\n" << Reset;

        cout << "\t   " << Cyan << "▸ " << Bold << White << "Your Name: " << Reset << Yellow;
        getline(cin, userName);
        cout << Reset;
        while (userName == "") {
            cout << "\t     " << Red << "✖ Name cannot be empty.\n" << Reset;
            cout << "\t   " << Cyan << "▸ " << Bold << White << "Your Name: " << Reset << Yellow;
            getline(cin, userName);
            cout << Reset;
        }

        bool pinOk = false;
        while (pinOk == false) {
            cout << "\t   " << Cyan << "▸ " << Bold << White << "Enter a 4-digit PIN: " << Reset << Yellow;
            getline(cin, userPin);
            cout << Reset;
            pinOk = true;
            if (userPin.length() != 4) {
                pinOk = false;
            } else {
                for (int i = 0; i < 4; i++) {
                    if (userPin[i] < '0' || userPin[i] > '9') {
                        pinOk = false;
                    }
                }
            }
            if (pinOk == false) {
                cout << "\t     " << Red << "✖ PIN must contain exactly four digits (0-9).\n" << Reset;
            }
        }

        cout << "\t   " << Cyan << "▸ " << Bold << White << "Starting Balance (Rs): " << Reset << Green;
        cin >> balance;
        cout << Reset;
        while (cin.fail() || balance < 0) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\t     " << Red << "✖ Invalid amount. Enter 0 or more.\n" << Reset;
            cout << "\t   " << Cyan << "▸ " << Bold << White << "Starting Balance (Rs): " << Reset << Green;
            cin >> balance;
            cout << Reset;
        }

        cout << "\t   " << Cyan << "▸ " << Bold << White << "Monthly Limit " << Dim << "(0 for balance-based)" << Reset << Bold << White << " (Rs): " << Reset << Green;
        cin >> monthlyLimit;
        cout << Reset;
        while (cin.fail() || monthlyLimit < 0) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\t     " << Red << "✖ Invalid limit. Enter 0 or more.\n" << Reset;
            cout << "\t   " << Cyan << "▸ " << Bold << White << "Monthly Limit (Rs): " << Reset << Green;
            cin >> monthlyLimit;
            cout << Reset;
        }

        cout << "\t   " << Cyan << "▸ " << Bold << White << "Days in this Month " << Dim << "(28-31)" << Reset << Bold << White << ": " << Reset << Yellow;
        cin >> daysInMonth;
        cout << Reset;
        while (cin.fail() || daysInMonth < 28 || daysInMonth > 31) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\t     " << Red << "✖ Invalid days. Enter between 28 and 31.\n" << Reset;
            cout << "\t   " << Cyan << "▸ " << Bold << White << "Days in this Month (28-31): " << Reset << Yellow;
            cin >> daysInMonth;
            cout << Reset;
        }

        cout << "\t   " << Cyan << "▸ " << Bold << White << "Current Day " << Dim << "(1-" << daysInMonth << ")" << Reset << Bold << White << ": " << Reset << Yellow;
        cin >> currentDay;
        cout << Reset;
        while (cin.fail() || currentDay < 1 || currentDay > daysInMonth) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\t     " << Red << "✖ Invalid day. Enter between 1 and " << daysInMonth << ".\n" << Reset;
            cout << "\t   " << Cyan << "▸ " << Bold << White << "Current Day: " << Reset << Yellow;
            cin >> currentDay;
            cout << Reset;
        }

        cin.ignore(1000, '\n'); 
        saveData();

        cout << "\n\t   " << Gray << "┌──────────────────────────────────────────────────────────────────┐\n";
        cout << "\t   │ " << Bold << Green << "✔ Profile Created! " << Reset << White << "Welcome, " << Bold << Gold << left << setw(37) << userName << Reset << Gray << "│\n";
        cout << "\t   └──────────────────────────────────────────────────────────────────┘\n\n" << Reset;
        cout << "\t   " << Dim << White << "Press Enter to open your dashboard..." << Reset;
        cin.get();
    }


    bool login() {
        
        cout << "\n\n";
        cout << Gold << "\t ╔══════════════════════════════════════════════════════════════════════╗\n";
        cout << Gold << "\t ║" << Bold << Cyan << "                             USER LOGIN                               " << Reset << Gold << "║\n";
        cout << Gold << "\t ╠══════════════════════════════════════════════════════════════════════╣\n";
        cout << Gold << "\t ║" << White << "  User: " << Bold << Gold << left << setw(42) << userName << "         " << Bold << Yellow << "● " << Reset << White << "Online   " << Gold << "║\n";
        cout << Gold << "\t ╚══════════════════════════════════════════════════════════════════════╝\n\n" << Reset;

        for (int attempt = 1; attempt <= 3; attempt++) {
            string enteredPin;
            cout << "\t   " << Cyan << "▸ " << Bold << White << "Enter your 4-digit PIN: " << Reset << Yellow;
            getline(cin, enteredPin);
            cout << Reset;

            if (enteredPin == userPin) {
                cout << "\n\t   " << Bold << Green << "✔ Login Successful! " << Reset << White << "Welcome back, " << Bold << Gold << userName << Reset << White << "...\n" << Reset;
                for (long d = 0; d < 150000000; d++);
                return true;
            } else {
                cout << "\t     " << Red << "✖ Incorrect PIN. " << Gray << "Attempts remaining: " << Bold << Yellow << (3 - attempt) << "\n\n" << Reset;
            }
        }

        cout << "\t   " << Gray << "┌──────────────────────────────────────────────────────────────────┐\n";
        cout << "\t   │ " << Bold << Red << "✖ ACCESS DENIED: " << Reset << White << "Too many incorrect attempts. Exiting...        " << Gray << "│\n";
        cout << "\t   └──────────────────────────────────────────────────────────────────┘\n\n" << Reset;
        return false;
    }


    void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #endif
    }


    void showLoadingScreen() {
        clearScreen();
        cout << "\n\n";
        cout << Gold << "\t ╔══════════════════════════════════════════════════════════════════════╗\n";
        cout << Gold << "\t ║" << Dim << "                                                               [v1.0] " << Reset << Gold << "║\n";
        cout << Gold << "\t ║                                                                      ║\n";
        cout << Gold << "\t ║" << Bold << Red << "                        $$  M Y P O C K E T  $$                       " << Reset << Gold << "║\n";
        cout << Gold << "\t ║" << Gray << "                     Smart Student Expense Tracker                    " << Reset << Gold << "║\n";
        cout << Gold << "\t ║                                                                      ║\n";
        cout << Gold << "\t ╠══════════════════════════════════════════════════════════════════════╣\n";
        cout << Gold << "\t ║" << White << "           Track Daily Spending  |  Save Smart  |  Stay Ahead        " << Reset << Gold << " ║\n";
        cout << Gold << "\t ╚══════════════════════════════════════════════════════════════════════╝\n\n";
        cout << Reset;

        string statusText[] = {
            "Initializing workspace...",
            "Loading expense records...",
            "Preparing student dashboard...",
            "Almost ready..."
        };

        int totalBlocks = 50;

        for (int step = 0; step <= totalBlocks; step++) {
            int percent = (step * 100) / totalBlocks;
            int statusIndex = (step * 3) / totalBlocks;
            if (step == totalBlocks) statusIndex = 3;

            cout << "\r\t   " << Yellow << left << setw(49) << statusText[statusIndex]
                << Cyan << right << setw(3) << percent << "%" << Reset << "\n";

            cout << "\t   " << Gray << "┌────────────────────────────────────────────────────┐\n";
            cout << "\t   │ " << Reset;

            for (int i = 0; i < totalBlocks; i++) {
                if (i < step) {
                    cout << Green << "█";
                } else {
                    cout << Gray << "░";
                }
            }

            cout << Gray << " │\n";
            cout << "\t   └────────────────────────────────────────────────────┘" << Reset << flush;

            if (step < totalBlocks) {
                for (long d = 0; d < 250000; d++);
                cout << "\033[3A";
            }
        }

        cout << "\n\n\t   " << Bold << Green << "✔ System Ready! " << Reset << White << "Press Enter to continue..." << Reset;
        cin.get();
    }


    double calculateDailyLimit() {
        int remainingDays = daysInMonth - currentDay + 1;

        if (remainingDays <= 0) {
            remainingDays = 1;
        }

        if (monthlyLimit > 0) {
            return monthlyLimit / daysInMonth;
        }
        else {
            return balance / remainingDays;
        }
    }


    int chooseCategory() {
        cout << "\n\t   " << Bold << Cyan << "CATEGORIES\n" << Reset;
        for (int i = 1; i <= 5; i++) {
            cout << "\t     " << Yellow << "[" << i << "] " << White << getCategoryName(i) << "\n" << Reset;
        }

        int choice;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Choose Category (1-5): " << Reset << Yellow;
        cin >> choice;
        cout << Reset;
        while (cin.fail() || choice < 1 || choice > 5) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\t     " << Red << "✖ Invalid category. Enter 1 to 5.\n" << Reset;
            cout << "\t   " << Cyan << "▸ " << Bold << White << "Choose Category: " << Reset << Yellow;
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
        cout << Gold << "\t ╔══════════════════════════════════════════════════════════════════════╗\n";
        cout << Gold << "\t ║" << Bold << Cyan << "                            CATEGORY BUDGETS                           " << Reset << Gold << "║\n";
        cout << Gold << "\t ╚══════════════════════════════════════════════════════════════════════╝\n\n" << Reset;

        for (int c = 1; c <= 5; c++) {
            double spent = totalForCategory(c);

            cout << "\t   " << Yellow << "[" << c << "] " << Bold << White
                 << left << setw(12) << getCategoryName(c) << Reset
                 << Gray << "Spent: " << White << "Rs. "
                 << left << setw(10) << fixed << setprecision(2) << spent << Reset;

            if (categoryLimit[c] <= 0) {
                cout << Gray << "  No limit set\n" << Reset;
            } else {
                double percent = spent / categoryLimit[c] * 100;
                cout << Gray << "Limit: " << White << "Rs. " << categoryLimit[c]
                     << Gray << "  (" << (int)percent << "%)\n" << Reset;

                cout << "\t        " << Cyan << "[";
                int filled = (int)(percent / 10);
                if (filled > 10) {
                    filled = 10;
                }
                for (int i = 0; i < 10; i++) {
                    if (i < filled) {
                        cout << Green << "#";
                    } else {
                        cout << Gray << "-";
                    }
                }
                cout << Cyan << "]\n\n" << Reset;
            }
        }

        cout << "\t   " << Dim << White << "[0] Back to dashboard\n\n" << Reset;

        int pick;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "Change which budget (0-5): " << Reset << Yellow;
        cin >> pick;
        cout << Reset;
        while (cin.fail() || pick < 0 || pick > 5) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\t     " << Red << "✖ Invalid choice. Enter 0 to 5.\n" << Reset;
            cout << "\t   " << Cyan << "▸ " << Bold << White << "Change which budget: " << Reset << Yellow;
            cin >> pick;
            cout << Reset;
        }
        cin.ignore(1000, '\n');

        if (pick == 0) {
            return;
        }

        double limit;
        cout << "\t   " << Cyan << "▸ " << Bold << White << "New limit for "
             << getCategoryName(pick) << " (0 removes the limit): Rs. " << Reset << Green;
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

        cout << "\t     " << Bold << Green << "✔ Budget saved.\n" << Reset;
        cout << "\t   " << Dim << White << "Press Enter to continue..." << Reset;
        cin.get();
    }
}



    void addExpense() {
        clearScreen();
        cout << "\n\n";
        cout << Gold << "\t ╔══════════════════════════════════════════════════════════════════════╗\n";
        cout << Gold << "\t ║" << Bold << Cyan << "                             ADD EXPENSE                              " << Reset << Gold << "║\n";
        cout << Gold << "\t ╚══════════════════════════════════════════════════════════════════════╝\n\n" << Reset;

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

        // arrays mein store karo
        expenseTitle[expenseCount] = title;
        expenseAmount[expenseCount] = amount;
        expenseDay[expenseCount] = currentDay;
        expenseCategory[expenseCount] = category;
        expenseCount++;

        balance = balance - amount;
        dailyCategory[currentDay][category] += amount;   // 2D table update
        saveData();

        cout << "\n\t   " << Gray << "┌──────────────────────────────────────────────────────────────────┐\n";
        cout << "\t   │ " << Bold << Green << "✔ Expense Added! " << Reset << White << "Rs. " << fixed << setprecision(2)
            << left << setw(12) << amount << "in " << Bold << Gold << left << setw(32) << getCategoryName(category) << Reset << Gray << "│\n";
        cout << "\t   └──────────────────────────────────────────────────────────────────┘\n\n" << Reset;
        cout << "\t   " << Dim << White << "Press Enter to go back..." << Reset;
        cin.get();
    }


    void showDashboard() {

        int choice;

        while (true) {

            clearScreen();

            double dailyLimit = calculateDailyLimit();

            cout << "\n\n";


            cout << Gold << "\t  ╔══════════════════════════════════════════════════════════════════════╗\n";
            cout << Gold << "\t  ║                                                                      ║\n";

            cout << Gold << "\t  ║" << Bold << Red
                << "                           M Y   P O C K E T                          "
                << Reset << Gold << "║\n";

            cout << Gold << "\t  ║" << Gray
                << "                       YOUR MONEY. YOUR CONTROL.                      "
                << Reset << Gold << "║\n";

            cout << Gold << "\t  ║                                                                      ║\n";
            cout << Gold << "\t  ╠══════════════════════════════════════════════════════════════════════╣\n";


            cout << Gold << "\t  ║  " << Cyan << Bold << "DASHBOARD"
                << Reset << Gray << "             "
                << Reset << Gold << "                                    " << Green
                << Yellow << "●" << White << Bold << " ONLINE" << Reset << Gold << "  ║\n";

            cout << Gold << "\t  ║                                                                      ║\n";

            cout << Gold << "\t  ║  " << Red << Bold << "Welcome back, "
                << Bold << White << left << setw(54) << userName
                << Reset << Gold << "║\n";

            cout << Gold << "\t  ║  " << Gray << "PERIOD  "
                << Purple << Bold << "DAY " << currentDay
                << Reset << Gray << " / " << White << daysInMonth
                << Gray << "       REMAINING  "
                << Cyan << (daysInMonth - currentDay + 1)
                << Reset << Gold << "                              ║\n";

            cout << Gold << "\t  ╠══════════════════════════════════════════════════════════════════════╣\n";


            cout << Gold << "\t  ║" << Bold << Cyan
                << "  WALLET SUMMARY                                                      "
                << Reset << Gold << "║\n";

            cout << Gold << "\t  ║                                                                      ║\n";

            cout << Gold << "\t  ║      " << White << "AVAILABLE BALANCE"
                << Reset << Gold << "                    "
                << White << "MONTHLY BUDGET"
                << Reset << Gold << "             ║\n";

            cout << Gold << "\t  ║                                                                      ║\n";

            cout << Gold << "\t  ║      " << Bold << Purple << "Rs. "
                << right << setw(8) << fixed << setprecision(2) << balance
                << Reset << Gold << "                         " << Bold << Green
                << "Rs. " << right << setw(8) << monthlyLimit
                << Reset << Gold << "               ║\n";

            cout << Gold << "\t  ║                                                                      ║\n";

            cout << Gold << "\t  ╠══════════════════════════════════════════════════════════════════════╣\n";


            // ================= DAILY BUDGET =================

            cout << Gold << "\t  ║" << Bold << Cyan
                << "  DAILY BUDGET                                                        "
                << Reset << Gold << "║\n";

            cout << Gold << "\t  ║                                                                      ║\n";

            cout << Gold << "\t  ║      " << White << "TODAY'S EXPENSE"
                << Reset << Gold << "                      "
                << White << "TODAY'S LIMIT"
                << Reset << Gold << "              ║\n";

            cout << Gold << "\t  ║                                                                      ║\n";

            cout << Gold << "\t  ║      " << Bold << Red << "Rs. "
                << right << setw(8) << totalForDay(currentDay)
                << Reset << Gold << "                         " << Bold << Green
                << "Rs. " << right << setw(8) << dailyLimit
                << Reset << Gold << "               ║\n";

            cout << Gold << "\t  ║                                                                      ║\n";

            cout << Gold << "\t  ╠══════════════════════════════════════════════════════════════════════╣\n";



            cout << Gold << "\t  ║" << Bold << Cyan
                << "  ACCOUNT INSIGHTS                                                    "
                << Reset << Gold << "║\n";

            cout << Gold << "\t  ║                                                                      ║\n";

            cout << Gold << "\t  ║      " << Purple << "▸ "
                << White << "Current Balance     "
                << Purple << "Rs. " << fixed << setprecision(2) << balance
                << Reset << Gold << "                              ║\n";

            cout << Gold << "\t  ║      " << Cyan << "▸ "
                << White << "Remaining Days      "
                << White << (daysInMonth - currentDay + 1)
                << Reset << Gold << "                                        ║\n";

            cout << Gold << "\t  ║      " << Green << "▸ "
                << White << "Account Status      "
                << Green << Bold << "ACTIVE"
                << Reset << Gold << "                                    ║\n";

            cout << Gold << "\t  ║                                                                      ║\n";

            cout << Gold << "\t  ╠══════════════════════════════════════════════════════════════════════╣\n";
            

            cout << Gold << "\t  ║       " << Cyan << Bold << "[ 1 ] "
                << White << "Refresh Dashboard"
                << Gray << "                                      "
                << Reset << Gold << "  ║\n";

                cout << Gold << "\t  ║       " << Green << Bold << "[ 2 ] "
                << White << "Add Expense"
                << Gray << "                                            "
                << Reset << Gold << "  ║\n";

                cout << Gold << "\t  ║       " << Yellow << Bold << "[ 3 ] "
                << White << "Budgets"
                << Gray << "                                                  "
                << Reset << Gold << "  ║\n";


            cout << Gold << "\t  ║       " << Red << Bold << "[ 0 ] "
                << White << "Logout"
                << Gray << "                                            "
                << Reset << Gold << "       ║\n";
            cout << Gold << "\t  ╚══════════════════════════════════════════════════════════════════════╝\n"
                << Reset;




            cout << "\n\t   " << Cyan << "▸ "
                << Bold << White << "SELECT OPTION "
                << Gray << "[1 / 0] " << Reset << Cyan;

            cin >> choice;

            cout << Reset;

            if (cin.fail()) {

                cin.clear();
                cin.ignore(1000, '\n');

                cout << "\n\t   " << Red << Bold << "✖ INVALID INPUT"
                    << Reset;

                cout << "\n\t   " << Gray
                    << "Please enter a valid option (0 or 1)."
                    << Reset;

                for (long d = 0; d < 30000000; d++);

                continue;
            }

            cin.ignore(1000, '\n');


            if (choice == 1) {

                continue;
            } else if (choice == 2) {
                addExpense();
                continue;
            } else if (choice == 3) {
                manageBudgets();
                continue;
            }



            else if (choice == 0) {

                clearScreen();

                cout << "\n\n\n";

                cout << Gold << "\t       ╔══════════════════════════════════════════════╗\n";
                cout << Gold << "\t       ║                                              ║\n";

                cout << Gold << "\t       ║" << Bold << Cyan
                    << "                 LOGOUT SESSION               "
                    << Reset << Gold << "║\n";

                cout << Gold << "\t       ║                                              ║\n";
                cout << Gold << "\t       ╠══════════════════════════════════════════════╣\n";
                cout << Gold << "\t       ║                                              ║\n";

                cout << Gold << "\t       ║        " << Gray
                    << "Are you sure you want to leave?       "
                    << Gold << "║\n";

                cout << Gold << "\t       ║                                              ║\n";

                cout << Gold << "\t       ║        " << Green << "[1] "
                    << White << "Return to Dashboard               "
                    << Gold << "║\n";

                cout << Gold << "\t       ║        " << Red << "[0] "
                    << White << "Exit My Pocket                    "
                    << Gold << "║\n";

                cout << Gold << "\t       ║                                              ║\n";

                cout << Gold << "\t       ╚══════════════════════════════════════════════╝\n"
                    << Reset;


                int exitChoice;

                cout << "\n\t   " << Purple << "▸ "
                    << White << "YOUR SELECTION: " << Cyan;

                cin >> exitChoice;

                cout << Reset;

                if (cin.fail()) {

                    cin.clear();
                    cin.ignore(1000, '\n');

                    cout << "\n\t   " << Red
                        << "Invalid input! Returning to dashboard."
                        << Reset;

                    for (long d = 0; d < 30000000; d++);

                    continue;
                }

                cin.ignore(1000, '\n');


                if (exitChoice == 1) {

                    continue;
                }

                else if (exitChoice == 0) {

                    saveData();

                    clearScreen();

                    cout << "\n\n\n";

                    cout << Gold << "\t       ╔══════════════════════════════════════════════╗\n";
                    cout << Gold << "\t       ║                                              ║\n";

                    cout << Gold << "\t       ║" << Bold << Green
                        << "                   THANK YOU                  "
                        << Reset << Gold << "║\n";

                    cout << Gold << "\t       ║                                              ║\n";

                    cout << Gold << "\t       ║" << Bold << Red
                        << "               M Y   P O C K E T              "
                        << Reset << Gold << "║\n";

                    cout << Gold << "\t       ║                                              ║\n";

                    cout << Gold << "\t       ║       " << Gray
                        << "   Your finances, your control.        "
                        << Gold << "║\n";

                    cout << Gold << "\t       ║                                              ║\n";

                    cout << Gold << "\t       ║" << Dim << Gray
                        << "           SESSION ENDED SUCCESSFULLY         "
                        << Reset << Gold << "║\n";

                    cout << Gold << "\t       ║                                              ║\n";

                    cout << Gold << "\t       ╚══════════════════════════════════════════════╝\n"
                        << Reset;

                    cout << "\n\n";

                    break;
                }

                else {

                    cout << "\n\t   " << Red
                        << "Invalid option! Returning to dashboard."
                        << Reset;

                    for (long d = 0; d < 30000000; d++);

                    continue;
                }
            }


            else {

                cout << "\n\t   " << Red << Bold << "✖ INVALID OPTION!"
                    << Reset;

                cout << "\n\t   " << Gray
                    << "Please select 0 or 1."
                    << Reset;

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
            if (!login()) {
                return 0;
            }
        } else {
            setupProfile();
        }

        showDashboard();

        return 0;
    }
