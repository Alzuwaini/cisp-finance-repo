# 09 – Investment Simulator

**Status:** Done.

**Files:** `InvestmentSim.h`, `InvestmentSim.cpp`

**Holds:** one set of functions for both investment and savings plans (savings plans are always the bank type).
- `growOneYear()`: `(value + 12 × monthly) × (1 + rate)`, the meeting formula a(n) = a(n−1) × (1 + r) with monthly deposits. $1,000 at 7% with no deposits → $1,070.00 → $1,144.90 → $1,225.04.
- `estimateValue()`: value today, counted from the day that plan was added (each plan saves its own start date).
- `chooseType()` and `showRiskWarning()`: the warning box from folder 03, shown for every risky type.
- `addAccount()`, `showAccounts()`, `editAccounts()`, `totalMonthly()`.

| Type | Yearly rate | Risk |
|---|---|---|
| Bank savings | 0.5% | Low |
| S&P 500 index | 7% | High |
| NASDAQ-100 ETF | 9% (team guess) | High |
| 10-year Treasury | 5% | Low |
| Bitcoin ETF | 15% (team guess) | Very high |

Code from folders 03 and 04 moved here. Gaddis C++ Ch. 5 (`for` loop instead of `pow()`), Ch. 7, Sec. 4.13, Ch. 11.
