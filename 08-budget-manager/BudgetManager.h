// File:    BudgetManager.h
// Project: cisp-finance-repo (CISP Personal Finance App)
// Purpose: Prototypes for income, categories, and transactions.
// Book:    Gaddis C++ 8e Ch. 6 (prototypes), Sec. 13.5 (#ifndef guard).

#ifndef BUDGET_MANAGER_H
#define BUDGET_MANAGER_H

#include "FinanceTypes.h"

// Totals and bars
double totalIncome(const Income list[], int count);
double totalBudgets(const Category list[], int count);
double spentInMonth(const Transaction list[], int count, int category, Date when);
string cashStatus(double net);
string makeBar(double part, double whole);
void showIncomeBar(double income, double planned);
double getPlannedAmount(string prompt, double freeMoney);

// Income
double getMonthlyPay();
void addIncome(Income list[], int &count);
void showIncomes(const Income list[], int count);
void editIncomes(Income list[], int &count);

// Categories
void listCategoryNames(const Category list[], int count);
void addCategory(Category list[], int &count, double freeMoney);
void showCategories(const Category list[], int count,
                    const Transaction trans[], int numTrans, Date today);
void editCategories(Category list[], int &count, Transaction trans[],
                    int numTrans, Date today, double income,
                    double accountsMonthly);

// Transactions
void addTransaction(Transaction list[], int &count, const Category cats[],
                    int numCats, Date today);
void insertByDate(Transaction list[], int &count, Transaction t);
void removeTransaction(Transaction list[], int &count, int index);
void showTransaction(Transaction t, const Category cats[]);
void editTransaction(Transaction list[], int &count, const Category cats[],
                     int numCats, Date today);
Date getPastDate(string title, Date today);
void showRecent(const Transaction list[], int count, const Category cats[]);
void showMonthHistory(const Transaction list[], int count,
                      const Category cats[], int numCats, double income);
void searchTransactions(const Transaction list[], int count,
                        const Category cats[]);

#endif
