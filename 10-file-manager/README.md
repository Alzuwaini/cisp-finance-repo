# 10 – File Manager

**Status:** Done.

**Files:** `FileManager.h`, `FileManager.cpp`, `expenses.csv`, `finance_report.txt`

**Holds:**
- `saveData()` / `loadData()`: everything goes in `budget_data.txt`. Each list is written as its count, then one field per line. If the file is missing or damaged, `loadData()` returns false and setup runs.
- `readAccounts()` / `writeAccounts()`: shared by the investment and savings lists (file streams passed by reference). Each plan line also holds its start date, so a `budget_data.txt` from before this change will not load: delete it and run setup again.
- `saveReport()` and `writeProjection()`: write `finance_report.txt` (income vs spending, spending by category, a year-by-year projection for every plan) and `expenses.csv` (every transaction, for a spreadsheet), then read the report back to the screen.

`expenses.csv` and `finance_report.txt` are made by the program in the folder it runs from; the copies here are empty placeholders.

Gaddis C++ Sec. 5.11 (files, testing the open), Ch. 12 (file streams as parameters, `getline`, `fail()`).
