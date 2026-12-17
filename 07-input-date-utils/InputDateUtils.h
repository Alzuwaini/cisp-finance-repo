// File:    InputDateUtils.h
// Project: cisp-finance-repo (CISP Personal Finance App)
// Purpose: Prototypes for input checks and date math.
// Book:    Gaddis C++ 8e Ch. 6 (prototypes), Sec. 13.5 (#ifndef guard).

#ifndef INPUT_DATE_UTILS_H
#define INPUT_DATE_UTILS_H

#include "FinanceTypes.h"

// Input checks
bool finishNumber();
double getValidDouble(string prompt, double minVal, double maxVal);
int getValidInt(string prompt, int minVal, int maxVal);
bool getYesNo(string prompt);
string getValidLine(string prompt);
string toUpperString(string text);
bool findStr(string text, string target);

// Dates
bool isLeapYear(int year);
int getDaysInMonth(int month, int year);
Date getValidDate(string title);
int dateToSerialDays(Date d);
void getElapsed(Date start, Date end, int &years, int &months, int &days);
void displayDate(Date d);
void displayElapsedTime(Date start, Date end);

#endif
