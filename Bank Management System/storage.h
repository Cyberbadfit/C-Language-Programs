#ifndef BMS_STORAGE_H
#define BMS_STORAGE_H

#include "common.h"

typedef enum { STORE_CUSTOMER, STORE_ACCOUNT, STORE_EMPLOYEE, STORE_TRANSACTION,
               STORE_LOAN, STORE_FD, STORE_CARD, STORE_CHEQUE, STORE_LOG, STORE_BRANCH } StoreType;

bool storage_initialize(void);
size_t storage_record_size(StoreType type);
const char *storage_filename(StoreType type);
bool storage_append(StoreType type, const void *record);
bool storage_read_all(StoreType type, void **records, size_t *count);
bool storage_replace_all(StoreType type, const void *records, size_t count);
bool storage_backup(void);
bool storage_restore(void);
void storage_audit(Role role, uint32_t actor_id, const char *action);

#endif
