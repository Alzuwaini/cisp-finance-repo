// File:    InvestmentSim.cpp
// Project: cisp-finance-repo (CISP Personal Finance App)
// Purpose: Investment and savings plans (one set of functions for both),
//          risk warning (from folder 03), and yearly growth (folders 03, 04).
// Book:    Gaddis C++ 8e Ch. 5 (for loops instead of pow()), Ch. 7 (arrays),
//          Sec. 4.13 (conditional operator), Ch. 11 (structs).

#include <iostream>
#include <iomanip>
#include <string>
#include "InvestmentSim.h"
#include "BudgetManager.h"
#include "InputDateUtils.h"
using namespace std;

// Adds up what every plan puts in each month.
double totalMonthly(const Account list[], int count)
{
    double total = 0.0;
    for (int i = 0; i < count; i++)
        total += list[i].monthly;
    return total;
}

// One year of growth: a(n) = (a(n-1) + 12 deposits) x (1 + rate).
double growOneYear(double value, double monthly, double rate)
{
    return (value + monthly * 12) * (1 + rate);
}

// Value today, counted from the day the plan was added: full years grow,
// leftover months only add deposits.
double estimateValue(Account a, Date today)
{
    int years = 0, months = 0, days = 0;
    double value = a.balance;
    if (dateToSerialDays(today) > dateToSerialDays(a.start))
        getElapsed(a.start, today, years, months, days);
    for (int y = 0; y < years; y++)
        value = growOneYear(value, a.monthly, TYPE_RATES[a.type]);
    return value + a.monthly * months;
}

// Warning box shown before a risky type is chosen.
void showRiskWarning(int type)
{
    cout << "\n**************************************************\n";
    cout << "  WARNING: " << TYPE_NAMES[type] << " is a RISKY investment.\n";
    cout << "  - Its value goes UP and DOWN every year.\n";
    cout << "  - You CAN lose money, even a large amount.\n";
    cout << "  - " << TYPE_RATES[type] * 100 << "% a year is a guess, NOT a promise.\n";
    cout << "  This program is a class project, not advice.\n";
    cout << "**************************************************\n";
}

// Menu of investment types 1-4. Risky types must be confirmed.
int chooseType()
{
    int type;
    bool ok = false;
    while (!ok)
    {
        cout << "Investment types (yearly rate is a guess):\n";
        for (int t = 1; t < NUM_TYPES; t++)
            cout << t << ". " << left << setw(18) << TYPE_NAMES[t] << right
                 << setw(6) << TYPE_RATES[t] * 100 << "%   " << TYPE_RISK[t]
                 << " risk\n";
        type = getValidInt("Choose 1-4: ", 1, NUM_TYPES - 1);
        ok = true;
        if (TYPE_RISK[type] != "Low")
        {
            showRiskWarning(type);
            ok = getYesNo("Do you understand the risk and want this type? (Y/N): ");
        }
    }
    return type;
}

// Adds one plan. Savings plans are always the bank type.
void addAccount(Account list[], int &count, bool isSavings, double freeMoney,
                Date today)
{
    if (count == MAX_ACCOUNTS)
    {
        cout << "This list is full.\n";
    }
    else
    {
        list[count].name = getValidLine("Name for this plan: ");
        list[count].balance = getValidDouble("Starting balance: $", 0.0,
                                             MAX_AMOUNT);
        cout << "Unallocated money: $" << freeMoney << endl;
        list[count].monthly = getPlannedAmount("Amount to add each month: $",
                                               freeMoney);
        if (isSavings)
            list[count].type = BANK;
        else
            list[count].type = chooseType();
        list[count].start = today;
        count++;
    }
}

// Each plan with its type, rate, risk, and estimated value.
void showAccounts(const Account list[], int count, Date today)
{
    double value, total = 0.0;
    if (count == 0)
    {
        cout << "None set up.\n";
    }
    for (int i = 0; i < count; i++)
    {
        value = estimateValue(list[i], today);
        total += value;
        cout << setw(2) << (i + 1) << ". " << list[i].name << " ("
             << TYPE_NAMES[list[i].type] << ", " << TYPE_RATES[list[i].type] * 100
             << "%/yr, " << TYPE_RISK[list[i].type] << " risk)\n";
        cout << "    Start $" << list[i].balance << ", +$" << list[i].monthly
             << " a month, est. value $" << value << endl;
    }
    if (count > 0)
        cout << "Total evaluation: $" << total << endl;
}

// Menu to add, change, or delete plans. Used for investing and savings.
void editAccounts(Account list[], int &count, bool isSavings, double income,
                  double otherPlanned, Date today)
{
    int choice, item, field;
    double freeMoney;
    do
    {
        cout << "\n--- " << (isSavings ? "Savings" : "Investment") << " plans ---\n";
        showAccounts(list, count, today);
        showIncomeBar(income, otherPlanned + totalMonthly(list, count));
        cout << "1. Add  2. Change  3. Delete  4. Done\n";
        choice = getValidInt("Choose 1-4: ", 1, 4);
        freeMoney = income - otherPlanned - totalMonthly(list, count);
        if (choice == 1)
        {
            addAccount(list, count, isSavings, freeMoney, today);
        }
        else if (choice != 4 && count == 0)
        {
            cout << "There is nothing to change yet.\n";
        }
        else if (choice == 2)
        {
            item = getValidInt("Plan number: ", 1, count) - 1;
            cout << "1. Name  2. Starting balance  3. Monthly amount";
            if (!isSavings)
                cout << "  4. Type";
            cout << endl;
            field = getValidInt("Choose: ", 1, isSavings ? 3 : 4);
            if (field == 1)
                list[item].name = getValidLine("New name: ");
            else if (field == 2)
                list[item].balance = getValidDouble("New starting balance: $",
                                                    0.0, MAX_AMOUNT);
            else if (field == 3)
                list[item].monthly = getPlannedAmount("New monthly amount: $",
                                                      freeMoney + list[item].monthly);
            else
                list[item].type = chooseType();
        }
        else if (choice == 3)
        {
            item = getValidInt("Plan number: ", 1, count) - 1;
            for (int i = item; i < count - 1; i++)
                list[i] = list[i + 1];         // shift left
            count--;
        }
    } while (choice != 4);
}
