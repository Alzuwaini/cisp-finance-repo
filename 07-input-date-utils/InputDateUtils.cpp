// File:    InputDateUtils.cpp
// Project: cisp-finance-repo (CISP Personal Finance App)
// Purpose: Input checks used by every menu, and date math (from folder 02).
// Book:    Gaddis C++ 8e Sec. 5.3 (validation loop), p. 123 (cin.ignore),
//          Sec. 10.2 (toupper), Sec. 12.4 (fail, clear, eof),
//          No date library.

#include <iostream>
#include <string>
#include <cctype>
#include "InputDateUtils.h"
using namespace std;

// Reads the rest of the line. True if the number was good and nothing
// but spaces came after it, so "2,000" and "12abc" are rejected.
bool finishNumber()
{
    bool good = !cin.fail();
    string rest;
    if (!cin.eof())
    {
        cin.clear();                 // reset after letters
        getline(cin, rest);
        for (int i = 0; i < static_cast<int>(rest.length()); i++)
        {
            if (rest[i] != ' ' && rest[i] != '\t' && rest[i] != '\r')
                good = false;
        }
    }
    return good;
}

// Reads a number from minVal to maxVal. Gives minVal if input has ended.
double getValidDouble(string prompt, double minVal, double maxVal)
{
    double value = 0.0;
    bool good = false;
    cout << prompt;
    while (!good && !cin.eof())
    {
        cin >> value;
        good = finishNumber() && value >= minVal && value <= maxVal;
        if (!good && !cin.eof())
            cout << "Error: enter a number from " << minVal << " to "
                 << maxVal << " (no commas): ";
    }
    if (!good)
        value = minVal;
    return value;
}

// Reads a whole number from minVal to maxVal. Gives maxVal (the Done or
// Exit choice on menus) if input has ended.
int getValidInt(string prompt, int minVal, int maxVal)
{
    int value = 0;
    bool good = false;
    cout << prompt;
    while (!good && !cin.eof())
    {
        cin >> value;
        good = finishNumber() && value >= minVal && value <= maxVal;
        if (!good && !cin.eof())
            cout << "Error: enter a whole number from " << minVal << " to "
                 << maxVal << ": ";
    }
    if (!good)
        value = maxVal;
    return value;
}

// Reads Y or N. Returns true for Y.
bool getYesNo(string prompt)
{
    char answer = 'N';
    cout << prompt;
    cin >> answer;
    answer = toupper(answer);
    while (answer != 'Y' && answer != 'N' && !cin.eof())
    {
        cin.ignore(1000, '\n');
        cout << "Error: enter Y or N: ";
        cin >> answer;
        answer = toupper(answer);
    }
    cin.ignore(1000, '\n');
    return answer == 'Y' && !cin.eof();
}

// Reads a whole line of text that is not blank.
string getValidLine(string prompt)
{
    string text;
    cout << prompt;
    getline(cin, text);
    while (text.length() == 0 && !cin.eof())
    {
        cout << "Error: this cannot be blank. " << prompt;
        getline(cin, text);
    }
    if (text.length() == 0)
        text = "Unnamed";
    return text;
}

// Returns a copy of text in capital letters.
string toUpperString(string text)
{
    for (int i = 0; i < static_cast<int>(text.length()); i++)
        text[i] = toupper(text[i]);
    return text;
}

// True if target appears anywhere inside text.
bool findStr(string text, string target)
{
    bool found = false;
    int textLen = static_cast<int>(text.length());
    int targetLen = static_cast<int>(target.length());
    for (int i = 0; i + targetLen <= textLen; i++)
    {
        if (text.substr(i, targetLen) == target)
            found = true;
    }
    return found;
}

// Leap year: divisible by 4, except century years not divisible by 400.
bool isLeapYear(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// Days in a month; February depends on the leap year.
int getDaysInMonth(int month, int year)
{
    int days = 31;
    if (month == 2)
        days = isLeapYear(year) ? 29 : 28;
    else if (month == 4 || month == 6 || month == 9 || month == 11)
        days = 30;
    return days;
}

// Asks for month, then year, then day, so the day limit is always right.
Date getValidDate(string title)
{
    Date d;
    cout << title << endl;
    d.month = getValidInt("  Month (1-12): ", 1, 12);
    d.year = getValidInt("  Year (1900-2100): ", MIN_YEAR, MAX_YEAR);
    d.day = getValidInt("  Day: ", 1, getDaysInMonth(d.month, d.year));
    return d;
}

// Counts days from Jan 1, 1900 so two dates can be compared or subtracted.
int dateToSerialDays(Date d)
{
    int total = 0;
    for (int y = MIN_YEAR; y < d.year; y++)
    {
        if (isLeapYear(y))
            total += 366;
        else
            total += 365;
    }
    for (int m = 1; m < d.month; m++)
        total += getDaysInMonth(m, d.year);
    return total + d.day;
}

// Years, months, and days from start to end (end must not be earlier).
void getElapsed(Date start, Date end, int &years, int &months, int &days)
{
    years = end.year - start.year;
    months = end.month - start.month;
    days = end.day - start.day;
    if (days < 0)                    // borrow one month of days
    {
        days += getDaysInMonth(start.month, start.year);
        months--;
    }
    if (months < 0)                  // borrow 12 months from a year
    {
        months += 12;
        years--;
    }
}

// Shows a date as MM/DD/YYYY.
void displayDate(Date d)
{
    if (d.month < 10)
        cout << '0';
    cout << d.month << '/';
    if (d.day < 10)
        cout << '0';
    cout << d.day << '/' << d.year;
}

// Shows the time between two dates, plus total days.
void displayElapsedTime(Date start, Date end)
{
    int years, months, days;
    getElapsed(start, end, years, months, days);
    cout << years << " year(s), " << months << " month(s), " << days
         << " day(s) (" << dateToSerialDays(end) - dateToSerialDays(start)
         << " days)";
}
