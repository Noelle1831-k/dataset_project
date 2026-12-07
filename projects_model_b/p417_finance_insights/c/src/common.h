#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TOKEN 64
#define MAX_TOKENS 8
#define MAX_ACCOUNTS 128
#define MAX_TXNS 1024
#define MAX_JOURNAL 2048
#define KIND_INCOME 0
#define KIND_EXPENSE 1

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_BAD_AMOUNT, ST_BAD_KIND,
    ST_NOT_FOUND, ST_EMPTY, ST_CAPACITY
} StatusCode;

typedef struct {
    char account_id[25];
    char name[25];
    int64_t income;
    int64_t expense;
    bool active;
} Account;

typedef struct {
    char txn_id[25];
    char account_id[25];
    int64_t amount;
    char category[25];
    int kind;
    bool active;
} Txn;

typedef struct {
    Account accounts[MAX_ACCOUNTS];
    Txn txns[MAX_TXNS];
    int slots;
    int txn_slots;
} Registry;

typedef struct {
    int action;
    char txn_id[25];
    Txn txn;
    int64_t old_amount;
    char old_category[25];
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} Engine;

typedef struct {
    char command[MAX_TOKEN];
    int argc;
    char args[MAX_TOKENS][MAX_TOKEN];
} Line;

bool lex_tokenize(const char *text, Line *line);
bool lex_parse_i64(const char *text, int64_t low, int64_t high, int64_t *value);
bool lex_ident(const char *text);
bool lex_label(const char *text);
bool lex_kind(const char *text, char out[16]);
bool lex_arity(const char *command, int argc);

StatusCode dom_build_account(const char *id, const char *name, Account *out);
StatusCode dom_build_txn(const char *id, const char *account, const char *amount,
                         const char *category, const char *kind, Txn *out);
int64_t dom_delta(const Txn *txn);

Account *reg_account(Registry *reg, const char *id);
Txn *reg_txn(Registry *reg, const char *id);
bool reg_add_account(Registry *reg, const Account *account);
bool reg_drop_account(Registry *reg, const char *id);
bool reg_add_txn(Registry *reg, const Txn *txn);
bool reg_remove_txn(Registry *reg, const char *id, Txn *removed);
bool reg_revise_txn(Registry *reg, const char *id, int64_t amount, const char *category);
int reg_txns_for(Registry *reg, const char *account_id, Txn *out, int capacity);
int reg_all_accounts(Registry *reg, Account *out, int capacity);

void jrn_record_account(Journal *journal, const char *id);
void jrn_record_txn(Journal *journal, const char *id);
void jrn_record_update(Journal *journal, const Txn *txn);
void jrn_record_remove(Journal *journal, const Txn *txn);
int jrn_rollback(Journal *journal, Registry *registry, int steps);

int srch_filter(const Txn *input, int count, int kind, int64_t low, int64_t high,
                Txn *out, int capacity);
int srch_rank(const Account *input, int count, int limit, Account *out, int capacity);
void srch_render_filter(const Txn *rows, int count);

int64_t met_median(const Txn *rows, int count);
void met_top_category(const Txn *rows, int count, char out[25]);
int64_t met_savings_bps(const Account *account);
void met_render_report(const Account *account, const Txn *rows, int count);
void met_render_rankings(const Account *accounts, int count);

void ops_dispatch(Engine *engine, const char *command, int argc, char **argv);
