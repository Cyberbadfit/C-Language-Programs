#include "auth.h"

#include "storage.h"
#include "ui.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { uint32_t state[8]; uint64_t bits; unsigned char block[64]; size_t used; } Sha256;
static const uint32_t sha_k[64] = { 0x428a2f98U,0x71374491U,0xb5c0fbcfU,0xe9b5dba5U,0x3956c25bU,0x59f111f1U,0x923f82a4U,0xab1c5ed5U,0xd807aa98U,0x12835b01U,0x243185beU,0x550c7dc3U,0x72be5d74U,0x80deb1feU,0x9bdc06a7U,0xc19bf174U,0xe49b69c1U,0xefbe4786U,0x0fc19dc6U,0x240ca1ccU,0x2de92c6fU,0x4a7484aaU,0x5cb0a9dcU,0x76f988daU,0x983e5152U,0xa831c66dU,0xb00327c8U,0xbf597fc7U,0xc6e00bf3U,0xd5a79147U,0x06ca6351U,0x14292967U,0x27b70a85U,0x2e1b2138U,0x4d2c6dfcU,0x53380d13U,0x650a7354U,0x766a0abbU,0x81c2c92eU,0x92722c85U,0xa2bfe8a1U,0xa81a664bU,0xc24b8b70U,0xc76c51a3U,0xd192e819U,0xd6990624U,0xf40e3585U,0x106aa070U,0x19a4c116U,0x1e376c08U,0x2748774cU,0x34b0bcb5U,0x391c0cb3U,0x4ed8aa4aU,0x5b9cca4fU,0x682e6ff3U,0x748f82eeU,0x78a5636fU,0x84c87814U,0x8cc70208U,0x90befffaU,0xa4506cebU,0xbef9a3f7U,0xc67178f2U };
static uint32_t rotr(uint32_t x, unsigned int n) { return (x >> n) | (x << (32U - n)); }
static void sha_block(Sha256 *ctx, const unsigned char block[64]) {
    uint32_t w[64], a,b,c,d,e,f,g,h,t1,t2; size_t i;
    for (i=0U;i<16U;++i) w[i]=((uint32_t)block[i*4U]<<24)|((uint32_t)block[i*4U+1U]<<16)|((uint32_t)block[i*4U+2U]<<8)|block[i*4U+3U];
    for (i=16U;i<64U;++i) { uint32_t s0=rotr(w[i-15U],7U)^rotr(w[i-15U],18U)^(w[i-15U]>>3U); uint32_t s1=rotr(w[i-2U],17U)^rotr(w[i-2U],19U)^(w[i-2U]>>10U); w[i]=w[i-16U]+s0+w[i-7U]+s1; }
    a=ctx->state[0];b=ctx->state[1];c=ctx->state[2];d=ctx->state[3];e=ctx->state[4];f=ctx->state[5];g=ctx->state[6];h=ctx->state[7];
    for (i=0U;i<64U;++i) { uint32_t s1=rotr(e,6U)^rotr(e,11U)^rotr(e,25U); uint32_t ch=(e&f)^((~e)&g); t1=h+s1+ch+sha_k[i]+w[i]; uint32_t s0=rotr(a,2U)^rotr(a,13U)^rotr(a,22U); uint32_t maj=(a&b)^(a&c)^(b&c); t2=s0+maj; h=g;g=f;f=e;e=d+t1;d=c;c=b;b=a;a=t1+t2; }
    ctx->state[0]+=a;ctx->state[1]+=b;ctx->state[2]+=c;ctx->state[3]+=d;ctx->state[4]+=e;ctx->state[5]+=f;ctx->state[6]+=g;ctx->state[7]+=h;
}
static void sha_init(Sha256 *ctx) { static const uint32_t initial[8]={0x6a09e667U,0xbb67ae85U,0x3c6ef372U,0xa54ff53aU,0x510e527fU,0x9b05688cU,0x1f83d9abU,0x5be0cd19U}; (void)memcpy(ctx->state,initial,sizeof initial);ctx->bits=0U;ctx->used=0U; }
static void sha_update(Sha256 *ctx, const unsigned char *data, size_t size) { size_t take; while(size>0U) { take=64U-ctx->used; if(take>size)take=size; (void)memcpy(ctx->block+ctx->used,data,take);ctx->used+=take;data+=take;size-=take;if(ctx->used==64U){sha_block(ctx,ctx->block);ctx->bits+=512U;ctx->used=0U;}} }
static void sha_final(Sha256 *ctx, unsigned char out[32]) { uint64_t bits=ctx->bits+(uint64_t)ctx->used*8U; size_t i; ctx->block[ctx->used++]=0x80U; if(ctx->used>56U){while(ctx->used<64U)ctx->block[ctx->used++]=0U;sha_block(ctx,ctx->block);ctx->used=0U;} while(ctx->used<56U)ctx->block[ctx->used++]=0U;for(i=0U;i<8U;++i)ctx->block[63U-i]=(unsigned char)(bits>>(i*8U));sha_block(ctx,ctx->block);for(i=0U;i<8U;++i){out[i*4U]=(unsigned char)(ctx->state[i]>>24);out[i*4U+1U]=(unsigned char)(ctx->state[i]>>16);out[i*4U+2U]=(unsigned char)(ctx->state[i]>>8);out[i*4U+3U]=(unsigned char)ctx->state[i];} }

void auth_hash_password(const char *password, char out[HASH_LEN]) { Sha256 ctx; unsigned char digest[32]; size_t i; static const char salt[]="CYBERBADFIT-BMS-C17:"; sha_init(&ctx);sha_update(&ctx,(const unsigned char *)salt,strlen(salt));sha_update(&ctx,(const unsigned char *)password,strlen(password));sha_final(&ctx,digest);for(i=0U;i<32U;++i)(void)snprintf(out+i*2U,3U,"%02x",digest[i]);out[64]='\0'; }
bool auth_verify_password(const char *password, const char *hash) { char candidate[HASH_LEN]; size_t i; unsigned char difference=0U;auth_hash_password(password,candidate);for(i=0U;i<HASH_LEN-1U;++i)difference|=(unsigned char)(candidate[i]^hash[i]);return difference==0U; }

bool auth_seed_admin(void) {
    Branch *branches=NULL; Customer *customers=NULL; Employee *employees=NULL; Account *accounts=NULL;
    Transaction transaction; Loan loan; Card card; size_t count=0U; Branch branch;
    if(!storage_read_all(STORE_BRANCH,(void **)&branches,&count))return false;
    if(count==0U){(void)memset(&branch,0,sizeof branch);branch.id=1U;branch.active=true;(void)snprintf(branch.name,sizeof branch.name,"Central Office");(void)snprintf(branch.city,sizeof branch.city,"Mumbai");(void)snprintf(branch.ifsc,sizeof branch.ifsc,"CBFT0000001");(void)snprintf(branch.address,sizeof branch.address,"Cyberbadfit Bank, Central Office");if(!storage_append(STORE_BRANCH,&branch)){free(branches);return false;}}
    free(branches);
    if(!storage_read_all(STORE_CUSTOMER,(void **)&customers,&count)) return false;
    if(count==0U) {
        Customer customer;
        (void)memset(&customer,0,sizeof customer); customer.id=1001U; customer.kyc_verified=true; customer.reward_points=250U;
        (void)snprintf(customer.username,sizeof customer.username,"demo"); (void)snprintf(customer.name,sizeof customer.name,"Aarav Sharma");
        (void)snprintf(customer.email,sizeof customer.email,"aarav.demo@cyberbadfit.bank"); (void)snprintf(customer.mobile,sizeof customer.mobile,"9876543210");
        (void)snprintf(customer.aadhaar,sizeof customer.aadhaar,"1234-5678-9012"); (void)snprintf(customer.pan,sizeof customer.pan,"ABCDE1234F");
        (void)snprintf(customer.address,sizeof customer.address,"Mumbai, Maharashtra"); (void)snprintf(customer.nominee,sizeof customer.nominee,"Priya Sharma");
        (void)snprintf(customer.photo_file,sizeof customer.photo_file,"aarav_profile.png"); auth_hash_password("Customer@123",customer.password_hash); auth_hash_password("blue",customer.security_answer_hash); bms_now(customer.created_at);
        if(!storage_append(STORE_CUSTOMER,&customer)){free(customers);return false;}
    }
    free(customers);
    if(!storage_read_all(STORE_EMPLOYEE,(void **)&employees,&count)) return false;
    if(count==0U) {
        Employee employee; (void)memset(&employee,0,sizeof employee); employee.id=2001U; employee.branch_id=1U; employee.active=true;
        (void)snprintf(employee.username,sizeof employee.username,"employee"); (void)snprintf(employee.name,sizeof employee.name,"Neha Verma"); (void)snprintf(employee.designation,sizeof employee.designation,"Relationship Manager"); auth_hash_password("Employee@123",employee.password_hash); bms_now(employee.created_at);
        if(!storage_append(STORE_EMPLOYEE,&employee)){free(employees);return false;}
    }
    free(employees);
    if(!storage_read_all(STORE_ACCOUNT,(void **)&accounts,&count)) return false;
    if(count==0U) {
        Account account; (void)memset(&account,0,sizeof account); account.number=10010001ULL; account.customer_id=1001U; account.branch_id=1U; account.type=ACCOUNT_SAVINGS; account.status=STATUS_ACTIVE; account.balance=25000.0; account.minimum_balance=1000.0; auth_hash_password("1234",account.transaction_pin_hash); bms_now(account.opened_at);
        if(!storage_append(STORE_ACCOUNT,&account)){free(accounts);return false;}
        (void)memset(&transaction,0,sizeof transaction); transaction.id=bms_id(); transaction.account_no=account.number; transaction.type=TX_DEPOSIT; transaction.amount=25000.0; transaction.balance_after=25000.0; (void)snprintf(transaction.reference,sizeof transaction.reference,"Demo account opening balance"); bms_now(transaction.timestamp); if(!storage_append(STORE_TRANSACTION,&transaction)){free(accounts);return false;}
        (void)memset(&loan,0,sizeof loan); loan.id=3001U; loan.customer_id=1001U; loan.account_no=account.number; loan.principal=150000.0; loan.annual_rate=10.5; loan.months=36U; loan.emi=4875.0; loan.outstanding=150000.0; loan.status=REQUEST_PENDING; bms_now(loan.applied_at); if(!storage_append(STORE_LOAN,&loan)){free(accounts);return false;}
        (void)memset(&card,0,sizeof card); card.number=5100000000001001ULL; card.account_no=account.number; card.active=true; (void)snprintf(card.expiry,sizeof card.expiry,"12/31"); auth_hash_password("1234",card.pin_hash); if(!storage_append(STORE_CARD,&card)){free(accounts);return false;}
    }
    free(accounts); return true;
}
static bool login_customer(Session *session) {
    Customer *items=NULL;size_t count=0U,i;char user[USER_LEN],pass[USER_LEN];ui_read_line("Username: ",user,sizeof user);ui_read_password("Password: ",pass,sizeof pass);
    if(!storage_read_all(STORE_CUSTOMER,(void **)&items,&count)) return false;
    for(i=0U;i<count;++i) if(strcmp(items[i].username,user)==0) {
        if(items[i].locked){ui_error("This customer profile is locked. Contact an administrator.");free(items);return false;}
        if(auth_verify_password(pass,items[i].password_hash)){items[i].failed_attempts=0U;(void)storage_replace_all(STORE_CUSTOMER,items,count);session->role=ROLE_CUSTOMER;session->id=items[i].id;(void)snprintf(session->name,sizeof session->name,"%s",items[i].name);free(items);return true;}
        items[i].failed_attempts++;if(items[i].failed_attempts>=MAX_LOGIN_ATTEMPTS)items[i].locked=true;(void)storage_replace_all(STORE_CUSTOMER,items,count);ui_error("Invalid credentials. The account locks after three attempts.");free(items);return false;
    }
    free(items);ui_error("Invalid credentials.");return false;
}
static bool login_employee(Session *session) {
    Employee *items=NULL;size_t count=0U,i;char user[USER_LEN],pass[USER_LEN];ui_read_line("Username: ",user,sizeof user);ui_read_password("Password: ",pass,sizeof pass);if(!storage_read_all(STORE_EMPLOYEE,(void **)&items,&count))return false;for(i=0U;i<count;++i)if(strcmp(items[i].username,user)==0){if(items[i].locked||!items[i].active){ui_error("Employee access is locked or inactive.");free(items);return false;}if(auth_verify_password(pass,items[i].password_hash)){items[i].failed_attempts=0U;(void)storage_replace_all(STORE_EMPLOYEE,items,count);session->role=ROLE_EMPLOYEE;session->id=items[i].id;(void)snprintf(session->name,sizeof session->name,"%s",items[i].name);free(items);return true;}items[i].failed_attempts++;if(items[i].failed_attempts>=MAX_LOGIN_ATTEMPTS)items[i].locked=true;(void)storage_replace_all(STORE_EMPLOYEE,items,count);ui_error("Invalid credentials.");free(items);return false;}free(items);ui_error("Invalid credentials.");return false;
}
bool auth_login(Role role, Session *session) {
    char user[USER_LEN],pass[USER_LEN],hash[HASH_LEN];if(session==NULL)return false;if(role==ROLE_CUSTOMER)return login_customer(session);if(role==ROLE_EMPLOYEE)return login_employee(session);ui_read_line("Administrator username: ",user,sizeof user);ui_read_password("Administrator password: ",pass,sizeof pass);auth_hash_password("Admin@123",hash);if(strcmp(user,"admin")==0&&auth_verify_password(pass,hash)){session->role=ROLE_ADMIN;session->id=1U;(void)snprintf(session->name,sizeof session->name,"System Administrator");return true;}ui_error("Invalid administrator credentials.");return false;
}
bool auth_change_customer_password(uint32_t customer_id) { Customer *items=NULL;size_t count=0U,i;char old[USER_LEN],fresh[USER_LEN],repeat[USER_LEN];if(!storage_read_all(STORE_CUSTOMER,(void **)&items,&count))return false;for(i=0U;i<count;++i)if(items[i].id==customer_id){ui_read_password("Current password: ",old,sizeof old);if(!auth_verify_password(old,items[i].password_hash)){ui_error("Current password does not match.");free(items);return false;}ui_read_password("New password (8+ characters): ",fresh,sizeof fresh);ui_read_password("Confirm new password: ",repeat,sizeof repeat);if(strlen(fresh)<8U||strcmp(fresh,repeat)!=0){ui_error("Passwords must match and contain at least eight characters.");free(items);return false;}auth_hash_password(fresh,items[i].password_hash);(void)storage_replace_all(STORE_CUSTOMER,items,count);free(items);return true;}free(items);return false; }
