// File:    InvestmentSim.h
// Project: cisp-finance-repo (CISP Personal Finance App)
// Purpose: Prototypes for investment and savings plans and their growth.
// Book:    Gaddis C++ 8e Ch. 6 (prototypes), Sec. 13.5 (#ifndef guard).

#ifndef INVESTMENT_SIM_H
#define INVESTMENT_SIM_H

#include "FinanceTypes.h"

double totalMonthly(const Account list[], int count);
double growOneYear(double value, double monthly, double rate);
double estimateValue(Account a, Date today);
void showRiskWarning(int type);
int chooseType();
void addAccount(Account list[], int &count, bool isSavings, double freeMoney,
                Date today);
void showAccounts(const Account list[], int count, Date today);
void editAccounts(Account list[], int &count, bool isSavings, double income,
                  double otherPlanned, Date today);

#endif
