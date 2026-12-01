# 05 – Finance Types (shared blueprint)

**Status:** Done.

**Files:** `FinanceTypes.h`

**Holds:** every named constant and every struct. Header only, no .cpp.

- Array sizes: `MAX_INCOMES` 10, `MAX_ACCOUNTS` 10, `MAX_CATEGORIES` 25, `MAX_TRANS` 500, `MAX_YEARS` 50.
- `MAX_AMOUNT` ($10,000,000) blocks unrealistic numbers. `EPSILON` (half a cent) replaces `==` on doubles.
- Five account types with yearly rates and risk labels (`TYPE_NAMES`, `TYPE_RATES`, `TYPE_RISK`). Change a rate here and the whole program follows.
- The 19 quick-add category names from the prototype, month names, and file names.
- Structs: `Date`, `Income`, `Account`, `Category`, `Transaction`.

Gaddis C++ Ch. 2 (constants), Ch. 7 (arrays), Ch. 11 (structs), Sec. 13.5 (`#ifndef` guard).
