// need to add warning when the category I'm adding will cross my income, printing out income percent bar would also help when assigning categories

#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <iomanip>
#include <cstring>
#include <fstream>
using namespace std;

// global variables
    int intInput;
    double doubleInput;
    char charInput = ' ';
    string stringInput;

// custom functions 

bool stringIsInteger(string str) {
    if (str.empty() || str.length() > 9) {
        return false;
    }
    bool isInteger = true;
    for (int i = 0; i < str.length(); i++) {
        if (!isdigit(static_cast<unsigned char>(str[i]))) {
            isInteger = false;
        }
    }
    return isInteger;
}

// reusable input validation

double validateDouble (double min = 0.0, double max = 100000000.0) {
    double returnVar;
    cin >> returnVar;
    while (cin.fail() || returnVar < min || returnVar > max) {
        cin.clear();
        cin.ignore(100,'\n');
        cout << "Invalid input, please try again: ";
        cin >> returnVar;
    }
    return returnVar;
}

string validateString () {
    string returnVar;
    getline(cin >> ws, returnVar);
    while (cin.fail()) {
        cin.clear();
        cin.ignore(100,'\n');
        cout << "Invalid input, please try again: ";
        cin >> returnVar;
    }
    return returnVar;
}

char validateChar(const char restrictions[] = "") {
    char returnVar;

    while (true) {
        cin >> returnVar;

        // Flush the rest of the line character-by-character until newline
        while (cin.get() != '\n') {
            // discard extra characters
        }

        returnVar = tolower(returnVar);

        if (restrictions == nullptr || strlen(restrictions) == 0) {
            return returnVar;
        }

        for (size_t i = 0; i < strlen(restrictions); i++) {
            if (returnVar == tolower(restrictions[i])) {
                return returnVar;
            }
        }

        cout << "Invalid input, please try again: ";
    }
}

int validateInt(const char restrictions[] = "") {
    char inputChar;

    while (true) {
        cin >> inputChar;

        // Flush the rest of the line until newline
        while (cin.get() != '\n') {
            // discard extra characters
        }

        // First, make sure the character is actually a digit ('0'-'9')
        if (inputChar >= '0' && inputChar <= '9') {
            // If no restrictions were passed, any digit 0-9 is valid
            if (restrictions == nullptr || strlen(restrictions) == 0) {
                return inputChar - '0';
            }

            // Check if the digit is in the allowed C-string
            for (size_t i = 0; i < strlen(restrictions); i++) {
                if (inputChar == restrictions[i]) {
                    return inputChar - '0'; // Convert char '3' -> int 3
                }
            }
        }

        cout << "Invalid input, please try again: ";
    }

    return inputChar;
}
    

// initialize global structures and vectors

struct monthlyIncome {
    string name;
    double incomeAmountAverage;
};
vector<monthlyIncome> monthlyIncomes;

struct investingSource {
    string name;
    double startingBalance = 0.0;
    double investAmountMonthly;
    int investmentType;
};
vector<investingSource> investingSources;
string investingTypes [4] = {
    "SP_500",
    "NASDAQ_100_TECH_ETF",
    "TREASURY_10_YEAR_BOND",
    "BITCOIN_SPOT_ETF"
};

struct savingsSource {
    string name;
    double startingBalance = 0.0;
    double investAmountMonthly;
};
vector<savingsSource> savingsSources;

struct userCategory {
    string name;
    double amount = 0.0;
};
vector<userCategory> userCategories;

// filling up data

void printIncome() {
    for (int i = 0; i < monthlyIncomes.size(); i++) {
        cout << (i+1) << "-----------\n";
        cout << "Name: " << monthlyIncomes[i].name;
        cout << "\nMonthly estimate: $" << setprecision(2) << fixed << monthlyIncomes[i].incomeAmountAverage << "\n\n";
    }
}

void modifyIncome(int i = -1) {
    if (!(i == -1)) {
        // fresh start

        cout << "Enter a name for income # " << (i+1) << ": ";
        stringInput = validateString();

        monthlyIncomes.push_back({stringInput});

        cout << "Enter pay frequency (w for weekly, b for bimonthly, m for monthly): ";
        charInput = validateChar("wbm");

        cout << "Enter paycheck amount in $: ";
        doubleInput = validateDouble();

        switch(tolower(charInput)) {
            case 'w': doubleInput = (doubleInput * 52)/12; break;
            case 'b': doubleInput = (doubleInput * 24)/12; break;
            case 'm': break;
            default: cout << "Fatal error: encountered issue when averaging cost"; break;
        }

        monthlyIncomes[i].incomeAmountAverage = doubleInput;

        cout << "Would you like to enter another income source? (enter 'y' for yes or 'n' for no): ";
        charInput = validateChar("yn");
        
    } else {
        // already has data, meaning user wants to edit

        cout << "\nLet's edit up income!\n";
        cout << "What would you like to edit? Enter the corresponding number from the list: ";
        
        char passString[11] = {0};
        int count = monthlyIncomes.size();

        if (count > 9) {
            count = 9;
        }

        for (int i = 0; i < count; i++) {
            passString[i] = (i + 1) + '0'; // Convert int 1 -> char '1'
        }

        passString[count] = 'a';
        passString[count + 1] = '\0';

        cout << "Enter a number to edit, or 'a' to add: ";
        char selection = validateChar(passString);
        
        if (selection == 'a') {
            modifyIncome(monthlyIncomes.size());

            printIncome();

            cout << "\nWould you like to edit anything else? (y/n): ";
            charInput = validateChar("yn");

            return;
        }
        intInput = selection - '0';

        cout << "Would you like to edit or delete entry #" << intInput << "? (enter 'e' to edit or 'd' to delete): ";
        charInput = validateChar("ed");

        if (tolower(charInput) == 'd') {
            monthlyIncomes.erase(monthlyIncomes.begin() + (intInput - 1));
            cout << "Action completed.\n\n";
        } else {
            cout << "What data would you like to edit? (enter 'n' for name or 'a' for amount): ";
            charInput = validateChar("na");

            if (tolower(charInput) == 'n') {
                cout << "Enter a new name: ";
                stringInput = validateString();

                monthlyIncomes[(intInput - 1)].name = stringInput;
                cout << "Action completed.\n\n";
            } else {
                cout << "Enter a new amount in $: ";
                doubleInput = validateDouble();

                cout << "Enter new pay frequency (w for weekly, b for bimonthly, m for monthly): ";
                charInput = validateChar("wbm");

                switch(tolower(charInput)) {
                    case 'w': doubleInput = (doubleInput * 52)/12; break;
                    case 'b': doubleInput = (doubleInput * 24)/12; break;
                    case 'm': break;
                    default: cout << "Fatal error: encountered issue when averaging cost"; break;
                }

                monthlyIncomes[(intInput - 1)].incomeAmountAverage = doubleInput;
            }

        }

        printIncome();

        if (monthlyIncomes.empty()) {
            cout << "\nNo income sources left to edit.\n";
        }

        cout << "\nWould you like to edit anything else? (enter 'y' or 'n'): ";
        charInput = validateChar("yn");
    }
}

void printInvesting() {
    for (int i = 0; i < investingSources.size(); i++) {
        cout << (i+1) << "-----------\n";
        cout << "Name: " << investingSources[i].name;
        cout << "\nStarting Balance: $" << setprecision(2) << fixed << investingSources[i].startingBalance;
        cout << "\nMonthly Investing Amount: $" << setprecision(2) << fixed << investingSources[i].investAmountMonthly;
        cout << "\nInvestment type: " << investingSources[i].investmentType << " (" << investingTypes[investingSources[i].investmentType - 1] << ")" << "\n\n";
    }
}

void modifyInvesting(int i = -1) {
    if (i != -1) {
        cout << "Enter a name for investment plan # " << (i + 1) << ": ";
        stringInput = validateString();

        investingSources.push_back({stringInput});

        cout << "Enter a starting balance in $: ";
        doubleInput = validateDouble();

        investingSources[i].startingBalance = doubleInput;

        cout << "Enter the amount of money you would like to invest at the start of each month: ";
        doubleInput = validateDouble();

        investingSources[i].investAmountMonthly = doubleInput;

        cout << "\nSelect your type of investment from the list below by entering the corresponding number: \n";
        cout << "1. S&P 500 (~0.80% est. monthly interest, Best for: Long-term growth across the 500 largest U.S. companies.)\n";
        cout << "2. NASDAQ-100 Tech ETF (~1.00% est. monthly interest, Best for: Aggressive, tech-heavy growth with higher risk.)\n";
        cout << "3. 10-Year U.S. Treasury Notes / Bond ETF (~0.35% est. monthly interest, Best for: Safe, government-backed steady income.)\n";
        cout << "4. Bitcoin (BTC) Spot / ETF (~1.50%+ est. monthly interest, Best for: High-risk, speculative growth with extreme price swings.)\n";
        
        intInput = validateInt("1234");

        investingSources[i].investmentType = intInput;

        cout << "Would you like to enter another investment plan? (enter 'y' for yes or 'n' for no): ";
        charInput = validateChar("yn");
    } else {

        cout << "\nLet's edit up investing!\n";
        cout << "What would you like to edit? Enter the corresponding number from the list: ";
        
        char passString[11] = {0};
        int count = investingSources.size();

        if (count > 9) {
            count = 9;
        }

        for (int i = 0; i < count; i++) {
            passString[i] = (i + 1) + '0'; // Convert int 1 -> char '1'
        }

        passString[count] = 'a';
        passString[count + 1] = '\0';

        cout << "Enter a number to edit, or 'a' to add: ";
        char selection = validateChar(passString);

        if (selection == 'a') {
            modifyInvesting(investingSources.size());

            printInvesting();

            cout << "\nWould you like to edit anything else? (y/n): ";
            charInput = validateChar("yn");

            return;
        }

        intInput = selection - '0';

        int selectedIndex = intInput - 1;

        cout << "Would you like to edit or delete entry #" << intInput << "? (enter 'e' to edit or 'd' to delete): ";
        charInput = validateChar("ed");

        if (tolower(charInput) == 'd') {
            investingSources.erase(investingSources.begin() + (intInput - 1));
            cout << "Action completed.\n\n";
        } else {
            cout << "What data would you like to edit? (enter 'n' for name, 's' for starting balance, 'i' for monthly investing amount, and 't' for investment type): ";
            charInput = validateChar("nsit");

            switch (charInput) {
                case 'n':
                cout << "Enter a new name: ";
                stringInput = validateString();
                investingSources[(intInput - 1)].name = stringInput;
                cout << "Action completed.\n\n";
                break;

                case 's':
                cout << "Enter a new starting balance in $: ";
                doubleInput = validateDouble();
                investingSources[(intInput - 1)].startingBalance = doubleInput;
                break;

                case 'i': 
                cout << "Enter a new monthly investing amount in $: ";
                doubleInput = validateDouble();
                investingSources[(intInput - 1)].investAmountMonthly = doubleInput;
                break;

                case 't': 
                cout << "\nSelect a new type of investment from the list below by entering the corresponding number: \n";
                cout << "1. S&P 500 (~0.80% est. monthly interest, Best for: Long-term growth across the 500 largest U.S. companies.)\n";
                cout << "2. NASDAQ-100 Tech ETF (~1.00% est. monthly interest, Best for: Aggressive, tech-heavy growth with higher risk.)\n";
                cout << "3. 10-Year U.S. Treasury Notes / Bond ETF (~0.35% est. monthly interest, Best for: Safe, government-backed steady income.)\n";
                cout << "4. Bitcoin (BTC) Spot / ETF (~1.50%+ est. monthly interest, Best for: High-risk, speculative growth with extreme price swings.)\n";
                
                intInput = validateInt("1234");
                investingSources[selectedIndex].investmentType = intInput;
                break;

                default: break;

            }

        }

        printInvesting();

        if (investingSources.empty()) {
            cout << "\nNo investing sources left to edit.\n";
        }

        cout << "\nWould you like to edit anything else? (enter 'y' or 'n'): ";
        charInput = validateChar("yn");
    }
}

void printSaving() {
    for (int i = 0; i < savingsSources.size(); i++) {
        cout << (i+1) << "-----------\n";
        cout << "Name: " << savingsSources[i].name;
        cout << "\nStarting Balance: $" << setprecision(2) << fixed << savingsSources[i].startingBalance;
        cout << "\nMonthly Investing Amount: $" << setprecision(2) << fixed << savingsSources[i].investAmountMonthly << "\n\n";
    }
}

void modifySaving(int i = -1) {
    if (!(i == -1)) {
        cout << "Enter a name for savings plan # " << (i + 1) << ": ";
        stringInput = validateString();

        savingsSources.push_back({stringInput});

        cout << "Enter a starting balance in $: ";
        doubleInput = validateDouble();

        savingsSources[i].startingBalance = doubleInput;

        cout << "Enter the amount of money you would like to invest at the start of each month: ";
        doubleInput = validateDouble();

        savingsSources[i].investAmountMonthly = doubleInput;

        cout << "Would you like to enter another savings plan? (enter 'y' for yes or 'n' for no): ";
        charInput = validateChar("yn");
    } else {
        cout << "\nLet's edit up savings!\n";
        cout << "What would you like to edit? Enter the corresponding number from the list: ";
        
        char passString[11] = {0};
        int count = savingsSources.size();

        if (count > 9) {
            count = 9;
        }

        for (int i = 0; i < count; i++) {
            passString[i] = (i + 1) + '0'; // Convert int 1 -> char '1'
        }

        passString[count] = 'a';
        passString[count + 1] = '\0';

        cout << "Enter a number to edit, or 'a' to add: ";
        char selection = validateChar(passString);

        if (selection == 'a') {
            modifySaving(savingsSources.size());

            printSaving();

            cout << "\nWould you like to edit anything else? (y/n): ";
            charInput = validateChar("yn");

            return;
        }

        intInput = selection - '0';

        cout << "Would you like to edit or delete entry #" << intInput << "? (enter 'e' to edit or 'd' to delete): ";
        charInput = validateChar("ed");

        if (tolower(charInput) == 'd') {
            savingsSources.erase(savingsSources.begin() + (intInput - 1));
            cout << "Action completed.\n\n";
        } else {
            cout << "What data would you like to edit? (enter 'n' for name, 's' for starting balance, and 'i' for monthly investing amount): ";
            charInput = validateChar("nsi");

            switch (charInput) {
                case 'n':
                cout << "Enter a new name: ";
                stringInput = validateString();
                savingsSources[(intInput - 1)].name = stringInput;
                cout << "Action completed.\n\n";
                break;

                case 's':
                cout << "Enter a new starting balance in $: ";
                doubleInput = validateDouble();
                savingsSources[(intInput - 1)].startingBalance = doubleInput;
                break;

                case 'i': 
                cout << "Enter a new monthly savings amount in $: ";
                doubleInput = validateDouble();
                savingsSources[(intInput - 1)].investAmountMonthly = doubleInput;
                break;

                default: break;

            }

        }

        printSaving();

        if (savingsSources.empty()) {
            cout << "\nNo savings sources left to edit.\n";
        }

        cout << "\nWould you like to edit anything else? (enter 'y' or 'n'): ";
        charInput = validateChar("yn");
    }
        
}

void printCategories() {
    for (int i = 0; i < userCategories.size(); i++) {
        cout << (i+1) << "-----------\n";
        cout << "Name: " << userCategories[i].name;
        cout << "\nAmount: $" << setprecision(2) << fixed << userCategories[i].amount << "\n\n";
    }
}

void modifyCategory(int i = -1) {
    vector<string> categoryNames = { "Rent", "Utilities", "Internet", "Cell phone", "Groceries", "Eating out", "Transportation", "Gas & fuel", "Car insurance", "Health insurance", "Medical & dental", "Debt payments", "Savings & investments", "Subscriptions", "Entertainment", "Personal care", "Clothing", "Gifts & donations", "Miscellaneous" };    cout << "\n\nStage 4 out of x - Category setup.\n";

    if (!(i == -1)) {
        for (int j = 0; j < categoryNames.size(); j += 3) {
            for (int k = j; k < j + 3 && k < categoryNames.size(); k++) {
                cout << left << setw(28)
                    << to_string(k + 1) + ". " + categoryNames[k];
            }
        cout << '\n';
        }

        cout << "\n\nEnter a number from the list to quick add, or enter a name manually: ";
        getline(cin >> ws, stringInput);

        while (stringIsInteger(stringInput) && (stoi(stringInput) < 1 || stoi(stringInput) > categoryNames.size())) {
            cout << "Your choice doesn't exist in the list! Please choose a valid item or enter a name manually: ";
            getline(cin >> ws, stringInput);
        }

        if (stringIsInteger(stringInput)) {
            userCategories.push_back({categoryNames[stoi(stringInput) - 1]});
        } else {
            userCategories.push_back({stringInput});
        }

        cout << "What is the amount of money you would like to allocate to category " << userCategories[i].name << "?: ";
        doubleInput = validateDouble();

        userCategories[i].amount = doubleInput;

        double totalMoney = 0.0;
        for (int i = 0; i < monthlyIncomes.size(); i++) {
            totalMoney += monthlyIncomes[i].incomeAmountAverage;
        }

        for (int i = 0; i < userCategories.size(); i++) {
            totalMoney -= userCategories[i].amount;
        }

        cout << "\n($" << totalMoney << ") left for the month";
        cout << "\nWould you like to enter another category? (enter 'y' for yes or 'n' for no): ";
        charInput = validateChar("yn");
    } else {
        cout << "\nLet's edit up categories!\n";
        cout << "What would you like to edit? Enter the corresponding number from the list: ";
        
        char passString[11] = {0};
        int count = userCategories.size();

        if (count > 9) {
            count = 9;
        }

        for (int i = 0; i < count; i++) {
            passString[i] = (i + 1) + '0'; // Convert int 1 -> char '1'
        }

        passString[count] = 'a';
        passString[count + 1] = '\0';

        cout << "Enter a number to edit, or 'a' to add: ";
        char selection = validateChar(passString);

        if (selection == 'a') {
            modifyCategory(userCategories.size());

            printCategories();  

            cout << "\nWould you like to edit anything else? (y/n): ";
            charInput = validateChar("yn");

            return;
        }

intInput = selection - '0';
        cout << "Would you like to edit or delete entry #" << intInput << "? (enter 'e' to edit or 'd' to delete): ";
        charInput = validateChar("ed");

        if (tolower(charInput) == 'd') {
            userCategories.erase(userCategories.begin() + (intInput - 1));
            cout << "Action completed.\n\n";
        } else {
            cout << "What data would you like to edit? (enter 'n' for name, and 'a' for amount): ";
            charInput = validateChar("na");

            switch (charInput) {
                case 'n':
                cout << "Enter a new name: ";
                stringInput = validateString();
                userCategories[(intInput - 1)].name = stringInput;
                cout << "Action completed.\n\n";
                break;

                case 'a': 
                cout << "Enter a new amount in $: ";
                doubleInput = validateDouble();
                userCategories[(intInput - 1)].amount = doubleInput;
                break;

                default: break;

                printCategories();

                cout << "\nWould you like to edit anything else? (y/n): ";
                charInput = validateChar("yn");
            }
    }
}
}

// write to file
void fileWrite() {
    ofstream data("budgeting-app-data.txt"); 
    if (data) {
        // print all incomes
        data << "<incomes>" << endl;
        for (int i = 0; i < monthlyIncomes.size(); i++) {
            data << monthlyIncomes[i].name << endl;
            data << monthlyIncomes[i].incomeAmountAverage << endl;
        }

        data << "<investing>" << endl;
        for (int i = 0; i < investingSources.size(); i++) {
            data << investingSources[i].name << endl;
            data << investingSources[i].startingBalance << endl;
            data << investingSources[i].investAmountMonthly << endl;
            data << investingSources[i].investmentType << endl;
        }

        data << "<savings>" << endl;
        for (int i = 0; i < savingsSources.size(); i++) {
            data << savingsSources[i].name << endl;
            data << savingsSources[i].startingBalance << endl;
            data << savingsSources[i].investAmountMonthly << endl;
        }

        data << "<categories>" << endl;
        for (int i = 0; i < userCategories.size(); i++) {
            data << userCategories[i].name << endl;
            data << userCategories[i].amount << endl;
        }

        data << "<end>" << endl;


    } else {
        cout << "Fatal error: file could not be opened.";
    }

    data.close(); 

    if (!data) {
        cout << "Error: data could not be saved completely.\n";
    }
}

bool fileRead() {
    ifstream data ("budgeting-app-data.txt");

    if (!data) {
        return false;
    }

    // clear vectors to avoid any issues
    monthlyIncomes.clear();
    investingSources.clear();
    savingsSources.clear();
    userCategories.clear();

    string line;

    // skip the first line of the file
    getline(data, line); 

    // populate incomes
    while (getline(data, line) && line != "<investing>") {
        monthlyIncome income;

        income.name = line;

        if (!(data >> income.incomeAmountAverage)) {
            return false;
        }

        data.ignore(1000, '\n');

        monthlyIncomes.push_back(income);
    }

    // populate investing

    while (getline(data, line) && line != "<savings>") {
        investingSource investing;

        investing.name = line;

    if (!(data >> investing.startingBalance
           >> investing.investAmountMonthly
           >> investing.investmentType)) {
    return false;
    }
        data.ignore(1000, '\n');

        investingSources.push_back(investing);
    }

    // populate savings

    while (getline(data, line) && line != "<categories>") {
        savingsSource savings;

        savings.name = line;

        if (!(data >> savings.startingBalance
                >> savings.investAmountMonthly)) {
            return false;
        }

        data.ignore(1000, '\n');

        savingsSources.push_back(savings);
    }

    // populate categories

    while (getline(data, line) && line != "<end>") {
        userCategory categories;

        categories.name = line;

        if (!(data >> categories.amount)) {
            return false;
        }

        data.ignore(1000, '\n');

        userCategories.push_back(categories);
    }

    data.close();
    return true;
}

// onboarding process

void userOnboarding() {
    
    //start onboarding 

    cout << "Welcome to the budgeting app.\n";
    
    // 1. Income setup
    cout << "\n\nStage 1 out of x  - Income Setup.\n";

    for (int i = 0; !(tolower(charInput) == 'n'); i++) {
        modifyIncome(i);
    }

    // Income setup confirmation

    cout << "\n\nConfirm your choice!\n";

    printIncome();

    cout << "\nWould you like to edit anything? (enter 'y' or 'n'): ";
    charInput = validateChar("yn");

    while (tolower(charInput) == 'y') {
       modifyIncome();
    }

    // important to ensure for loop doesn't skip
    charInput = ' ';

    //2. Investing plan
    cout << "\n\nStage 2 out of x  - Investment Setup.\n";
    cout << "Would you like to set up an investment plan? (enter 'y' or 'n'): ";
    charInput = validateChar("yn");

    for (int i = 0; !(tolower(charInput) == 'n'); i++) {
        modifyInvesting(i);
    }
    
    cout << "\n\nConfirm your choice!\n";

    printInvesting();

    cout << "\nWould you like to edit anything? (enter 'y' or 'n'): ";
    charInput = validateChar("yn");

    while (tolower(charInput) == 'y') {
       modifyInvesting();
    }

    // important to ensure for loop doesn't skip
    charInput = ' ';

    //3. Savings plan
    cout << "\n\nStage 3 out of x  - Savings plan setup.\n";
    cout << "Would you like to set up an savings plan? (enter 'y' or 'n'): ";
    charInput = validateChar("yn");

    for (int i = 0; !(tolower(charInput) == 'n'); i++) {
        modifySaving(i);
    }

    if (!savingsSources.empty()) {
        cout << "\n\nConfirm your choice!\n";
        printSaving();

        cout << "\nWould you like to edit anything? (y/n): ";
        charInput = validateChar("yn");

        while (charInput == 'y') {
            modifySaving();
        }
    }
    
    // important to ensure for loop doesn't skip
    charInput = ' ';

    // 4. Categories

    for (int i = 0; !(tolower(charInput) == 'n'); i++) {
        modifyCategory(i);
    }

    if (!userCategories.empty()) {
        cout << "\n\nConfirm your choice!\n";
        printCategories();

        cout << "\nWould you like to edit anything? (y/n): ";
        charInput = validateChar("yn");

        while (charInput == 'y') {
            modifyCategory();
        }
    }
        
    // important to ensure for loop doesn't skip
    charInput = ' ';
}

int main() {
  //  if file is empty, initialize onboarding, else go straight to dashboard
    if (!fileRead()) {
        userOnboarding();
        fileWrite();
  } else {
        cout << "File detected! Welcome back.\n\n";
        cout << "Your incomes\n";
        printIncome();
        cout << "Your investing\n";
        printInvesting();
        cout << "Your savings\n";
        printSaving();
        cout << "Your categories\n";
        printCategories();
  }
  return 0;
}
