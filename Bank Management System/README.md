# CYBERBADFIT Bank Management System

<p align="center">
  <strong>A modular, console-first banking simulation built in ANSI C.</strong><br>
  Role-based banking operations, local binary persistence, auditability, and a polished terminal UI.
</p>

<p align="center">
  <a href="#quick-start">Quick Start</a> &bull;
  <a href="#features">Features</a> &bull;
  <a href="#demo-accounts">Demo Accounts</a> &bull;
  <a href="#project-structure">Architecture</a> &bull;
  <a href="#security-note">Security</a>
</p>

---

## About

**CYBERBADFIT Bank Management System** is a portfolio-grade C project that models the everyday workflows of a small bank. It uses a clean modular architecture instead of a single large source file and keeps data between sessions with typed binary files.

The program has separate dashboards for administrators, employees, and customers. It is designed for Windows, Linux, and macOS terminals, with an ASCII-only interface that remains readable in older Windows consoles.

```text
  +----------------------------------------------------------------------+
  | CYBERBADFIT BANK  |  ADMINISTRATOR DASHBOARD                        |
  +----------------------------------------------------------------------+

  +---------------------------------------------------------------+
  | BANK GROWTH DASHBOARD                 LIVE OPERATIONS VIEW |
  +-----------------------------+---------------------------------+
  | METRIC                      | CURRENT VALUE                   |
  +-----------------------------+---------------------------------+
  | Customers                   |                              1  |
  | Current deposits            |                    Rs. 25000.00 |
  +-----------------------------+---------------------------------+
```

## Features

### Role-based access

| Role | Capabilities |
| --- | --- |
| **Administrator** | View growth metrics, manage customers, employees, branches, account status, loans, cheques, reports, backups, restores, and audit history. |
| **Employee** | Register customers, open accounts, process transactions, search accounts, review loans, and view reports. |
| **Customer** | View account balances, deposit, withdraw, transfer funds, print statements, apply for loans, open FDs, use the ATM simulator, request cards/cheques, and change password. |

### Banking services

- Savings and current accounts with minimum-balance protection
- Cash deposits, withdrawals, electronic transfers, and account statements
- Fixed deposit calculator with maturity estimate
- Loan application queue with approval/rejection workflow and EMI calculation
- Debit-card issuance and protected ATM withdrawal simulation
- Cheque-book requests and approval workflow
- Branch, customer, and employee records
- Transaction review flags for high-value activity
- Notifications for loan and FD activity

### Security and observability

- SHA-256 password hashes (no plain-text passwords in records)
- Password masking in the terminal
- Three failed login attempts trigger persistent customer/employee lockout
- Transaction PIN hashes and debit-card PIN hashes
- Audit trail for logins, logouts, and dashboard activity
- Validated single-file backup and restore workflow

### C programming concepts demonstrated

- Separate `.c` and `.h` modules with clear responsibilities
- Structures, enums, pointers, dynamic memory allocation, and safe input parsing
- Linked-list queue for pending-loan processing
- LIFO stack for transaction-statement history
- Binary search tree for account lookup
- Sorting transaction reports with `qsort`
- Binary persistence with `fread`, `fwrite`, `fseek`, and typed records

## Quick Start

### Windows (MinGW / GCC)

```powershell
git clone https://github.com/Cyberbadfit/C-Language-Programs.git
cd C-Language-Programs

# Go to this project folder if it is stored inside the repository.
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -O2 main.c common.c ui.c storage.c auth.c bank.c reports.c -lm -o bank_management_system.exe
.ank_management_system.exe
```

### Linux / macOS

```bash
make
./bank_management_system
```

The source is C17-compatible. The Windows command above uses `-std=c11` because older MinGW releases commonly installed on Windows do not recognize the `-std=c17` compiler flag.

> For the best color and animation experience on Windows, use **Windows Terminal** or a recent **PowerShell** window.

## Demo Accounts

On the first launch, the app creates sample records only if the corresponding data files are empty.

| Role | Username | Password |
| --- | --- | --- |
| Administrator | `admin` | `Admin@123` |
| Employee | `employee` | `Employee@123` |
| Customer | `demo` | `Customer@123` |

Demo customer details:

```text
Customer       : Aarav Sharma
Account number : 10010001
Opening balance: Rs. 25,000.00
Transaction PIN: 1234
Debit-card PIN : 1234
```

The demo customer has a pending loan application and an active debit card so that administrator, employee, and customer features can be explored immediately.

## Project Structure

```text
.
|-- main.c           # Application entry point and role dashboards
|-- common.c/.h      # Shared models, constants, IDs, and display helpers
|-- ui.c/.h          # Console design, colors, splash screen, input handling
|-- auth.c/.h        # SHA-256 hashing, authentication, lockout, demo seeding
|-- storage.c/.h     # Binary persistence, audit logging, backup/restore
|-- bank.c/.h        # Banking workflows and data structures
|-- reports.c/.h     # Analytics, transaction report, audit report
|-- Makefile         # Unix-like build automation
`-- README.md        # Project documentation
```

## Persistent Data Files

All records are saved beside the executable, so they remain available after the program exits.

| File | Contents |
| --- | --- |
| `customers.dat` | Customer identity, KYC, profile, login state |
| `accounts.dat` | Savings/current accounts and balances |
| `employees.dat` | Employee profiles and login state |
| `transactions.dat` | Deposits, withdrawals, transfers, and fraud-review flags |
| `loans.dat` | Loan applications, status, EMI, and outstanding balance |
| `fd.dat` | Fixed-deposit records and maturity values |
| `cards.dat` | Debit-card status and PIN hash |
| `cheques.dat` | Cheque-book requests |
| `logs.dat` | Audit trail |
| `branches.dat` | Branch information |
| `backup.dat` | Validated backup archive created from the admin dashboard |

> Do not edit `.dat` files manually. They contain binary records, not readable text.

## Main Workflows

### Administrator workflow

```text
Login -> Dashboard -> Manage records / approve requests / reports -> Backup -> Logout
```

### Customer transfer workflow

```text
Customer login -> Banking transactions -> Transfer -> Source account -> Destination account -> Amount -> Audit log
```

### Backup and restore

```text
Administrator dashboard -> Backup database -> backup.dat
Administrator dashboard -> Restore database -> Validates and restores backup.dat
```

## Build Quality

The project is compiled with strict diagnostics:

```text
-Wall -Wextra -Wpedantic -Werror
```

This helps keep every module free from compiler warnings. The program avoids non-portable UI glyphs; its main interface uses ASCII borders plus ANSI colors for dependable Windows console rendering.

## Security Note

This project is an **educational local banking simulation**, not software for handling real money or personal banking data. SHA-256 demonstrates one-way password storage, but a production system must additionally use a dedicated password-hashing algorithm with per-user salts (such as Argon2id), encrypted storage, TLS, database transactions, access-control policies, secure recovery flows, monitoring, and independent security review.

## Contributing

Contributions are welcome. Useful extensions include recurring payments, beneficiary verification, account ownership transfer, richer branch analytics, statement export, and stronger password-recovery flows.

1. Fork the repository.
2. Create a feature branch.
3. Keep the build warning-free.
4. Submit a pull request with a clear description.

## Author

Developed by **CYBERBADFIT**.

If you found this project useful, consider giving the repository a star.
