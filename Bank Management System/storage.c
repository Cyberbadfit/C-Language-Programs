#include "storage.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { char magic[8]; uint32_t version; uint32_t files; } BackupHeader;
typedef struct { char name[32]; uint64_t bytes; } BackupEntry;

static const char *const file_names[] = { CUSTOMERS_FILE, ACCOUNTS_FILE, EMPLOYEES_FILE,
    TRANSACTIONS_FILE, LOANS_FILE, FD_FILE, CARDS_FILE, CHEQUES_FILE, LOGS_FILE, BRANCHES_FILE };

size_t storage_record_size(StoreType type) {
    switch (type) {
        case STORE_CUSTOMER: return sizeof(Customer); case STORE_ACCOUNT: return sizeof(Account);
        case STORE_EMPLOYEE: return sizeof(Employee); case STORE_TRANSACTION: return sizeof(Transaction);
        case STORE_LOAN: return sizeof(Loan); case STORE_FD: return sizeof(FixedDeposit);
        case STORE_CARD: return sizeof(Card); case STORE_CHEQUE: return sizeof(ChequeBook);
        case STORE_LOG: return sizeof(AuditLog); case STORE_BRANCH: return sizeof(Branch); default: return 0U;
    }
}
const char *storage_filename(StoreType type) { return type <= STORE_BRANCH ? file_names[type] : ""; }

bool storage_initialize(void) {
    size_t i; FILE *backup;
    for (i = 0U; i < sizeof file_names / sizeof file_names[0]; ++i) { FILE *file = fopen(file_names[i], "ab"); if (file == NULL) return false; (void)fclose(file); }
    backup = fopen(BACKUP_FILE, "ab"); if (backup == NULL) return false; (void)fclose(backup);
    return true;
}
bool storage_append(StoreType type, const void *record) {
    FILE *file; size_t size = storage_record_size(type); if (record == NULL || size == 0U) return false;
    file = fopen(storage_filename(type), "ab"); if (file == NULL) return false;
    if (fwrite(record, size, 1U, file) != 1U) { (void)fclose(file); return false; }
    return fclose(file) == 0;
}
bool storage_read_all(StoreType type, void **records, size_t *count) {
    FILE *file; long length; size_t size = storage_record_size(type), read_count;
    if (records == NULL || count == NULL || size == 0U) return false;
    *records = NULL; *count = 0U; file = fopen(storage_filename(type), "rb");
    if (file == NULL) return true;
    if (fseek(file, 0L, SEEK_END) != 0 || (length = ftell(file)) < 0L || fseek(file, 0L, SEEK_SET) != 0) { (void)fclose(file); return false; }
    if ((size_t)length % size != 0U) { (void)fclose(file); return false; }
    read_count = (size_t)length / size;
    if (read_count > 0U) { *records = calloc(read_count, size); if (*records == NULL) { (void)fclose(file); return false; } if (fread(*records, size, read_count, file) != read_count) { free(*records); *records = NULL; (void)fclose(file); return false; } }
    *count = read_count; return fclose(file) == 0;
}
bool storage_replace_all(StoreType type, const void *records, size_t count) {
    FILE *file; size_t size = storage_record_size(type); if (size == 0U || (count > 0U && records == NULL)) return false;
    file = fopen(storage_filename(type), "wb"); if (file == NULL) return false;
    if (count > 0U && fwrite(records, size, count, file) != count) { (void)fclose(file); return false; }
    return fclose(file) == 0;
}
void storage_audit(Role role, uint32_t actor_id, const char *action) {
    AuditLog log; (void)memset(&log, 0, sizeof log); log.id = bms_id(); log.actor_role = role; log.actor_id = actor_id;
    (void)snprintf(log.action, sizeof log.action, "%s", action == NULL ? "unspecified action" : action); bms_now(log.timestamp); (void)storage_append(STORE_LOG, &log);
}

bool storage_backup(void) {
    FILE *backup; BackupHeader header; size_t i;
    backup = fopen(BACKUP_FILE, "wb"); if (backup == NULL) return false;
    (void)memset(&header, 0, sizeof header); (void)memcpy(header.magic, "BMSBKUP", 7U); header.version = 1U; header.files = (uint32_t)(sizeof file_names / sizeof file_names[0]);
    if (fwrite(&header, sizeof header, 1U, backup) != 1U) { (void)fclose(backup); return false; }
    for (i = 0U; i < sizeof file_names / sizeof file_names[0]; ++i) {
        FILE *source = fopen(file_names[i], "rb"); BackupEntry entry; unsigned char buffer[4096]; size_t chunk; long length = 0L;
        (void)memset(&entry, 0, sizeof entry); (void)snprintf(entry.name, sizeof entry.name, "%s", file_names[i]);
        if (source != NULL) { if (fseek(source, 0L, SEEK_END) != 0 || (length = ftell(source)) < 0L || fseek(source, 0L, SEEK_SET) != 0) { (void)fclose(source); (void)fclose(backup); return false; } entry.bytes = (uint64_t)length; }
        if (fwrite(&entry, sizeof entry, 1U, backup) != 1U) { if (source != NULL) (void)fclose(source); (void)fclose(backup); return false; }
        if (source != NULL) { while ((chunk = fread(buffer, 1U, sizeof buffer, source)) > 0U) if (fwrite(buffer, 1U, chunk, backup) != chunk) { (void)fclose(source); (void)fclose(backup); return false; } (void)fclose(source); }
    }
    return fclose(backup) == 0;
}
bool storage_restore(void) {
    FILE *backup; BackupHeader header; uint32_t i;
    backup = fopen(BACKUP_FILE, "rb"); if (backup == NULL) return false;
    if (fread(&header, sizeof header, 1U, backup) != 1U || memcmp(header.magic, "BMSBKUP", 7U) != 0 || header.version != 1U || header.files != (uint32_t)(sizeof file_names / sizeof file_names[0])) { (void)fclose(backup); return false; }
    for (i = 0U; i < header.files; ++i) {
        BackupEntry entry; FILE *target; uint64_t remaining; unsigned char buffer[4096];
        if (fread(&entry, sizeof entry, 1U, backup) != 1U || i >= sizeof file_names / sizeof file_names[0] || strcmp(entry.name, file_names[i]) != 0) { (void)fclose(backup); return false; }
        target = fopen(file_names[i], "wb"); if (target == NULL) { (void)fclose(backup); return false; }
        remaining = entry.bytes;
        while (remaining > 0U) { size_t wanted = remaining > sizeof buffer ? sizeof buffer : (size_t)remaining; if (fread(buffer, 1U, wanted, backup) != wanted || fwrite(buffer, 1U, wanted, target) != wanted) { (void)fclose(target); (void)fclose(backup); return false; } remaining -= wanted; }
        (void)fclose(target);
    }
    return fclose(backup) == 0;
}
