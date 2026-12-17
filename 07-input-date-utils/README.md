# 07 – Input & Date Utilities

**Status:** Done.

**Files:** `InputDateUtils.h`, `InputDateUtils.cpp`

**Holds:**
- Input checks: `getValidDouble()`, `getValidInt()`, `getYesNo()`, `getValidLine()`, `toUpperString()`, `finishNumber()` (rejects "2,000" or "12abc"), `findStr()` (finds words inside a name).
  Letters, negatives, and out-of-range numbers show an error and ask again. If the input ends (Ctrl+D / Ctrl+Z), the program closes normally instead of looping forever (no `exit()`).
- Dates (moved from folder 02): `isLeapYear()`, `getDaysInMonth()`, `getValidDate()`, `dateToSerialDays()`, `getElapsed()`, `displayDate()`, `displayElapsedTime()`. No date library.

Gaddis C++ Sec. 5.3 (validation loop), p. 123 (`cin.ignore`), Sec. 10.2 (`toupper`), Sec. 12.4 (`fail`, `clear`, `eof`).
