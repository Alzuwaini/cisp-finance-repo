// File:    FileManager.cpp
// Project: cisp-finance-repo (CISP Personal Finance App)
// Purpose: Saves and loads all data, and writes the report and CSV files.
// Book:    Gaddis C++ 8e Sec. 5.11 (files, testing the open), Ch. 12
//          (file streams as parameters, getline from a file, fail()).
// Format:  each list is its count, then one field per line.

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include "FileManager.h"
#include "BudgetManager.h"
#include "InvestmentSim.h"
using namespace std;

// Reads one list of plans. Returns false if the file is bad.
bool readAccounts(ifstream &inFile, Account list[], int &count)
{
    bool ok;
    inFile >> count;
    inFile.ignore(1000, '\n');
    ok = !inFile.fail() && count >= 0 && count <= MAX_ACCOUNTS;
    for (int i = 0; ok && i < count; i++)
    {
        getline(inFile, list[i].name);
        inFile >> list[i].balance >> list[i].monthly >> list[i].type
               >> list[i].start.month >> list[i].start.day
               >> list[i].start.year;
        inFile.ignore(1000, '\n');
        ok = !inFile.fail() && list[i].type >= 0 && list[i].type < NUM_TYPES;
    }
    return ok;
}

// Loads everything from DATA_FILE. Returns false if there is no good file.
bool loadData(Date &start, Income incomes[], int &numIncomes,
              Account investments[], int &numInv, Account savings[], int &numSav,
              Category cats[], int &numCats, Transaction trans[], int &numTrans)
{
    ifstream inFile;
    bool ok;
    inFile.open(DATA_FILE);
    ok = !inFile.fail();                       // no file yet: first run

    if (ok)
    {
        inFile >> start.month >> start.day >> start.year >> numIncomes;
        inFile.ignore(1000, '\n');
        ok = !inFile.fail() && numIncomes >= 0 && numIncomes <= MAX_INCOMES;
    }
    for (int i = 0; ok && i < numIncomes; i++)
    {
        getline(inFile, incomes[i].name);
        inFile >> incomes[i].monthly;
        inFile.ignore(1000, '\n');
    }

    ok = ok && readAccounts(inFile, investments, numInv) &&
         readAccounts(inFile, savings, numSav);

    if (ok)
    {
        inFile >> numCats;
        inFile.ignore(1000, '\n');
        ok = !inFile.fail() && numCats >= 0 && numCats <= MAX_CATEGORIES;
    }
    for (int i = 0; ok && i < numCats; i++)
    {
        getline(inFile, cats[i].name);
        inFile >> cats[i].budget;
        inFile.ignore(1000, '\n');
    }

    if (ok)
    {
        inFile >> numTrans;
        inFile.ignore(1000, '\n');
        ok = !inFile.fail() && numTrans >= 0 && numTrans <= MAX_TRANS;
    }
    for (int i = 0; ok && i < numTrans; i++)
    {
        inFile >> trans[i].date.month >> trans[i].date.day >> trans[i].date.year
               >> trans[i].category >> trans[i].amount;
        inFile.ignore(1000, '\n');
        getline(inFile, trans[i].name);
        ok = !inFile.fail() && trans[i].category >= -1 &&
             trans[i].category < numCats;
    }

    inFile.close();
    return ok;
}

// Writes one list of plans.
void writeAccounts(ofstream &outFile, const Account list[], int count)
{
    outFile << count << endl;
    for (int i = 0; i < count; i++)
        outFile << list[i].name << endl << list[i].balance << " "
                << list[i].monthly << " " << list[i].type << " "
                << list[i].start.month << " " << list[i].start.day << " "
                << list[i].start.year << endl;
}

// Saves everything to DATA_FILE.
void saveData(Date start, const Income incomes[], int numIncomes,
              const Account investments[], int numInv,
              const Account savings[], int numSav,
              const Category cats[], int numCats,
              const Transaction trans[], int numTrans)
{
    ofstream outFile;
    outFile.open(DATA_FILE);
    if (!outFile)
    {
        cout << "Error: could not save to " << DATA_FILE << endl;
    }
    else
    {
        outFile << fixed << setprecision(2);
        outFile << start.month << " " << start.day << " " << start.year << endl;

        outFile << numIncomes << endl;
        for (int i = 0; i < numIncomes; i++)
            outFile << incomes[i].name << endl << incomes[i].monthly << endl;

        writeAccounts(outFile, investments, numInv);
        writeAccounts(outFile, savings, numSav);

        outFile << numCats << endl;
        for (int i = 0; i < numCats; i++)
            outFile << cats[i].name << endl << cats[i].budget << endl;

        outFile << numTrans << endl;
        for (int i = 0; i < numTrans; i++)
            outFile << trans[i].date.month << " " << trans[i].date.day << " "
                    << trans[i].date.year << " " << trans[i].category << " "
                    << trans[i].amount << endl << trans[i].name << endl;

        if (outFile.fail())
            cout << "Error: the save did not finish.\n";
        outFile.close();
    }
}

// Year-by-year table for each plan, starting from today's estimated value.
void writeProjection(ofstream &outFile, const Account list[], int count,
                     Date today, int years, double &grandTotal)
{
    double startValue, value;
    for (int i = 0; i < count; i++)
    {
        startValue = estimateValue(list[i], today);
        value = startValue;
        outFile << "\n" << list[i].name << " - " << TYPE_NAMES[list[i].type]
                << " at " << TYPE_RATES[list[i].type] * 100 << "% a year ("
                << TYPE_RISK[list[i].type] << " risk)\n";
        outFile << "Year        Put in         Value\n";
        for (int y = 1; y <= years; y++)
        {
            value = growOneYear(value, list[i].monthly, TYPE_RATES[list[i].type]);
            outFile << setw(4) << y << setw(14) << startValue + list[i].monthly * 12 * y
                    << setw(14) << value << endl;
        }
        grandTotal += value;
    }
}

// Writes finance_report.txt and expenses.csv, then shows the report.
void saveReport(Date today,
                const Income incomes[], int numIncomes,
                const Account investments[], int numInv,
                const Account savings[], int numSav,
                const Category cats[], int numCats,
                const Transaction trans[], int numTrans, int years)
{
    ofstream outFile, csvFile;
    ifstream inFile;
    string line, catName;
    double income = totalIncome(incomes, numIncomes);
    double spent = spentInMonth(trans, numTrans, -1, today);
    double catSpent, grandTotal = 0.0;

    outFile.open(REPORT_FILE);
    if (!outFile)
    {
        cout << "Error: cannot open " << REPORT_FILE << endl;
    }
    else
    {
        outFile << fixed << showpoint << setprecision(2);
        outFile << "PERSONAL FINANCE REPORT - " << MONTH_NAMES[today.month - 1]
                << " " << today.year << "\n\n";

        outFile << "INCOME VS SPENDING\n";
        outFile << "Monthly income:    $" << income << endl;
        outFile << "Spent this month:  $" << spent << endl;
        outFile << "Left over:         $" << income - spent << "  "
                << cashStatus(income - spent) << endl;
        outFile << "Planned: categories $" << totalBudgets(cats, numCats)
                << ", investing $" << totalMonthly(investments, numInv)
                << ", savings $" << totalMonthly(savings, numSav) << endl;

        outFile << "\nSPENDING BY CATEGORY (this month)\n";
        for (int c = 0; c < numCats; c++)
        {
            catSpent = spentInMonth(trans, numTrans, c, today);
            outFile << left << setw(22) << cats[c].name << right << " $" << setw(9)
                    << catSpent << " of $" << setw(9) << cats[c].budget << "  "
                    << makeBar(catSpent, cats[c].budget) << endl;
        }

        outFile << "\nINVESTING AND SAVINGS: " << years << "-YEAR PROJECTION\n";
        outFile << "Rates are guesses, not promises. Stocks and Bitcoin can lose money.\n";
        writeProjection(outFile, investments, numInv, today, years, grandTotal);
        writeProjection(outFile, savings, numSav, today, years, grandTotal);
        outFile << "\nAll plans after " << years << " year(s): $" << grandTotal << endl;
        outFile.close();

        csvFile.open(CSV_FILE);
        if (csvFile)
        {
            csvFile << fixed << setprecision(2) << "Date,Category,Name,Amount\n";
            for (int i = 0; i < numTrans; i++)
            {
                catName = "(deleted)";
                if (trans[i].category >= 0)
                    catName = cats[trans[i].category].name;
                csvFile << trans[i].date.month << "/" << trans[i].date.day << "/"
                        << trans[i].date.year << ",\"" << catName << "\",\""
                        << trans[i].name << "\"," << trans[i].amount << endl;
            }
            csvFile.close();
        }

        inFile.open(REPORT_FILE);
        while (getline(inFile, line))
            cout << line << endl;
        inFile.close();
        cout << "\nSaved to " << REPORT_FILE << " and " << CSV_FILE << ".\n";
    }
}
