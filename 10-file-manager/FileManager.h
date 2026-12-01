// File:    FileManager.h
// Project: cisp-finance-repo (CISP Personal Finance App)
// Purpose: Prototypes for saving, loading, and the report file.
// Book:    Gaddis C++ 8e Ch. 6 (prototypes), Sec. 13.5 (#ifndef guard).

#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <fstream>
#include "FinanceTypes.h"

bool loadData(Date &start, Income incomes[], int &numIncomes,
              Account investments[], int &numInv, Account savings[], int &numSav,
              Category cats[], int &numCats, Transaction trans[], int &numTrans);
void saveData(Date start, const Income incomes[], int numIncomes,
              const Account investments[], int numInv,
              const Account savings[], int numSav,
              const Category cats[], int numCats,
              const Transaction trans[], int numTrans);
bool readAccounts(ifstream &inFile, Account list[], int &count);
void writeAccounts(ofstream &outFile, const Account list[], int count);
void writeProjection(ofstream &outFile, const Account list[], int count,
                     int monthsElapsed, int years, double &grandTotal);
void saveReport(Date today, int monthsElapsed,
                const Income incomes[], int numIncomes,
                const Account investments[], int numInv,
                const Account savings[], int numSav,
                const Category cats[], int numCats,
                const Transaction trans[], int numTrans, int years);

#endif
