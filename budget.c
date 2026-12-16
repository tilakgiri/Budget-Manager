/*
 * budget.c file
 * Implementation (definitions) of the functions declared in budget.h.
 * Pure C logic, no windows or buttons here.
 */
#include <string.h>     /* strncpy */
#include "budget.h"     /* Include our own header so the compiler checks
                           that declarations and definitions match
                           (course: Header file responsibilities)       */

/* IsValidAmount (private helper, only used inside this file)
 *
 * Written as !(amount > 0) instead of (amount <= 0) on purpose: a
 * "not a number" (NaN) value is neither bigger nor smaller than anything,
 * so this form rejects NaN as well.
 * 'static' means: not visible to other .c files.*/
static int IsValidAmount(double amount)
{
    if (!(amount > 0.0) || amount > MAX_AMOUNT)
    {
        return 0;   /* false */
    }
    return 1;       /* true  */
}

/* InitBudgets
 * An array is passed to a function as a pointer to its first element,
 * and sizeof cannot tell the length inside the function. That is why the
 * length is a separate parameter. (Course: Arrays as parameters) */
void InitBudgets(Budget budgets[], int length)
{
    /* Starting data stored in two parallel arrays. */
    const char *names[BUDGET_COUNT]     = { "Food", "Transport", "Study", "Fun" };
    const double balances[BUDGET_COUNT] = { 200.0, 100.0, 80.0, 60.0 };

    int i;
    for (i = 0; i < length && i < BUDGET_COUNT; i++)
    {
        /* strncpy copies at most NAME_LENGTH-1 characters, and we add the
           terminating '\0' ourselves so the char array is always a valid
           string. */
        strncpy(budgets[i].name, names[i], NAME_LENGTH - 1);
        budgets[i].name[NAME_LENGTH - 1] = '\0';

        budgets[i].balance = balances[i];
        budgets[i].spent   = 0.0;
    }
}

/* AddExpense
 * The budget is received as a POINTER so that we modify the ORIGINAL
 * structure instead of a copy. The arrow operator (->) reaches a member
 * through a pointer. (Course: Pointers, Structures) */
BudgetResult AddExpense(Budget *budget, double amount)
{
    if (budget == NULL)
    {
        return BUDGET_ERR_NULL;
    }
    if (!IsValidAmount(amount))
    {
        return BUDGET_ERR_INVALID_AMOUNT;
    }
    if (amount > budget->balance)
    {
        return BUDGET_ERR_INSUFFICIENT_FUNDS;
    }

    budget->balance -= amount;
    budget->spent   += amount;
    return BUDGET_OK;
}

/* AddFunds*/
BudgetResult AddFunds(Budget *budget, double amount)
{
    if (budget == NULL)
    {
        return BUDGET_ERR_NULL;
    }
    if (!IsValidAmount(amount))
    {
        return BUDGET_ERR_INVALID_AMOUNT;
    }

    budget->balance += amount;
    return BUDGET_OK;
}

/*TransferBudget
 * Same idea as the "Transfer budget" task from the Pointers lesson:
 * check everything that could go wrong FIRST, and only then change the
 * values. This way a failed transfer never leaves the budgets half-changed.*/
BudgetResult TransferBudget(Budget *from, Budget *to, double amount)
{
    if (from == NULL || to == NULL)
    {
        return BUDGET_ERR_NULL;
    }
    if (from == to)     /* Comparing two pointers: do they point to the
                           very same structure? */
    {
        return BUDGET_ERR_SAME_BUDGET;
    }
    if (!IsValidAmount(amount))
    {
        return BUDGET_ERR_INVALID_AMOUNT;
    }
    if (amount > from->balance)
    {
        return BUDGET_ERR_INSUFFICIENT_FUNDS;
    }

    from->balance -= amount;
    to->balance   += amount;
    return BUDGET_OK;
}

/*CalculateTotalBalance
 * Loops through the array and adds up each element. 'const' promises the
 * compiler (and the reader) that we do not modify the array here.*/
double CalculateTotalBalance(const Budget budgets[], int length)
{
    double total = 0.0;
    int i;

    for (i = 0; i < length; i++)
    {
        total += budgets[i].balance;
    }
    return total;
}

/* ResultToText
 * Turns an error code into readable text. String literals live for the
 * whole program, so returning a pointer to them is safe. */
const char *ResultToText(BudgetResult result)
{
    switch (result)
    {
        case BUDGET_OK:
            return "Done.";
        case BUDGET_ERR_NULL:
            return "Please choose a budget first.";
        case BUDGET_ERR_INVALID_AMOUNT:
            return "The amount must be greater than 0 (and at most 1000000).";
        case BUDGET_ERR_INSUFFICIENT_FUNDS:
            return "Not enough money in that budget.";
        case BUDGET_ERR_SAME_BUDGET:
            return "Choose two different budgets for a transfer.";
        default:
            return "Unknown error.";
    }
}
