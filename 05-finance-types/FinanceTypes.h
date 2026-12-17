// File:    FinanceTypes.h
// Project: cisp-finance-repo (CISP Personal Finance App)
// Purpose: Named constants and structs shared by every file.
// Book:    Gaddis C++ 8e Ch. 2 (constants), Ch. 7 (arrays), Ch. 11 (structs),
//          Sec. 13.5 (#ifndef guard).

#ifndef FINANCE_TYPES_H
#define FINANCE_TYPES_H

#include <string>
using namespace std;

// Array sizes (Ch. 7)
const int MAX_INCOMES = 10;       // income sources
const int MAX_ACCOUNTS = 10;      // investment or savings plans
const int MAX_CATEGORIES = 25;    // budget categories
const int MAX_TRANS = 500;        // transactions
const int MAX_YEARS = 50;         // longest projection
const int RECENT_COUNT = 10;      // size of the recent list

// Limits
const double MAX_AMOUNT = 10000000.0;  // blocks unrealistic numbers
const double EPSILON = 0.005;          // half a cent, for comparing doubles
const int BAR_WIDTH = 20;              // characters in a progress bar
const int MIN_YEAR = 1900;
const int MAX_YEAR = 2100;

// Account types: 0 is savings, 1-4 are investments
const int NUM_TYPES = 5;
const int BANK = 0;
const string TYPE_NAMES[NUM_TYPES] =
    { "Bank savings", "S&P 500 index", "NASDAQ-100 ETF",
      "10-year Treasury", "Bitcoin ETF" };
const double TYPE_RATES[NUM_TYPES] =          // yearly guesses, not promises
    { 0.005, 0.07, 0.09, 0.05, 0.15 };
const string TYPE_RISK[NUM_TYPES] =
    { "Low", "High", "High", "Low", "Very high" };

// Common category names for quick add (from the prototype)
const int NUM_QUICK = 19;
const string QUICK_NAMES[NUM_QUICK] =
    { "Rent", "Utilities", "Internet", "Cell phone", "Groceries",
      "Eating out", "Transportation", "Gas & fuel", "Car insurance",
      "Health insurance", "Medical & dental", "Debt payments",
      "Savings & investments", "Subscriptions", "Entertainment",
      "Personal care", "Clothing", "Gifts & donations", "Miscellaneous" };

const string MONTH_NAMES[12] =
    { "January", "February", "March", "April", "May", "June", "July",
      "August", "September", "October", "November", "December" };

// File names
const string DATA_FILE = "budget_data.txt";      // saved data
const string REPORT_FILE = "finance_report.txt"; // report
const string CSV_FILE = "expenses.csv";          // transactions for a spreadsheet

// Structures (Ch. 11)
struct Date
{
    int month;
    int day;
    int year;
};

struct Income
{
    string name;
    double monthly;      // monthly estimate
};

struct Account
{
    string name;
    double balance;      // starting balance
    double monthly;      // added each month
    int type;            // subscript into TYPE_NAMES
    Date start;          // day the plan was added
};

struct Category
{
    string name;
    double budget;       // planned per month
};

struct Transaction
{
    Date date;
    int category;        // subscript into categories, -1 if deleted
    string name;         // what was bought
    double amount;
};

#endif
