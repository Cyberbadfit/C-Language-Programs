#include "common.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

void bms_now(char out[DATE_LEN]) {
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    if (local != NULL) {
        (void)strftime(out, DATE_LEN, "%Y-%m-%d %H:%M", local);
    } else {
        (void)snprintf(out, DATE_LEN, "unknown");
    }
}

uint64_t bms_id(void) {
    static uint64_t sequence = 0;
    uint64_t stamp = (uint64_t)time(NULL);
    sequence = (sequence + 1U) % 10000U;
    return stamp * 10000U + sequence;
}

const char *role_name(Role role) {
    switch (role) { case ROLE_ADMIN: return "Administrator"; case ROLE_EMPLOYEE: return "Employee"; case ROLE_CUSTOMER: return "Customer"; default: return "Unknown"; }
}
const char *account_type_name(AccountType type) { return type == ACCOUNT_CURRENT ? "Current" : "Savings"; }
const char *account_status_name(AccountStatus status) {
    switch (status) { case STATUS_ACTIVE: return "Active"; case STATUS_FROZEN: return "Frozen"; case STATUS_CLOSED: return "Closed"; default: return "Unknown"; }
}
const char *transaction_type_name(TransactionType type) {
    switch (type) { case TX_DEPOSIT: return "Deposit"; case TX_WITHDRAWAL: return "Withdrawal"; case TX_TRANSFER_OUT: return "Transfer Out"; case TX_TRANSFER_IN: return "Transfer In"; case TX_LOAN_DISBURSAL: return "Loan Disbursal"; case TX_FD_OPEN: return "Fixed Deposit"; case TX_ATM_WITHDRAWAL: return "ATM Withdrawal"; default: return "Unknown"; }
}
const char *request_status_name(RequestStatus status) { return status == REQUEST_APPROVED ? "Approved" : (status == REQUEST_REJECTED ? "Rejected" : "Pending"); }
