// File:    InputDateUtils.cpp
// Project: cisp-finance-repo (CISP Personal Finance App)
// Purpose: Input checks used by every menu, and date math (from folder 02).
// Book:    Gaddis C++ 8e Sec. 5.3 (validation loop), p. 123 (cin.ignore),
//          Sec. 10.2 (toupper), Sec. 12.4 (fail, clear, eof),
//          Sec. 6.15 (exit). No date library.

#include <iostream>
#include <string>
#include <cctype>
#include <cstdlib>
#include "InputDateUtils.h"
using namespace std;

// Ends the program if the input has ended (Ctrl+D or Ctrl+Z).
void stopIfInputEnded()
{
    if (cin.eof())                   // no more input can come
    {
        cout << "\nInput ended. Goodbye.\n";
        exit(0);
    }
}

// Reads a number from minVal to maxVal. Letters are rejected.
double getValidDouble(string prompt, double minVal, double maxVal)
{
    double value;
    cout << prompt;
    cin >> value;
    while (cin.fail() || value < minVal || value > maxVal)
    {
        stopIfInputEnded();
        cin.clear();                 // reset after letters
        cin.ignore(1000, '\n');      // throw away the bad line
        cout << "Error: enter a number from " << minVal << " to "
             << maxVal << ": ";
        cin >> value;
    }
    cin.ignore(1000, '\n');          // remove the Enter key
    return value;
}

// Reads a whole number from minVal to maxVal.
int getValidInt(string prompt, int minVal, int maxVal)
{
    int value;
    cout << prompt;
    cin >> value;
    while (cin.fail() || value < minVal || value > maxVal)
    {
        stopIfInputEnded();
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Error: enter a whole number from " << minVal << " to "
             << maxVal << ": ";
        cin >> value;
    }
    cin.ignore(1000, '\n');
    return value;
}

// Reads Y or N. Returns true for Y.
bool getYesNo(string prompt)
{
    char answer;
    cout << prompt;
    cin >> answer;
    answer = toupper(answer);
    while (answer != 'Y' && answer != 'N')
    {
        stopIfInputEnded();
        cin.ignore(1000, '\n');
        cout << "Error: enter Y or N: ";
        cin >> answer;
        answer = toupper(answer);
    }
    cin.ignore(1000, '\n');
    return answer == 'Y';
}

// Reads a whole line of text that is not blank.
string getValidLine(string prompt)
{
    string text;
    cout << prompt;
    getline(cin, text);
    while (text.length() == 0)
    {
        stopIfInputEnded();
        cout << "Error: this cannot be blank. " << prompt;
        getline(cin, text);
    }
    return text;
}

// Returns a copy of text in capital letters.
string toUpperString(string text)
{
    for (int i = 0; i < static_cast<int>(text.length()); i++)
        text[i] = toupper(text[i]);
    return text;
}

// Leap year: divisible by 4, except century years not divisible by 400.
bool isLeapYear(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// Days in a month; February depends on the leap year.
int getDaysInMonth(int month, int year)
{
    if (month == 2)
    {
        if (isLeapYear(year))
            return 29;
        return 28;
    }
    else if (month == 4 || month == 6 || month == 9 || month == 11)
    {
        return 30;
    }
    return 31;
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
