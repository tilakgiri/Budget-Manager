/*
 * budget.h
 * Public interface of the "budget logic" part of the program.
 *
 * Why a header file?  (Course: Functions and Headers)
 *   main.c needs to know WHAT budget.c can do (the declarations) but not
 *   HOW it does it (the definitions). The header is that shared promise.
 *
 * Design decision: this file and budget.c contain NO Win32 code at all.
 * The calculations can be tested on their own, and the user interface
 * (main.c) is only a thin layer on top of them.
 */
#ifndef BUDGET_H            /* Header guard: stops the file from being   */
#define BUDGET_H            /* included twice by accident                */

#define BUDGET_COUNT   4        /* How many budgets the program manages  */
#define NAME_LENGTH    30       /* Max name length incl. terminating \0  */
#define MAX_AMOUNT     1000000.0 /* Sanity limit for one transaction     */

/*
 * A structure groups the related data of ONE budget into a single type.
 * (Course: Structures)  typedef lets us write "Budget" instead of
 * "struct Budget".
 *
 * double is used for money because it has more precision than float
 * (8 bytes vs 4 bytes). (Course: Arithmetic types)
 */
typedef struct
{
    char   name[NAME_LENGTH];   /* char array = C's "string"            */
    double balance;             /* Money still available (EUR)          */
    double spent;               /* Money already spent in total (EUR)   */
} Budget;

/*
 * Functions can only return ONE value in C. Instead of returning plain
 * numbers like 0, 1, 2 (which nobody can remember) we name the possible
 * outcomes with an enum. BUDGET_OK = 0, BUDGET_ERR_NULL = 1, and so on.
 */
typedef enum
{
    BUDGET_OK = 0,
    BUDGET_ERR_NULL,               /* A pointer was NULL (nothing chosen) */
    BUDGET_ERR_INVALID_AMOUNT,     /* Amount is zero, negative or huge    */
    BUDGET_ERR_INSUFFICIENT_FUNDS, /* Not enough money in the budget      */
    BUDGET_ERR_SAME_BUDGET         /* Transfer from a budget to itself    */
} BudgetResult;

/*  Function declarations (prototypes) */

/* Fills the array with the starting names and balances. */
void InitBudgets(Budget budgets[], int length);

/* Spends money from one budget. */
BudgetResult AddExpense(Budget *budget, double amount);

/* Adds money to one budget. */
BudgetResult AddFunds(Budget *budget, double amount);

/* Moves money from one budget to another (pointers: both are modified). */
BudgetResult TransferBudget(Budget *from, Budget *to, double amount);

/* Sums the balances of all budgets. 'const' = this function only reads. */
double CalculateTotalBalance(const Budget budgets[], int length);

/* Converts a BudgetResult into a message the user can read. */
const char *ResultToText(BudgetResult result);

#endif /* BUDGET_H */
