#ifndef BMS_BANK_H
#define BMS_BANK_H

#include "auth.h"

bool bank_create_customer(uint32_t *customer_id);
void bank_list_customers(void);
void bank_search_customer(void);
bool bank_add_employee(void);
void bank_list_employees(void);
bool bank_add_branch(void);
void bank_list_branches(void);
bool bank_open_account(uint32_t customer_id, uint64_t *account_no);
bool bank_customer_owns_account(uint32_t customer_id, uint64_t account_no);
void bank_list_accounts(uint32_t customer_id);
bool bank_change_account_status(void);
bool bank_deposit(uint64_t account_no, double amount, const char *reference);
bool bank_withdraw(uint64_t account_no, double amount, const char *reference, TransactionType type);
bool bank_transfer(uint64_t from, uint64_t to, double amount, const char *reference);
void bank_statement(uint64_t account_no);
void bank_customer_dashboard(uint32_t customer_id);
bool bank_apply_loan(uint32_t customer_id, uint64_t account_no);
void bank_process_loans(void);
bool bank_open_fd(uint32_t customer_id, uint64_t account_no);
bool bank_manage_card(uint32_t customer_id);
bool bank_atm(uint32_t customer_id);
bool bank_request_cheque(uint32_t customer_id);
void bank_approve_cheques(void);
void bank_notifications(uint32_t customer_id);

#endif
