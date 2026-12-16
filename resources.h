/*
 * resources.h
 * Numeric identifiers shared by the resource file (resources.rc) and the
 * C code (main.c). In Pelles C the Resource Editor generates this file
 * for you; here we write it by hand so the project is easy to read.
 *
 * Naming convention (as in the course slides): the dialog is DLG_*,
 * buttons are BTN_*, other controls are IDC_*.
 * Every control ID must be unique inside the dialog.
 */
#ifndef RESOURCES_H
#define RESOURCES_H

/* IDC_STATIC is used for labels we never need to talk to from the code. */
#ifndef IDC_STATIC
#define IDC_STATIC          -1
#endif

#define DLG_MAIN            100   /* The main dialog window              */

#define IDC_LIST_BUDGETS    1001  /* List box showing every budget       */
#define IDC_STATIC_TOTAL    1002  /* Text: total balance of all budgets  */
#define IDC_COMBO_FROM      1003  /* Drop-down: budget to use / "from"   */
#define IDC_COMBO_TO        1004  /* Drop-down: "to" budget (transfer)   */
#define IDC_EDIT_AMOUNT     1005  /* Input field for the amount          */
#define IDC_STATIC_STATUS   1006  /* Status line at the bottom           */

#define BTN_EXPENSE         1010  /* Add expense                         */
#define BTN_ADDFUNDS        1011  /* Add funds                           */
#define BTN_TRANSFER        1012  /* Transfer between budgets            */
#define BTN_RESET           1013  /* Reset all budgets                   */

#endif /* RESOURCES_H */
