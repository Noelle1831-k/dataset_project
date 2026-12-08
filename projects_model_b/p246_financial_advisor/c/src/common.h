#ifndef COMMON_H
#define COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_CLIENTS 200
#define MAX_TOKENS 12
#define MAX_FIELDS 8
#define TOKEN_LEN 64
#define MAX_LINE 96
#define MAX_OUT 210
#define MAX_JOURNAL_CAP 1024

#define MAX_BUDGET INT64_C(1000000000000)
#define MAX_AMOUNT INT64_C(1000000000000)
#define MAX_ID_LEN 16
#define MAX_NAME_LEN 20

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUP,
    ST_PRODUCT,
    ST_POLICY,
    ST_BUDGET,
    ST_SYNTAX
} StatusCode;

enum { PROD_BOND = 0, PROD_CASH = 1, PROD_EQUITY = 2, PROD_FUND = 3 };
enum { RISK_LOW = 0, RISK_MID = 1, RISK_HIGH = 2 };

typedef struct {
    char key[32];
    char value[64];
} Field;

typedef struct {
    Field items[MAX_FIELDS];
    int count;
} FieldMap;

typedef struct {
    char cid[17];
    char name[21];
    int64_t budget;
    int risk;
    int64_t alloc[4];
} Client;

typedef struct {
    Client items[MAX_CLIENTS];
    int count;
} Registry;

typedef struct {
    Registry *entries;
    int count;
    int cap;
} Journal;

typedef struct {
    StatusCode status;
    char lines[MAX_OUT][MAX_LINE];
    int nlines;
} Result;

typedef struct {
    Registry reg;
    Journal journal;
} Advisor;

typedef struct {
    int has_risk;
    int risk;
    int has_min;
    int has_max;
    int64_t min_budget;
    int64_t max_budget;
    int has_product;
    int product;
    char sort[8];
    int has_limit;
    int limit;
} FilterSpec;

typedef struct {
    int count;
    int64_t mean;
    int64_t median;
    int64_t top;
} ScoreStats;

extern const char *const PRODUCT_CODES[4];
extern const int PRODUCT_RISK[4];
extern const int64_t PRODUCT_BPS[4];

StatusCode lex_split(char *line, char tokens[][TOKEN_LEN], int max_tokens, int *ntokens);
StatusCode lex_command(char tokens[][TOKEN_LEN], int ntokens, char *command, size_t size);
StatusCode lex_int(const char *raw, int64_t low, int64_t high, int64_t *value);
StatusCode lex_fields(char tokens[][TOKEN_LEN], int ntokens, const char *const *allowed,
                      int nallowed, FieldMap *fields);
const char *lex_get(const FieldMap *fields, const char *key);
int lex_has(const FieldMap *fields, const char *key);
StatusCode lex_require(const FieldMap *fields, const char *const *required, int nrequired);
StatusCode lex_ident(const char *raw, size_t max_len, int allow_dash);

StatusCode dom_build(const FieldMap *fields, Client *client);
int64_t dom_invested(const Client *client);
int64_t dom_free(const Client *client);
int64_t dom_gain(const Client *client);
int64_t dom_score(const Client *client);
int dom_risk_index(const char *name);
int dom_product_index(const char *name);
int dom_compatible(int client_risk, int product);

void reg_init(Registry *registry);
StatusCode reg_add(Registry *registry, const Client *client);
Client *reg_find(Registry *registry, const char *cid);
int reg_count(const Registry *registry);
void reg_snapshot(const Registry *registry, Registry *out);
void reg_restore(Registry *registry, const Registry *snapshot);
int reg_ordered(Registry *registry, Client **out, int max_clients);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
int jrn_record(Journal *journal, const Registry *registry);
int jrn_size(const Journal *journal);
int jrn_empty(const Journal *journal);
int jrn_rollback(Journal *journal, Registry *registry, int steps);

StatusCode ops_register(Advisor *advisor, const FieldMap *fields, Result *result);
StatusCode ops_advise(Advisor *advisor, const FieldMap *fields, Result *result);

int srch_match(const Client *client, const FilterSpec *spec);
int srch_filter(Registry *registry, const FilterSpec *spec, Client **out, int max_clients);
int srch_top(Registry *registry, int k, Client **out, int max_clients);

int64_t met_weighted_yield(const Client *client);
void met_stats(Client **clients, int count, ScoreStats *stats);
void met_client_line(const Client *client, char *buffer, size_t size);
void met_report(const Client *client, Result *result);
void met_stats_line(const ScoreStats *stats, char *buffer, size_t size);
const char *met_status_text(StatusCode status);

void res_init(Result *result);
void res_push(Result *result, const char *format, ...);

#endif
