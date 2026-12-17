# cisp-finance-repo

A text-only C++ personal finance app for a CISP class.
It uses only the Gaddis textbooks:

- *Starting Out with Programming Logic and Design*, 5th Ed.
- *Starting Out with C++: From Control Structures through Objects*, 8th Ed.

No graphics and no front end. Everything runs in the console.

## What it does

The first run sets up income (weekly, twice-a-month, or monthly pay), optional investment and savings plans, and budget categories. After that, a dashboard shows this month's spending against each category, the income, the unallocated money, and the estimated value of every plan. Twelve actions cover transactions, editing, month history, search, a report with a year-by-year growth projection, and moving unallocated money.

## Folders

See **`PLAN.md`** for the plan: inputs and outputs, hierarchy chart, IPO table, pseudocode, and what changed from the prototype.

| Folder | Files | Status |
|---|---|---|
| `00-prototype/` | `code.cpp` | Backup of the first version from the Nov 25 meeting |
| `01-user-login/` | `user_login.cpp` | Done: standalone demo (not in the main app) |
| `02-dates/` | `dates.cpp` | Done: standalone; moved into 07 |
| `03-sp500-simulation/` | `sp500_simulation.cpp` | Done: standalone; moved into 09 |
| `04-bank-apy-simulation/` | `bank_apy_simulation.cpp` | Done: standalone; moved into 09 |
| `05-finance-types/` | `FinanceTypes.h` | Done: constants and structs |
| `06-main-controller/` | `main.cpp` | Done: setup, dashboard, action menu |
| `07-input-date-utils/` | `InputDateUtils.h`, `.cpp` | Done: input checks and dates |
| `08-budget-manager/` | `BudgetManager.h`, `.cpp` | Done: income, categories, transactions |
| `09-investment-sim/` | `InvestmentSim.h`, `.cpp` | Done: plans, risk warning, growth |
| `10-file-manager/` | `FileManager.h`, `.cpp` | Done: save, load, report, CSV |

## Build and run

```
g++ -std=c++11 -Wall -I05-finance-types -I07-input-date-utils -I08-budget-manager \
    -I09-investment-sim -I10-file-manager \
    06-main-controller/main.cpp 07-input-date-utils/InputDateUtils.cpp \
    08-budget-manager/BudgetManager.cpp 09-investment-sim/InvestmentSim.cpp \
    10-file-manager/FileManager.cpp -o finance_app
./finance_app
```

To start setup over, delete `budget_data.txt` from the folder you run it in.

## Rates used (yearly guesses, not promises)

| Option | Rate | Risk |
|---|---|---|
| Bank savings | 0.5% | Low |
| S&P 500 index | 7% | High: can lose money |
| NASDAQ-100 ETF | 9% | High: can lose money |
| 10-year Treasury | 5% | Low |
| Bitcoin ETF | 15% | Very high: can lose most of it |

<!-- Test change to verify the fork and pull request workflow. -->
