# 08 – Budget Manager

**Status:** Done.

**Files:** `BudgetManager.h`, `BudgetManager.cpp`

**Holds:**
- Totals and bars: `totalIncome()`, `totalBudgets()`, `spentInMonth()`, `cashStatus()` (surplus / break-even / deficit), `makeBar()`, `showIncomeBar()`.
- `getPlannedAmount()`: shows a **warning** when a budget or monthly amount goes over the income, then asks Y/N.
- Income: `getMonthlyPay()` (weekly ×52÷12, twice a month ×24÷12), `addIncome()`, `showIncomes()`, `editIncomes()`.
- Categories: `addCategory()` (quick-add list or typed name), `showCategories()` (spent / budget with a progress bar), `editCategories()`, `listCategoryNames()`.
- Transactions: `addTransaction()`, `insertByDate()` (keeps the array in date order), `removeTransaction()`, `editTransaction()`, `showRecent()` (last 10), `showMonthHistory()` (Insertion Sort, top purchase, top category), `searchTransactions()` (linear search; finds the words anywhere in the name, any capitals). Purchases cannot be dated after today (`getPastDate()`).

Gaddis C++ Ch. 5, Ch. 7, Sec. 8.1 (linear search), Ch. 11; PLD Sec. 9.3 (Insertion Sort).
