#include "reports.h"

#include "storage.h"
#include "ui.h"

#include <stdio.h>
#include <stdlib.h>

#define R_RESET "\033[0m"
#define R_CYAN "\033[96m"
#define R_GREEN "\033[92m"
#define R_YELLOW "\033[93m"
#define R_BOLD "\033[1m"

static int transaction_descending(const void *left, const void *right) {
    const Transaction *a = (const Transaction *)left;
    const Transaction *b = (const Transaction *)right;
    if (a->amount < b->amount) return 1;
    if (a->amount > b->amount) return -1;
    return 0;
}

static void dashboard_row(const char *label, const char *value) {
    (void)printf("  | %-27s | " R_GREEN "%30s" R_RESET " |\n", label, value);
}

void reports_dashboard(void) {
    Customer *customers = NULL;
    Account *accounts = NULL;
    Transaction *transactions = NULL;
    Loan *loans = NULL;
    size_t cc = 0U, ac = 0U, tc = 0U, lc = 0U, i;
    double deposits = 0.0, loan_book = 0.0, total_balance = 0.0;
    char value[48];

    (void)storage_read_all(STORE_CUSTOMER, (void **)&customers, &cc);
    (void)storage_read_all(STORE_ACCOUNT, (void **)&accounts, &ac);
    (void)storage_read_all(STORE_TRANSACTION, (void **)&transactions, &tc);
    (void)storage_read_all(STORE_LOAN, (void **)&loans, &lc);

    for (i = 0U; i < ac; ++i) total_balance += accounts[i].balance;
    for (i = 0U; i < tc; ++i) if (transactions[i].type == TX_DEPOSIT) deposits += transactions[i].amount;
    for (i = 0U; i < lc; ++i) if (loans[i].status == REQUEST_APPROVED) loan_book += loans[i].outstanding;

    (void)printf("\n" R_CYAN R_BOLD);
    (void)printf("  +---------------------------------------------------------------+\n");
    (void)printf("  | BANK GROWTH DASHBOARD                 LIVE OPERATIONS VIEW |\n");
    (void)printf("  +-----------------------------+---------------------------------+\n");
    (void)printf(R_RESET);
    (void)printf("  | %-27s | %-31s |\n", "METRIC", "CURRENT VALUE");
    (void)printf("  +-----------------------------+---------------------------------+\n");
    (void)snprintf(value, sizeof value, "%lu", (unsigned long)cc); dashboard_row("Customers", value);
    (void)snprintf(value, sizeof value, "%lu", (unsigned long)ac); dashboard_row("Active accounts", value);
    (void)snprintf(value, sizeof value, "Rs. %.2f", total_balance); dashboard_row("Current deposits", value);
    (void)snprintf(value, sizeof value, "Rs. %.2f", deposits); dashboard_row("Deposit transaction flow", value);
    (void)snprintf(value, sizeof value, "Rs. %.2f", loan_book); dashboard_row("Approved loan book", value);
    (void)snprintf(value, sizeof value, "%lu", (unsigned long)tc); dashboard_row("Transactions recorded", value);
    (void)printf(R_CYAN "  +-----------------------------+---------------------------------+\n" R_RESET);

    free(customers);
    free(accounts);
    free(transactions);
    free(loans);
}

void reports_transactions(void) {
    Transaction *items = NULL;
    size_t count = 0U, i, show;
    if (!storage_read_all(STORE_TRANSACTION, (void **)&items, &count)) {
        ui_error("Could not read transaction report.");
        return;
    }
    qsort(items, count, sizeof *items, transaction_descending);
    show = count < 20U ? count : 20U;
    (void)printf("\n  " R_CYAN R_BOLD "TOP TRANSACTIONS BY VALUE" R_RESET "\n");
    (void)printf("  +-----------------+------------------+----------------+--------------+---------+\n");
    (void)printf("  | Account         | Timestamp        | Type           | Amount       | Review  |\n");
    (void)printf("  +-----------------+------------------+----------------+--------------+---------+\n");
    for (i = 0U; i < show; ++i) {
        (void)printf("  | %-15llu | %-16s | %-14s | %12.2f | %-7s |\n",
            (unsigned long long)items[i].account_no, items[i].timestamp,
            transaction_type_name(items[i].type), items[i].amount,
            items[i].flagged ? "FLAGGED" : "OK");
    }
    (void)printf("  +-----------------+------------------+----------------+--------------+---------+\n");
    if (count == 0U) (void)printf(R_YELLOW "  No transactions yet.\n" R_RESET);
    free(items);
}

void reports_audit_log(void) {
    AuditLog *items = NULL;
    size_t count = 0U, i, start = 0U;
    if (!storage_read_all(STORE_LOG, (void **)&items, &count)) {
        ui_error("Could not read audit log.");
        return;
    }
    if (count > 25U) start = count - 25U;
    (void)printf("\n  " R_CYAN R_BOLD "RECENT AUDIT ACTIVITY" R_RESET "\n");
    (void)printf("  %-17s %-16s %-10s %s\n", "Timestamp", "Actor", "ID", "Action");
    (void)printf("  ----------------------------------------------------------------------\n");
    for (i = start; i < count; ++i) {
        (void)printf("  %-17s %-16s %-10u %s\n", items[i].timestamp,
            role_name(items[i].actor_role), items[i].actor_id, items[i].action);
    }
    if (count == 0U) (void)printf(R_YELLOW "  No audit activity yet.\n" R_RESET);
    free(items);
}
