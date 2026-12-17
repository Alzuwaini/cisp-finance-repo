// File:    main.cpp
// Project: cisp-finance-repo (CISP Personal Finance App)
// Purpose: Runs setup the first time, then shows the dashboard and the
//          action menu until the user saves and exits.
// Book:    Gaddis C++ 8e Program 6-10 (menu with named choices, do-while
//          + switch), Sec. 6.10 (no global variables), Ch. 7 and 11
//          (arrays of structs passed to functions).

#include <iostream>
#include <iomanip>
#include <cmath>
#include "FinanceTypes.h"
#include "InputDateUtils.h"
#include "BudgetManager.h"
#include "InvestmentSim.h"
#include "FileManager.h"
using namespace std;

// Function prototypes
double getUnallocated(const Income incomes[], int numIncomes,
                      const Category cats[], int numCats,
                      const Account investments[], int numInv,
                      const Account savings[], int numSav);
void runSetup(Income incomes[], int &numIncomes, Account investments[],
              int &numInv, Account savings[], int &numSav, Category cats[],
              int &numCats, Transaction trans[], int numTrans, Date today);
void showDashboard(Date today, Date start,
                   const Income incomes[], int numIncomes,
                   const Account investments[], int numInv,
                   const Account savings[], int numSav,
                   const Category cats[], int numCats,
                   const Transaction trans[], int numTrans);
void showActions();
void manageUnallocated(double freeMoney, Category cats[], int numCats,
                       Account investments[], int numInv,
                       Account savings[], int numSav, Date today);

int main()
{
    // Menu choices (named constants, like Program 6-10)
    const int ADD_TRANS = 1, EDIT_TRANS = 2, EDIT_INCOME = 3, RECENT = 4,
              HISTORY = 5, REPORT = 6, EDIT_CATS = 7, EDIT_INVEST = 8,
              EDIT_SAVINGS = 9, UNALLOCATED = 10, SEARCH = 11,
              SAVE_EXIT = 12;

    Income incomes[MAX_INCOMES];
    Account investments[MAX_ACCOUNTS];
    Account savings[MAX_ACCOUNTS];
    Category cats[MAX_CATEGORIES];
    Transaction trans[MAX_TRANS];
    int numIncomes = 0, numInv = 0, numSav = 0, numCats = 0, numTrans = 0;
    Date today, start;
    int choice = 0, projYears;
    double income;

    cout << fixed << showpoint << setprecision(2);
    cout << "=== Personal Finance App ===\n";
    today = getValidDate("Enter today's date:");

    if (loadData(start, incomes, numIncomes, investments, numInv, savings,
                 numSav, cats, numCats, trans, numTrans))
    {
        cout << "\nSaved data found. Welcome back!\n";
        while (dateToSerialDays(today) < dateToSerialDays(start))
        {
            cout << "Today cannot be before your start date (";
            displayDate(start);
            cout << ").\n";
            today = getValidDate("Enter today's date:");
        }
    }
    else
    {
        numIncomes = numInv = numSav = numCats = numTrans = 0;  // clear a bad file
        start = today;
        runSetup(incomes, numIncomes, investments, numInv, savings, numSav,
                 cats, numCats, trans, numTrans, today);
    }

    while (choice != SAVE_EXIT && !cin.eof())
    {
        saveData(start, incomes, numIncomes, investments, numInv, savings,
                 numSav, cats, numCats, trans, numTrans);    // save every time
        income = totalIncome(incomes, numIncomes);

        showDashboard(today, start, incomes, numIncomes,
                      investments, numInv, savings, numSav, cats, numCats,
                      trans, numTrans);
        choice = getValidInt("\nChoose an action (1-12): ", ADD_TRANS, SAVE_EXIT);
        cout << endl;

        switch (choice)
        {
            case ADD_TRANS:
                addTransaction(trans, numTrans, cats, numCats, today);
                break;
            case EDIT_TRANS:
                editTransaction(trans, numTrans, cats, numCats, today);
                break;
            case EDIT_INCOME:
                editIncomes(incomes, numIncomes);
                break;
            case RECENT:
                showRecent(trans, numTrans, cats);
                break;
            case HISTORY:
                showMonthHistory(trans, numTrans, cats, numCats, income);
                break;
            case REPORT:
                projYears = getValidInt("Years to project (1-50): ", 1, MAX_YEARS);
                saveReport(today, incomes, numIncomes, investments,
                           numInv, savings, numSav, cats, numCats, trans,
                           numTrans, projYears);
                break;
            case EDIT_CATS:
                editCategories(cats, numCats, trans, numTrans, today, income,
                               totalMonthly(investments, numInv) +
                               totalMonthly(savings, numSav));
                break;
            case EDIT_INVEST:
                editAccounts(investments, numInv, false, income,
                             totalBudgets(cats, numCats) +
                             totalMonthly(savings, numSav), today);
                break;
            case EDIT_SAVINGS:
                editAccounts(savings, numSav, true, income,
                             totalBudgets(cats, numCats) +
                             totalMonthly(investments, numInv), today);
                break;
            case UNALLOCATED:
                manageUnallocated(getUnallocated(incomes, numIncomes, cats,
                                  numCats, investments, numInv, savings, numSav),
                                  cats, numCats, investments, numInv,
                                  savings, numSav, today);
                break;
            case SEARCH:
                searchTransactions(trans, numTrans, cats);
                break;
        }

        if (choice != SAVE_EXIT)
        {
            cout << "\nPress Enter to return to the dashboard...";
            cin.get();                                // wait for Enter (Ch. 3)
        }
    }

    if (!cin.eof())      // if input ended, keep the last good save
        saveData(start, incomes, numIncomes, investments, numInv, savings,
                 numSav, cats, numCats, trans, numTrans);
    cout << "Your data is saved in " << DATA_FILE << ". Goodbye!\n";
    return 0;
}

// Income minus every planned amount.
double getUnallocated(const Income incomes[], int numIncomes,
                      const Category cats[], int numCats,
                      const Account investments[], int numInv,
                      const Account savings[], int numSav)
{
    double freeMoney = totalIncome(incomes, numIncomes)
                       - totalBudgets(cats, numCats)
                       - totalMonthly(investments, numInv)
                       - totalMonthly(savings, numSav);
    if (freeMoney > -EPSILON && freeMoney < EPSILON)
        freeMoney = 0.0;                   // avoids showing -0.00
    return freeMoney;
}

// First run: income, investing, savings, then categories.
void runSetup(Income incomes[], int &numIncomes, Account investments[],
              int &numInv, Account savings[], int &numSav, Category cats[],
              int &numCats, Transaction trans[], int numTrans, Date today)
{
    double income, freeMoney;
    cout << "\nNo saved data yet, so let's set up your budget.\n";

    cout << "\n--- Stage 1 of 4: Income ---\n";
    do
    {
        addIncome(incomes, numIncomes);
    } while (numIncomes < MAX_INCOMES &&
             getYesNo("Add another income source? (Y/N): "));
    showIncomes(incomes, numIncomes);
    if (getYesNo("Edit anything? (Y/N): "))
        editIncomes(incomes, numIncomes);
    income = totalIncome(incomes, numIncomes);

    cout << "\n--- Stage 2 of 4: Investing (optional) ---\n";
    if (getYesNo("Set up an investment plan? (Y/N): "))
    {
        do
        {
            addAccount(investments, numInv, false,
                       income - totalMonthly(investments, numInv), today);
        } while (numInv < MAX_ACCOUNTS &&
                 getYesNo("Add another investment plan? (Y/N): "));
        showAccounts(investments, numInv, today);
        if (getYesNo("Edit anything? (Y/N): "))
            editAccounts(investments, numInv, false, income, 0.0, today);
    }

    cout << "\n--- Stage 3 of 4: Savings (optional) ---\n";
    if (getYesNo("Set up a savings plan? (Y/N): "))
    {
        do
        {
            addAccount(savings, numSav, true, income - totalMonthly(investments,
                       numInv) - totalMonthly(savings, numSav), today);
        } while (numSav < MAX_ACCOUNTS &&
                 getYesNo("Add another savings plan? (Y/N): "));
        showAccounts(savings, numSav, today);
        if (getYesNo("Edit anything? (Y/N): "))
            editAccounts(savings, numSav, true, income,
                         totalMonthly(investments, numInv), today);
    }

    cout << "\n--- Stage 4 of 4: Categories ---\n";
    do
    {
        freeMoney = getUnallocated(incomes, numIncomes, cats, numCats,
                                   investments, numInv, savings, numSav);
        showIncomeBar(income, income - freeMoney);
        addCategory(cats, numCats, freeMoney);
    } while (numCats < MAX_CATEGORIES &&
             getYesNo("Add another category? (Y/N): "));
    if (getYesNo("Edit anything? (Y/N): "))
        editCategories(cats, numCats, trans, numTrans, today, income,
                       totalMonthly(investments, numInv) +
                       totalMonthly(savings, numSav));

    freeMoney = getUnallocated(incomes, numIncomes, cats, numCats,
                               investments, numInv, savings, numSav);
    if (freeMoney > EPSILON)
        cout << "\nNote: $" << freeMoney << " is still unallocated. "
             << "Use action 10 to put it to work.\n";
    else if (freeMoney < -EPSILON)
        cout << "\nWarning: your plan is $" << -freeMoney
             << " over your income.\n";
}

// The main screen (layout from the meeting mockup).
void showDashboard(Date today, Date start,
                   const Income incomes[], int numIncomes,
                   const Account investments[], int numInv,
                   const Account savings[], int numSav,
                   const Category cats[], int numCats,
                   const Transaction trans[], int numTrans)
{
    double income = totalIncome(incomes, numIncomes);
    double spent = spentInMonth(trans, numTrans, -1, today);
    double invMonthly = totalMonthly(investments, numInv);
    double savMonthly = totalMonthly(savings, numSav);
    double planned = totalBudgets(cats, numCats) + invMonthly + savMonthly;

    cout << "\n==================================================\n";
    cout << "Month: " << MONTH_NAMES[today.month - 1] << " " << today.year
         << "        Today: ";
    displayDate(today);
    cout << "\nTracking since ";
    displayDate(start);
    cout << ": ";
    displayElapsedTime(start, today);

    cout << "\n\nCategories ------------------------\n";
    showCategories(cats, numCats, trans, numTrans, today);

    cout << "\nIncome ----------------------------\n";
    cout << "Monthly estimate:  $" << income << endl;
    cout << "Unallocated:       $"
         << getUnallocated(incomes, numIncomes, cats, numCats, investments,
                           numInv, savings, numSav) << endl;
    cout << "Spent this month:  $" << spent << "   "
         << cashStatus(income - spent) << endl;
    showIncomeBar(income, planned);
    cout << "# of sources:      " << numIncomes << endl;

    cout << "\nInvesting -------------------------\n";
    cout << "This month's investment: $" << invMonthly << endl;
    showAccounts(investments, numInv, today);

    cout << "\nSavings ---------------------------\n";
    cout << "This month's entry: $" << savMonthly << endl;
    showAccounts(savings, numSav, today);

    showActions();
}

// The action list in two columns.
void showActions()
{
    cout << "\nActions:\n"
         << " 1. Add transaction            7. Edit categories\n"
         << " 2. Edit transaction           8. Edit investment plan\n"
         << " 3. Edit income sources        9. Edit savings plan\n"
         << " 4. View recent transactions  10. Manage unallocated money\n"
         << " 5. View month history        11. Search transactions\n"
         << " 6. View report + projection  12. Save and exit\n";
}

// Moves unallocated money into a category, investment, or savings plan.
void manageUnallocated(double freeMoney, Category cats[], int numCats,
                       Account investments[], int numInv,
                       Account savings[], int numSav, Date today)
{
    int where = 4, item;
    double amount;
    freeMoney = floor(freeMoney * 100 + 0.5) / 100;   // whole cents
    cout << "Unallocated money: $" << freeMoney << endl;
    if (freeMoney <= EPSILON)
    {
        cout << "There is no unallocated money to move.\n";
    }
    else
    {
        cout << "Move it to: 1. A category  2. An investment plan  "
             << "3. A savings plan  4. Cancel\n";
        where = getValidInt("Choose 1-4: ", 1, 4);
    }
    if ((where == 1 && numCats == 0) || (where == 2 && numInv == 0) ||
        (where == 3 && numSav == 0))
    {
        cout << "That list is empty. Add one first.\n";
    }
    else if (where != 4)
    {
        if (where == 1)
        {
            listCategoryNames(cats, numCats);
            item = getValidInt("Category number: ", 1, numCats) - 1;
        }
        else if (where == 2)
        {
            showAccounts(investments, numInv, today);
            item = getValidInt("Plan number: ", 1, numInv) - 1;
        }
        else
        {
            showAccounts(savings, numSav, today);
            item = getValidInt("Plan number: ", 1, numSav) - 1;
        }

        amount = getValidDouble("Amount to move: $", 0.0, freeMoney);
        if (where == 1)
            cats[item].budget += amount;
        else if (where == 2)
            investments[item].monthly += amount;
        else
            savings[item].monthly += amount;
        cout << "Moved $" << amount << ". Unallocated now: $"
             << freeMoney - amount << endl;
    }
}
