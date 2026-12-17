# Project Plan – CISP Personal Finance App

Text-only C++ program. Gaddis books only:
*Programming Logic and Design* 5e (PLD) and *Starting Out with C++* 8e (C++), Ch. 1–12.
This plan follows the PLD program-design steps (Sec. 2.1): understand the task,
break it into modules (hierarchy chart), say what each module takes in and gives back
(IPO), write pseudocode for the hard parts, then code, test, and hand-trace.

It combines three sources:
- the prototype `code.cpp` shown in the Nov 25 meeting (kept in `00-prototype/`),
- the dashboard mockup from the same meeting,
- the meeting's to-do list: more investment choices, growth over many years,
  a dashboard with actions, transactions, an "unallocated" amount, and a
  warning when a budget goes over the income.

---

## 1. What the user enters and what they see

**First run (no `budget_data.txt` yet): setup in 4 stages**

| Stage | User enters | Program shows |
|---|---|---|
| 0. Date | Today's date (month, year, day) | Saved as the start date |
| 1. Income | Name, pay frequency (1 weekly, 2 twice a month, 3 monthly), paycheck amount. Repeat until `N` | List of sources with each monthly estimate; offer to edit |
| 2. Investing (optional) | Name, starting balance, amount per month, type 1–4 | Risk warning box for risky types; list; offer to edit |
| 3. Savings (optional) | Name, starting balance, amount per month | List; offer to edit |
| 4. Categories | A number from the common list (1–19) or 0 to type a name, then the budget amount | Income bar after each one; **warning** if the amount goes over the income |

**Every run after that:** today's date, then the dashboard (below) and the action menu.

```
Month: December 2026                 Today: 12/01/2026
Tracking since 11/01/2026: 0 year(s), 1 month(s), 0 day(s) (30 days)

Categories -----------------------
Groceries - $50.00 / $150.00 ($100.00 left)
[#######-------------]

Income ---------------------------
Monthly estimate:  $2000.00
Unallocated:       $350.00
Spent this month:  $450.00   SURPLUS
Income planned:    [#################---] 83%
# of sources:      2

Investing ------------------------
This month's investment: $100.00
 1. Main (S&P 500 index, 7.00%/yr, High risk)
    Start $1000.00, +$100.00 a month, est. value $1100.00
Total evaluation: $1100.00

Savings --------------------------
...

Actions:
 1. Add transaction           7. Edit categories
 2. Edit transaction          8. Edit investment plan
 3. Edit income sources       9. Edit savings plan
 4. View recent transactions 10. Manage unallocated money
 5. View month history       11. Search transactions
 6. View report + projection 12. Save and exit
```

| Action | User enters | Output |
|---|---|---|
| 1 | Category number, what was bought, amount, today's date or another date | Transaction saved in date order |
| 2 | Transaction number, then what to change (name, amount, category, date) or delete | Updated list |
| 3 | Add / rename / change amount / delete an income source | Updated list |
| 4 | Nothing | Last 10 transactions, newest first |
| 5 | Month and year | That month's transactions sorted high to low, the total, the top single purchase (what was bought), and the top category |
| 6 | Years to project (1–50) | Report on screen and in `finance_report.txt`; transactions copied to `expenses.csv` |
| 7–9 | Add / change / delete items | Updated list with the income bar and over-income warning |
| 10 | Where to move unallocated money and how much | New budget or monthly amount |
| 11 | A purchase name | Every matching transaction, or "No matches" |
| 12 | Nothing | Data saved, "Goodbye" |

Every number is checked: letters, negatives, and out-of-range values show an
error and ask again (`cin.fail()`, `cin.clear()`, `cin.ignore()`). Amounts over
$10,000,000 are refused (the meeting's "error state for unrealistic numbers").

---

## 2. Hierarchy chart (PLD Sec. 3.2)

```
main
├── getValidDate                         (07)
├── loadData / saveData                  (10)
├── runSetup                             (06)
│   ├── addIncome, showIncomes, editIncomes          (08)
│   ├── addAccount, showAccounts, editAccounts       (09)
│   └── addCategory, showCategories, editCategories  (08)
├── showDashboard                        (06)
│   ├── showCategories, showIncomeBar    (08)
│   └── showAccounts                     (09)
└── action menu (do-while + switch)
    ├── 1 addTransaction → insertByDate                    (08)
    ├── 2 editTransaction → removeTransaction, insertByDate (08)
    ├── 3 editIncomes                                       (08)
    ├── 4 showRecent                                        (08)
    ├── 5 showMonthHistory (Insertion Sort)                 (08)
    ├── 6 saveReport → growOneYear                          (10, 09)
    ├── 7 editCategories                                    (08)
    ├── 8/9 editAccounts                                    (09)
    ├── 10 manageUnallocated                                (06)
    ├── 11 searchTransactions (linear search)               (08)
    └── 12 saveData                                         (10)
```

Shared helpers in `07`: `getValidDouble`, `getValidInt`, `getYesNo`,
`getValidLine`, `toUpperString`, `finishNumber`, `findStr`, `isLeapYear`, `getDaysInMonth`,
`dateToSerialDays`, `getElapsed`, `displayDate`, `displayElapsedTime`.

---

## 3. Data (C++ Ch. 7 arrays, Ch. 11 structures)

| Struct | Members | Array in `main` |
|---|---|---|
| `Date` | month, day, year | `today`, `startDate` |
| `Income` | name, monthly | `incomes[10]` |
| `Account` | name, balance, monthly, type | `investments[10]`, `savings[10]` |
| `Category` | name, budget | `categories[25]` |
| `Transaction` | date, category, name, amount | `transactions[500]` |

Each array has an `int` count next to it. No global variables; only global
constants (C++ Sec. 6.10). Money still unassigned is worked out when needed:

`unallocated = income − category budgets − monthly investing − monthly savings`

---

## 4. IPO summary (PLD Sec. 2.2)

| Module | Input | Processing | Output |
|---|---|---|---|
| `getValidDouble/Int` | prompt, min, max | validation loop | a good number |
| `getValidDate` | month, year, day | day limit from `getDaysInMonth` (leap years) | `Date` |
| `getElapsed` | two dates | subtract, borrow a month, borrow a year | years, months, days |
| `addIncome` | name, frequency, paycheck | weekly ×52÷12, twice a month ×24÷12 | new `Income` |
| `getPlannedAmount` | amount, free money | if amount > free money: warning + Y/N | amount |
| `insertByDate` | transaction | shift later dates right (PLD 9.3 insertion step) | array stays in date order |
| `showMonthHistory` | month, year | copy, Insertion Sort high→low, accumulate by category | total, top item, top category |
| `growOneYear` | value, monthly, rate | `(value + 12 × monthly) × (1 + rate)` | next year's value |
| `estimateValue` | account, today's date (time since that plan's start) | whole years with `growOneYear`, plus deposits for leftover months | value today |
| `saveData / loadData` | arrays | write counts, then one field per line | `budget_data.txt` |
| `saveReport` | arrays, years | write report, CSV, then read the report back to the screen | `finance_report.txt`, `expenses.csv` |

---

## 5. Pseudocode for the hard parts (PLD style)

**Over-income warning (getPlannedAmount)**
```
Set done = False
While NOT done
    Input amount (0 to 10,000,000)
    If amount > freeMoney Then
        Display "Warning: this goes over your income by $", amount − freeMoney
        Input keep (Y/N)
        Set done = keep
    Else
        Set done = True
    End If
End While
Return amount
```

**Keep transactions in date order (insertByDate)**
```
Set pos = count
While pos > 0 AND list[pos − 1].date > t.date
    Set list[pos] = list[pos − 1]
    Set pos = pos − 1
End While
Set list[pos] = t
Set count = count + 1
```

**Month history (showMonthHistory)**
```
Copy every transaction in the chosen month into monthList
Insertion Sort monthList by amount, highest first
For each item: display it, add amount to total, add amount to catTotal[item.category]
Top single purchase = monthList[0]
Top category = the subscript of the largest catTotal
```

**Growth (meeting formula aₙ = aₙ₋₁ × (1 + r))**
```
Set value = balance
For year = 1 To years
    Set value = (value + monthly × 12) × (1 + rate)
    Display year, value
End For
```
Check: $1,000 at 7% with no deposits → $1,070.00 → $1,144.90 → $1,225.04.

---

## 6. Refinement: what changed from the prototype and why

| Prototype (`code.cpp`) | Book version | Reason |
|---|---|---|
| `vector` + `erase(begin() + i)` | Arrays of structs + count; delete by shifting | `erase` uses iterators (C++ Ch. 16, past Ch. 12) |
| Global input variables | Local variables and parameters | Book warns against global variables (C++ Sec. 6.10) |
| `getline(cin >> ws, ...)` | `cin.ignore()` after every `cin >>` | `ws` is not in the book (C++ p. 123 shows `ignore`) |
| Letter choices (`w/b/m`, `e/d`, `n/a`) | Numbered menus with one `getValidInt` | One validation function for every menu (C++ Program 6-10) |
| Four copies of add/edit/delete code | One set of account functions shared by investing and savings | Less code, same behavior |
| `stoi` / `to_string` / `strlen` checks | `0` = type a name, `1–19` = pick from list | No string-to-number conversion needed |
| Tag file (`<incomes>`, `<end>`) | Count first, then one field per line | Book file pattern (C++ Sec. 5.11, Ch. 12) |
| Saved only after setup | Saved after every action | Nothing is lost if the window closes |
| Placeholder investment types | 5 types with named-constant rates and risk labels | Meeting to-do list |

---

## 7. Rates (named constants in `FinanceTypes.h`)

| Type | Yearly rate | Risk | Source |
|---|---|---|---|
| Bank savings | 0.5% | Low | Repo plan |
| S&P 500 index | 7% | High | Team choice (fixed guess) |
| NASDAQ-100 ETF | 9% | High | Team guess, confirm before the presentation |
| 10-year Treasury | 5% | Low | 10-year yield was about 5% in Nov 2026 |
| Bitcoin ETF | 15% | Very high | Team guess, confirm before the presentation |

These are planning guesses, not promises. Stock and Bitcoin values can fall.

---

## 8. Files and order of work (one commit per file)

| # | File | Folder |
|---|---|---|
| 1 | `code.cpp` (prototype, unchanged backup) | `00-prototype` |
| 2 | `PLAN.md` | root |
| 3 | `FinanceTypes.h` | `05-finance-types` |
| 4–5 | `InputDateUtils.h`, `.cpp` | `07-input-date-utils` |
| 6–7 | `BudgetManager.h`, `.cpp` | `08-budget-manager` |
| 8–9 | `InvestmentSim.h`, `.cpp` | `09-investment-sim` |
| 10–11 | `FileManager.h`, `.cpp` | `10-file-manager` |
| 12 | `main.cpp` | `06-main-controller` |
| 13 | READMEs | every folder |

Folders 01–04 stay as standalone demos. The login (01) is not part of the
main program; the meeting left it as "only if there is time."

**Build:**
```
g++ -std=c++11 -Wall -I05-finance-types -I07-input-date-utils -I08-budget-manager \
    -I09-investment-sim -I10-file-manager \
    06-main-controller/main.cpp 07-input-date-utils/InputDateUtils.cpp \
    08-budget-manager/BudgetManager.cpp 09-investment-sim/InvestmentSim.cpp \
    10-file-manager/FileManager.cpp -o finance_app
```

---

## 9. Test plan (PLD Ch. 7)

| Test | Expected |
|---|---|
| Letters where a number goes | Error, asks again |
| Feb 29 2023 / Feb 29 2024 | Day limit 28 / 29 |
| Weekly $500 paycheck | $2,166.67 a month |
| Category budget over the income | Warning with the amount over, Y/N |
| $1,000 at 7%, no deposits, 3 years | $1,070.00, $1,144.90, $1,225.04 |
| Transaction dated before older ones | Appears in date order |
| Month with no transactions | "No transactions" |
| Delete a category that has transactions | Those transactions show "(deleted)" |
| Restart the program | Data reloads, setup skipped |
