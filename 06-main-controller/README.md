# 06 – Main Controller

**Status:** Done.

**Files:** `main.cpp`

**Holds:**
- `main()`: asks for today's date, loads saved data (or runs setup), then repeats the dashboard and the 12-action menu. Data is saved after every action.
- `runSetup()`: the 4 setup stages from the prototype (income, investing, savings, categories).
- `showDashboard()` and `showActions()`: the screen from the meeting mockup.
- `getUnallocated()`: income minus everything planned.
- `manageUnallocated()`: moves unallocated money into a category, investment, or savings plan.

The menu follows Gaddis C++ Program 6-10: named constants for the choices, a `do-while` loop, and a `switch`. No global variables (Sec. 6.10).

**Build (from the repo folder):**
```
g++ -std=c++11 -Wall -I05-finance-types -I07-input-date-utils -I08-budget-manager \
    -I09-investment-sim -I10-file-manager \
    06-main-controller/main.cpp 07-input-date-utils/InputDateUtils.cpp \
    08-budget-manager/BudgetManager.cpp 09-investment-sim/InvestmentSim.cpp \
    10-file-manager/FileManager.cpp -o finance_app
./finance_app
```
