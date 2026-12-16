/*
 * main.c  -  Budget Manager (Win32 dialog application)
 * The user interface part of the program. It:
 *starts the program (WinMain),
 *shows the dialog window described in resources.rc (DialogBox),
 *reacts to the user's clicks (DialogProc),
 *asks budget.c to do the real calculations.
 
 * Win32 programs are EVENT-DRIVEN: we do not write a loop that keeps
 * checking what the user is doing. Instead Windows calls DialogProc
 * every time something happens (a button click, window opening, ...).
 */
#include <windows.h>    /* All Win32 types and functions (HWND, DialogBox) */
#include <stdio.h>      /* sprintf                                         */
#include <stdlib.h>     /* strtod                                          */
#include <string.h>     /* strlen                                          */
#include "resources.h"  /* Control IDs: BTN_EXPENSE, IDC_EDIT_AMOUNT, ...  */
#include "budget.h"     /* Budget structure and budget functions           */

#define APP_TITLE "Budget Manager"

/*
 * The data of the program: an ARRAY of STRUCTURES.
 * It is global (outside every function) because DialogProc is called by
 * Windows - we cannot pass our own arguments to it - so the callback
 * needs a place to find the data between messages.
 * 'static' = only visible inside main.c.
 */
static Budget g_budgets[BUDGET_COUNT];

/* Declaration (prototype) of the callback so WinMain can use it before
   its definition below. (Course: Declaration and definition)            */
INT_PTR CALLBACK DialogProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);


/* HELPER FUNCTIONS (user interface related)*/

/* Writes a message to the status line at the bottom of the dialog. */
static void SetStatus(HWND hDlg, const char *text)
{
    SetDlgItemText(hDlg, IDC_STATIC_STATUS, text);
}

/*
 * Redraws the list box and the total text from the g_budgets array.
 * Called every time the data may have changed.
 */
static void RefreshDisplay(HWND hDlg)
{
    char line[100];     /* char array used as a text buffer */
    int i;

    /* Empty the list box, then add one line per budget. */
    SendDlgItemMessage(hDlg, IDC_LIST_BUDGETS, LB_RESETCONTENT, 0, 0);

    for (i = 0; i < BUDGET_COUNT; i++)
    {
        /* \t = tab character. The list box has tab stops (set in
           WM_INITDIALOG) so values line up in neat columns.
           %.2f = print a double with two decimals.                    */
        sprintf(line, "%s\t%.2f\t%.2f",
                g_budgets[i].name, g_budgets[i].balance, g_budgets[i].spent);

        SendDlgItemMessage(hDlg, IDC_LIST_BUDGETS, LB_ADDSTRING, 0, (LPARAM)line);
    }

    sprintf(line, "Total available: %.2f EUR",
            CalculateTotalBalance(g_budgets, BUDGET_COUNT));
    SetDlgItemText(hDlg, IDC_STATIC_TOTAL, line);
}

/*
 * Reads the text of the amount field and converts it to a double.
 * Returns TRUE on success and stores the number to *amount (a pointer
 * parameter used as an "extra return value"; course: Pointers).
 *
 * We read TEXT and convert it ourselves, because GetDlgItemInt only
 * understands whole numbers and money has cents.
 */
static BOOL ReadAmount(HWND hDlg, double *amount)
{
    char buffer[32];
    char *end;          /* strtod stores here where it stopped reading */
    size_t i;

    GetDlgItemText(hDlg, IDC_EDIT_AMOUNT, buffer, sizeof(buffer));

    /* In Finland people write 12,50 - C wants 12.50. Replace the comma. */
    for (i = 0; i < strlen(buffer); i++)
    {
        if (buffer[i] == ',')
        {
            buffer[i] = '.';
        }
    }

    if (buffer[0] == '\0')
    {
        return FALSE;               /* The field is empty */
    }

    *amount = strtod(buffer, &end); /* Text -> double */

    /* Skip trailing spaces; if anything else is left, the input was not
       a clean number (for example "12abc"). */
    while (*end == ' ')
    {
        end++;
    }
    if (*end != '\0')
    {
        return FALSE;
    }
    return TRUE;
}

/*
 * Returns a POINTER to the budget chosen in a combo box, or NULL if
 * nothing is chosen. The combo box item index matches the array index
 * because we added the items in array order.
 */
static Budget *GetSelectedBudget(HWND hDlg, int comboId)
{
    LRESULT index = SendDlgItemMessage(hDlg, comboId, CB_GETCURSEL, 0, 0);

    if (index == CB_ERR || index < 0 || index >= BUDGET_COUNT)
    {
        return NULL;
    }
    return &g_budgets[index];       /* & = address of the array element */
}

/*
 * Shared ending of every operation: show the result to the user.
 * Success -> status line and refreshed list.
 * Failure -> a message box explaining what went wrong.
 */
static void ShowResult(HWND hDlg, BudgetResult result, const char *successText)
{
    if (result == BUDGET_OK)
    {
        SetStatus(hDlg, successText);
        RefreshDisplay(hDlg);
    }
    else
    {
        SetStatus(hDlg, ResultToText(result));
        MessageBox(hDlg, ResultToText(result), APP_TITLE, MB_OK | MB_ICONWARNING);
    }
}


/* BUTTON HANDLERS - one function per button keeps DialogProc short */

static void OnExpense(HWND hDlg)
{
    double amount;
    Budget *budget = GetSelectedBudget(hDlg, IDC_COMBO_FROM);
    char text[100];

    if (!ReadAmount(hDlg, &amount))
    {
        SetStatus(hDlg, "Please type a valid amount (for example 12.50).");
        MessageBox(hDlg, "Please type a valid amount (for example 12.50).",
                   APP_TITLE, MB_OK | MB_ICONWARNING);
        return;
    }

    BudgetResult result = AddExpense(budget, amount);

    sprintf(text, "Spent %.2f EUR from %s.", amount, budget ? budget->name : "?");
    ShowResult(hDlg, result, text);
}

static void OnAddFunds(HWND hDlg)
{
    double amount;
    Budget *budget = GetSelectedBudget(hDlg, IDC_COMBO_FROM);
    char text[100];

    if (!ReadAmount(hDlg, &amount))
    {
        SetStatus(hDlg, "Please type a valid amount (for example 12.50).");
        MessageBox(hDlg, "Please type a valid amount (for example 12.50).",
                   APP_TITLE, MB_OK | MB_ICONWARNING);
        return;
    }

    BudgetResult result = AddFunds(budget, amount);

    sprintf(text, "Added %.2f EUR to %s.", amount, budget ? budget->name : "?");
    ShowResult(hDlg, result, text);
}

static void OnTransfer(HWND hDlg)
{
    double amount;
    Budget *from = GetSelectedBudget(hDlg, IDC_COMBO_FROM);
    Budget *to   = GetSelectedBudget(hDlg, IDC_COMBO_TO);
    char text[120];

    if (!ReadAmount(hDlg, &amount))
    {
        SetStatus(hDlg, "Please type a valid amount (for example 12.50).");
        MessageBox(hDlg, "Please type a valid amount (for example 12.50).",
                   APP_TITLE, MB_OK | MB_ICONWARNING);
        return;
    }

    BudgetResult result = TransferBudget(from, to, amount);

    /* from and to are only safe to use in the text if the transfer
       succeeded (then neither can be NULL). */
    if (result == BUDGET_OK)
    {
        sprintf(text, "Transferred %.2f EUR from %s to %s.",
                amount, from->name, to->name);
    }
    else
    {
        text[0] = '\0';
    }
    ShowResult(hDlg, result, text);
}

static void OnReset(HWND hDlg)
{
    /* MessageBox returns which button the user pressed. */
    int answer = MessageBox(hDlg, "Reset all budgets to their starting values?",
                            APP_TITLE, MB_YESNO | MB_ICONQUESTION);

    if (answer == IDYES)
    {
        InitBudgets(g_budgets, BUDGET_COUNT);
        SetDlgItemText(hDlg, IDC_EDIT_AMOUNT, "");
        SetStatus(hDlg, "All budgets were reset.");
        RefreshDisplay(hDlg);
    }
}


/* WinMain - entry point of a Win32 GUI program (replaces int main)*/
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpCmdLine, int nCmdShow)
{
    /* These parameters are required by Windows but we do not need them.
       Casting to void tells the compiler we ignore them on purpose.     */
    (void)hPrevInstance;
    (void)lpCmdLine;
    (void)nCmdShow;

    /*
     * DialogBox creates a MODAL dialog from the resource DLG_MAIN.
     * It does not return until the dialog is closed with EndDialog().
     * Arguments: program instance, dialog resource, parent window
     * (NULL = none), callback function that handles the messages.
     */
    DialogBox(hInstance, MAKEINTRESOURCE(DLG_MAIN), NULL, DialogProc);

    return 0;
}


/*DialogProc - the callback; Windows calls it for every message*/
INT_PTR CALLBACK DialogProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    (void)lParam;   /* not needed by any message we handle */

    switch (message)
    {
        /* ---- Sent once, just before the dialog is displayed ---------- */
        case WM_INITDIALOG:
        {
            int i;
            /* Tab stops (in dialog units) for the list box columns:
               the 2nd column starts at 90 and the 3rd at 160. */
            UINT tabStops[2] = { 90, 160 };

            InitBudgets(g_budgets, BUDGET_COUNT);

            SendDlgItemMessage(hDlg, IDC_LIST_BUDGETS, LB_SETTABSTOPS,
                               2, (LPARAM)tabStops);

            /* Put every budget name into both combo boxes. */
            for (i = 0; i < BUDGET_COUNT; i++)
            {
                SendDlgItemMessage(hDlg, IDC_COMBO_FROM, CB_ADDSTRING, 0,
                                   (LPARAM)g_budgets[i].name);
                SendDlgItemMessage(hDlg, IDC_COMBO_TO, CB_ADDSTRING, 0,
                                   (LPARAM)g_budgets[i].name);
            }
            /* Select item 0 in the first box and item 1 in the second, so
               a transfer is possible straight away. */
            SendDlgItemMessage(hDlg, IDC_COMBO_FROM, CB_SETCURSEL, 0, 0);
            SendDlgItemMessage(hDlg, IDC_COMBO_TO,   CB_SETCURSEL, 1, 0);

            /* Limit the amount field to 15 characters. */
            SendDlgItemMessage(hDlg, IDC_EDIT_AMOUNT, EM_LIMITTEXT, 15, 0);

            RefreshDisplay(hDlg);
            return TRUE;
        }

        /* ---- Sent when a control is used (button click etc.) --------- */
        case WM_COMMAND:
            /* wParam holds two numbers: LOWORD = control ID,
               HIWORD = notification code (what happened to the control). */
            if (HIWORD(wParam) == BN_CLICKED)
            {
                switch (LOWORD(wParam))
                {
                    case BTN_EXPENSE:   OnExpense(hDlg);  return TRUE;
                    case BTN_ADDFUNDS:  OnAddFunds(hDlg); return TRUE;
                    case BTN_TRANSFER:  OnTransfer(hDlg); return TRUE;
                    case BTN_RESET:     OnReset(hDlg);    return TRUE;
                }
            }
            return FALSE;   /* Not handled by us; let Windows deal with it */

        /* ---- Sent when the user clicks the X button ------------------ */
        case WM_CLOSE:
            EndDialog(hDlg, 0);     /* Closes the dialog; DialogBox returns */
            return TRUE;
    }

    return FALSE;   /* Message not handled by us */
}
