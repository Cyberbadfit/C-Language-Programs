#ifndef BMS_AUTH_H
#define BMS_AUTH_H

#include "common.h"

typedef struct { Role role; uint32_t id; char name[NAME_LEN]; } Session;

void auth_hash_password(const char *password, char out[HASH_LEN]);
bool auth_verify_password(const char *password, const char *hash);
bool auth_seed_admin(void);
bool auth_login(Role role, Session *session);
bool auth_change_customer_password(uint32_t customer_id);

#endif
