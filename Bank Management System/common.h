#ifndef BMS_COMMON_H
#define BMS_COMMON_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define BMS_NAME "CYBERBADFIT BANK"
#define BMS_VERSION "1.0"
#define NAME_LEN 64
#define USER_LEN 32
#define HASH_LEN 65
#define DATE_LEN 20
#define NOTE_LEN 128
#define MAX_LOGIN_ATTEMPTS 3

#define CUSTOMERS_FILE "customers.dat"
#define ACCOUNTS_FILE "accounts.dat"
#define EMPLOYEES_FILE "employees.dat"
#define TRANSACTIONS_FILE "transactions.dat"
#define LOANS_FILE "loans.dat"
#define FD_FILE "fd.dat"
#define CARDS_FILE "cards.dat"
#define CHEQUES_FILE "cheques.dat"
#define LOGS_FILE "logs.dat"
#define BRANCHES_FILE "branches.dat"
#define BACKUP_FILE "backup.dat"

typedef enum { ROLE_ADMIN = 1, ROLE_EMPLOYEE, ROLE_CUSTOMER } Role;
typedef enum { ACCOUNT_SAVINGS = 1, ACCOUNT_CURRENT } AccountType;
typedef enum { STATUS_ACTIVE = 1, STATUS_FROZEN, STATUS_CLOSED } AccountStatus;
typedef enum { TX_DEPOSIT = 1, TX_WITHDRAWAL, TX_TRANSFER_OUT, TX_TRANSFER_IN,
               TX_LOAN_DISBURSAL, TX_FD_OPEN, TX_ATM_WITHDRAWAL } TransactionType;
typedef enum { REQUEST_PENDING = 1, REQUEST_APPROVED, REQUEST_REJECTED } RequestStatus;

typedef struct {
    uint32_t id;
    char username[USER_LEN];
    char password_hash[HASH_LEN];
    char security_answer_hash[HASH_LEN];
    char name[NAME_LEN];
    char email[NAME_LEN];
    char mobile[20];
    char aadhaar[20];
    char pan[16];
    char address[NOTE_LEN];
    char nominee[NAME_LEN];
    char photo_file[NOTE_LEN];
    unsigned int failed_attempts;
    bool locked;
    bool kyc_verified;
    uint32_t reward_points;
    char created_at[DATE_LEN];
} Customer;

typedef struct {
    uint32_t id;
    char username[USER_LEN];
    char password_hash[HASH_LEN];
    char name[NAME_LEN];
    char designation[NAME_LEN];
    uint32_t branch_id;
    unsigned int failed_attempts;
    bool locked;
    bool active;
    char created_at[DATE_LEN];
} Employee;

typedef struct {
    uint32_t id;
    char name[NAME_LEN];
    char city[NAME_LEN];
    char ifsc[16];
    char address[NOTE_LEN];
    bool active;
} Branch;

typedef struct {
    uint64_t number;
    uint32_t customer_id;
    uint32_t branch_id;
    AccountType type;
    AccountStatus status;
    double balance;
    double minimum_balance;
    char transaction_pin_hash[HASH_LEN];
    char opened_at[DATE_LEN];
} Account;

typedef struct {
    uint64_t id;
    uint64_t account_no;
    uint64_t related_account_no;
    TransactionType type;
    double amount;
    double balance_after;
    char reference[NOTE_LEN];
    char timestamp[DATE_LEN];
    bool flagged;
} Transaction;

typedef struct {
    uint32_t id;
    uint32_t customer_id;
    uint64_t account_no;
    double principal;
    double annual_rate;
    unsigned int months;
    double emi;
    double outstanding;
    RequestStatus status;
    char applied_at[DATE_LEN];
} Loan;

typedef struct {
    uint32_t id;
    uint32_t customer_id;
    uint64_t account_no;
    double principal;
    double annual_rate;
    unsigned int months;
    double maturity_amount;
    RequestStatus status;
    char opened_at[DATE_LEN];
} FixedDeposit;

typedef struct {
    uint64_t number;
    uint64_t account_no;
    char pin_hash[HASH_LEN];
    char expiry[8];
    bool active;
    bool blocked;
} Card;

typedef struct {
    uint32_t id;
    uint64_t account_no;
    unsigned int leaves;
    RequestStatus status;
    char requested_at[DATE_LEN];
} ChequeBook;

typedef struct {
    uint64_t id;
    Role actor_role;
    uint32_t actor_id;
    char action[NOTE_LEN];
    char timestamp[DATE_LEN];
} AuditLog;

typedef struct TransactionNode {
    Transaction value;
    struct TransactionNode *next;
} TransactionNode;

void bms_now(char out[DATE_LEN]);
uint64_t bms_id(void);
const char *role_name(Role role);
const char *account_type_name(AccountType type);
const char *account_status_name(AccountStatus status);
const char *transaction_type_name(TransactionType type);
const char *request_status_name(RequestStatus status);

#endif
