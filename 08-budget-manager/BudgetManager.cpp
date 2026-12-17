// File:    BudgetManager.cpp
// Project: cisp-finance-repo (CISP Personal Finance App)
// Purpose: Income sources, budget categories, and transactions.
// Book:    Gaddis C++ 8e Ch. 5 (loops, running totals), Ch. 7 (arrays),
//          Sec. 8.1 (linear search), Ch. 11 (structs);
//          PLD 5e Sec. 9.3 (Insertion Sort).

#include <iostream>
#include <iomanip>
#include <string>
#include "BudgetManager.h"
#include "InputDateUtils.h"
using namespace std;

// Adds up every monthly income.
double totalIncome(const Income list[], int count)
{
    double total = 0.0;
    for (int i = 0; i < count; i++)
        total += list[i].monthly;          // running total
    return total;
}

// Adds up every category budget.
double totalBudgets(const Category list[], int count)
{
    double total = 0.0;
    for (int i = 0; i < count; i++)
        total += list[i].budget;
    return total;
}

// Money spent in the month of "when". category -1 means all categories.
double spentInMonth(const Transaction list[], int count, int category, Date when)
{
    double total = 0.0;
    for (int i = 0; i < count; i++)
    {
        if (list[i].date.month == when.month && list[i].date.year == when.year &&
            (category == -1 || list[i].category == category))
            total += list[i].amount;
    }
    return total;
}

// Income minus spending, compared without == on doubles (pp. 159-160).
string cashStatus(double net)
{
    string status = "SURPLUS";
    if (net < -EPSILON)
        status = "DEFICIT";
    else if (net <= EPSILON)
        status = "BREAK-EVEN";
    return status;
}

// Builds a bar like [#####---------------] for part out of whole.
string makeBar(double part, double whole)
{
    int filled = 0;
    string bar = "[";
    if (whole > EPSILON)
        filled = static_cast<int>(part / whole * BAR_WIDTH + 0.5);
    if (filled > BAR_WIDTH)
        filled = BAR_WIDTH;
    if (filled < 0)
        filled = 0;
    for (int i = 0; i < BAR_WIDTH; i++)
    {
        if (i < filled)
            bar += '#';
        else
            bar += '-';
    }
    return bar + "]";
}

// Shows how much of the income is already planned.
void showIncomeBar(double income, double planned)
{
    cout << "Income planned:    " << makeBar(planned, income);
    if (income > EPSILON)
        cout << " " << static_cast<int>(planned / income * 100 + 0.5) << "%";
    cout << " ($" << planned << " of $" << income << ")\n";
}

// Reads a planned amount. Warns if it goes over the unallocated money.
double getPlannedAmount(string prompt, double freeMoney)
{
    double amount;
    bool done = false;
    while (!done)
    {
        amount = getValidDouble(prompt, 0.0, MAX_AMOUNT);
        if (amount > freeMoney + EPSILON)
        {
            cout << "Warning: this goes over your income by $"
                 << amount - freeMoney << ".\n";
            done = getYesNo("Use this amount anyway? (Y/N): ");
        }
        else
        {
            done = true;
        }
    }
    return amount;
}

// Turns one paycheck into a monthly estimate.
double getMonthlyPay()
{
    int freq;
    double pay;
    cout << "Pay frequency: 1. Weekly  2. Twice a month  3. Monthly\n";
    freq = getValidInt("Choose 1-3: ", 1, 3);
    pay = getValidDouble("Paycheck amount: $", 0.0, MAX_AMOUNT);
    if (freq == 1)
        pay = pay * 52 / 12;               // 52 checks a year
    else if (freq == 2)
        pay = pay * 24 / 12;               // 24 checks a year
    return pay;
}

// Adds one income source to the end of the list.
void addIncome(Income list[], int &count)
{
    if (count == MAX_INCOMES)
    {
        cout << "The income list is full.\n";
    }
    else
    {
        list[count].name = getValidLine("Name of income source: ");
        list[count].monthly = getMonthlyPay();
        cout << "Monthly estimate: $" << list[count].monthly << endl;
        count++;
    }
}

// Lists every income source and the total.
void showIncomes(const Income list[], int count)
{
    if (count == 0)
        cout << "No income sources yet.\n";
    for (int i = 0; i < count; i++)
        cout << setw(2) << (i + 1) << ". " << left << setw(24) << list[i].name
             << right << " $" << setw(10) << list[i].monthly << " a month\n";
    cout << "Total monthly income: $" << totalIncome(list, count) << endl;
}

// Menu to add, rename, change, or delete income sources.
void editIncomes(Income list[], int &count)
{
    int choice, item;
    do
    {
        cout << "\n--- Income sources ---\n";
        showIncomes(list, count);
        cout << "1. Add  2. Rename  3. Change amount  4. Delete  5. Done\n";
        choice = getValidInt("Choose 1-5: ", 1, 5);
        if (choice == 1)
        {
            addIncome(list, count);
        }
        else if (choice != 5 && count == 0)
        {
            cout << "There is nothing to change yet.\n";
        }
        else if (choice != 5)
        {
            item = getValidInt("Item number: ", 1, count) - 1;
            if (choice == 2)
                list[item].name = getValidLine("New name: ");
            else if (choice == 3)
                list[item].monthly = getMonthlyPay();
            else
            {
                for (int i = item; i < count - 1; i++)
                    list[i] = list[i + 1];     // shift left
                count--;
            }
        }
    } while (choice != 5);
}

// Numbered list of category names.
void listCategoryNames(const Category list[], int count)
{
    for (int i = 0; i < count; i++)
        cout << setw(2) << (i + 1) << ". " << list[i].name << endl;
}

// Adds a category from the common list or with a typed name.
void addCategory(Category list[], int &count, double freeMoney)
{
    int pick;
    if (count == MAX_CATEGORIES)
    {
        cout << "The category list is full.\n";
    }
    else
    {
        for (int i = 0; i < NUM_QUICK; i++)
        {
            cout << setw(2) << (i + 1) << ". " << left << setw(22)
                 << QUICK_NAMES[i] << right;
            if ((i + 1) % 3 == 0 || i == NUM_QUICK - 1)
                cout << endl;
        }
        pick = getValidInt("Pick 1-19, or 0 to type your own name: ", 0,
                           NUM_QUICK);
        if (pick == 0)
            list[count].name = getValidLine("Category name: ");
        else
            list[count].name = QUICK_NAMES[pick - 1];

        cout << "Unallocated money: $" << freeMoney << endl;
        list[count].budget = getPlannedAmount("Monthly budget for "
                             + list[count].name + ": $", freeMoney);
        count++;
    }
}

// Each category with spent / budget for this month and a progress bar.
void showCategories(const Category list[], int count,
                    const Transaction trans[], int numTrans, Date today)
{
    double spent;
    if (count == 0)
        cout << "No categories yet.\n";
    for (int i = 0; i < count; i++)
    {
        spent = spentInMonth(trans, numTrans, i, today);
        cout << setw(2) << (i + 1) << ". " << list[i].name << " - $" << spent
             << " / $" << list[i].budget;
        if (spent > list[i].budget + EPSILON)
            cout << " (OVER by $" << spent - list[i].budget << ")\n";
        else
            cout << " ($" << list[i].budget - spent << " left)\n";
        cout << "    " << makeBar(spent, list[i].budget) << endl;
    }
}

// Menu to add, change, rename, or delete categories.
void editCategories(Category list[], int &count, Transaction trans[],
                    int numTrans, Date today, double income,
                    double accountsMonthly)
{
    int choice, item;
    double freeMoney;
    do
    {
        cout << "\n--- Categories ---\n";
        showCategories(list, count, trans, numTrans, today);
        showIncomeBar(income, accountsMonthly + totalBudgets(list, count));
        cout << "1. Add  2. Change budget  3. Rename  4. Delete  5. Done\n";
        choice = getValidInt("Choose 1-5: ", 1, 5);
        freeMoney = income - accountsMonthly - totalBudgets(list, count);
        if (choice == 1)
        {
            addCategory(list, count, freeMoney);
        }
        else if (choice != 5 && count == 0)
        {
            cout << "There is nothing to change yet.\n";
        }
        else if (choice != 5)
        {
            item = getValidInt("Category number: ", 1, count) - 1;
            if (choice == 2)
                list[item].budget = getPlannedAmount("New monthly budget: $",
                                                     freeMoney + list[item].budget);
            else if (choice == 3)
                list[item].name = getValidLine("New name: ");
            else
            {
                for (int i = item; i < count - 1; i++)
                    list[i] = list[i + 1];
                count--;
                for (int t = 0; t < numTrans; t++)
                {
                    if (trans[t].category == item)
                        trans[t].category = -1;
                    else if (trans[t].category > item)
                        trans[t].category--;
                }
            }
        }
    } while (choice != 5);
}

// Asks for a date that is not after today.
Date getPastDate(string title, Date today)
{
    Date d = getValidDate(title);
    while (dateToSerialDays(d) > dateToSerialDays(today) && !cin.eof())
    {
        cout << "Error: a purchase cannot be in the future.\n";
        d = getValidDate(title);
    }
    return d;
}

// Asks for category, name, amount, and date, then saves in date order.
void addTransaction(Transaction list[], int &count, const Category cats[],
                    int numCats, Date today)
{
    Transaction t;
    if (numCats == 0)
    {
        cout << "Add a category first (action 7).\n";
    }
    else if (count == MAX_TRANS)
    {
        cout << "The transaction list is full.\n";
    }
    else
    {
        listCategoryNames(cats, numCats);
        t.category = getValidInt("Category number: ", 1, numCats) - 1;
        t.name = getValidLine("What did you buy? ");
        t.amount = getValidDouble("Amount: $", 0.01, MAX_AMOUNT);
        if (getYesNo("Was it today? (Y/N): "))
            t.date = today;
        else
            t.date = getPastDate("Date of purchase:", today);
        insertByDate(list, count, t);
        cout << "Transaction added.\n";
    }
}

// Puts t in the array so the dates stay in order (PLD 9.3 insertion step).
void insertByDate(Transaction list[], int &count, Transaction t)
{
    int pos = count;
    if (count < MAX_TRANS)
    {
        while (pos > 0 && dateToSerialDays(list[pos - 1].date) >
               dateToSerialDays(t.date))
        {
            list[pos] = list[pos - 1];         // move later dates right
            pos--;
        }
        list[pos] = t;
        count++;
    }
}

// Deletes one transaction by shifting the rest left.
void removeTransaction(Transaction list[], int &count, int index)
{
    for (int i = index; i < count - 1; i++)
        list[i] = list[i + 1];
    count--;
}

// One transaction on one line.
void showTransaction(Transaction t, const Category cats[])
{
    string catName = "(deleted)";
    if (t.category >= 0)
        catName = cats[t.category].name;
    displayDate(t.date);
    cout << "  " << left << setw(22) << t.name.substr(0, 21)
         << setw(18) << catName.substr(0, 17) << right
         << " $" << setw(10) << t.amount << endl;
}

// Change or delete any transaction.
void editTransaction(Transaction list[], int &count, const Category cats[],
                     int numCats, Date today)
{
    int item, choice;
    Transaction t;
    if (count == 0)
    {
        cout << "No transactions yet.\n";
    }
    else
    {
        for (int i = 0; i < count; i++)
        {
            cout << setw(3) << (i + 1) << ". ";
            showTransaction(list[i], cats);
        }
        item = getValidInt("Transaction number: ", 1, count) - 1;
        cout << "1. Name  2. Amount  3. Category  4. Date  5. Delete  "
             << "6. Cancel\n";
        choice = getValidInt("Choose 1-6: ", 1, 6);
        if (choice == 1)
            list[item].name = getValidLine("New name: ");
        else if (choice == 2)
            list[item].amount = getValidDouble("New amount: $", 0.01,
                                               MAX_AMOUNT);
        else if (choice == 3 && numCats > 0)
        {
            listCategoryNames(cats, numCats);
            list[item].category = getValidInt("New category: ", 1, numCats) - 1;
        }
        else if (choice == 4)
        {
            t = list[item];
            t.date = getPastDate("New date:", today);
            removeTransaction(list, count, item);
            insertByDate(list, count, t);
        }
        else if (choice == 5)
            removeTransaction(list, count, item);
        if (choice != 6)
            cout << "Done.\n";
    }
}

// The last RECENT_COUNT transactions, newest first.
void showRecent(const Transaction list[], int count, const Category cats[])
{
    int stop = count - RECENT_COUNT;
    if (stop < 0)
        stop = 0;
    if (count == 0)
        cout << "No transactions yet.\n";
    for (int i = count - 1; i >= stop; i--)
        showTransaction(list[i], cats);
}

// One month's spending, highest first, with the top purchase and category.
void showMonthHistory(const Transaction list[], int count,
                      const Category cats[], int numCats, double income)
{
    Transaction monthList[MAX_TRANS];
    double catTotals[MAX_CATEGORIES] = { 0.0 };
    Transaction unsortedValue;
    Date when;
    int n = 0, scan, topCat = -1;
    double total = 0.0;

    when.month = getValidInt("Month (1-12): ", 1, 12);
    when.year = getValidInt("Year: ", MIN_YEAR, MAX_YEAR);
    for (int i = 0; i < count; i++)
    {
        if (list[i].date.month == when.month && list[i].date.year == when.year)
        {
            monthList[n] = list[i];
            n++;
        }
    }
    if (n == 0)
    {
        cout << "No transactions in " << MONTH_NAMES[when.month - 1] << " "
             << when.year << ".\n";
    }
    else
    {
        for (int index = 1; index < n; index++)    // Insertion Sort, high to low
        {
            unsortedValue = monthList[index];
            scan = index;
            while (scan > 0 && monthList[scan - 1].amount < unsortedValue.amount)
            {
                monthList[scan] = monthList[scan - 1];
                scan--;
            }
            monthList[scan] = unsortedValue;
        }

        cout << "\n--- " << MONTH_NAMES[when.month - 1] << " " << when.year
             << " (highest first) ---\n";
        for (int i = 0; i < n; i++)
        {
            showTransaction(monthList[i], cats);
            total += monthList[i].amount;
            if (monthList[i].category >= 0)
                catTotals[monthList[i].category] += monthList[i].amount;
        }
        for (int c = 0; c < numCats; c++)
        {
            if (catTotals[c] > EPSILON && (topCat == -1 || catTotals[c] > catTotals[topCat]))
                topCat = c;
        }

        cout << "Total spent:  $" << total << "  " << makeBar(total, income)
             << " of income\n";
        cout << "Top purchase: " << monthList[0].name << " ($" << monthList[0].amount
             << ")\n";
        if (topCat != -1)
            cout << "Top category: " << cats[topCat].name << " ($" << catTotals[topCat]
                 << ")\n";
    }
}

// Linear search: every transaction whose name matches (any capitals).
void searchTransactions(const Transaction list[], int count,
                        const Category cats[])
{
    string target = toUpperString(getValidLine("Purchase name to search for: "));
    int found = 0;
    double total = 0.0;
    for (int i = 0; i < count; i++)
    {
        if (findStr(toUpperString(list[i].name), target))
        {
            showTransaction(list[i], cats);
            found++;
            total += list[i].amount;
        }
    }
    if (found == 0)
        cout << "No matches.\n";
    else
        cout << found << " match(es), total $" << total << endl;
}
