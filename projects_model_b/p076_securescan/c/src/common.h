#ifndef SECURESCAN_COMMON_H
#define SECURESCAN_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_TOKENS 16
#define LEX_TOKEN_MAX 64
#define REG_CAP 2048
#define JRN_CAP 4096

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_DUP,
    ST_POLICY,
    ST_RANGE,
    ST_UNKNOWN,
    ST_BAD_ID,
    ST_BAD_TARGET,
    ST_BAD_RISK,
    ST_BAD_CATEGORY,
    ST_BAD_SIZE,
    ST_BAD_STATUS,
    ST_BAD_FIELD,
    ST_BAD_OP,
    ST_BAD_K
} StatusCode;

typedef enum {
    CAT_MALWARE = 0,
    CAT_RANSOMWARE = 1,
    CAT_PUP = 2,
    CAT_INTEGRITY = 3,
    CAT_SUSPICIOUS = 4
} CategoryCode;

typedef enum {
    SC_OPEN = 0,
    SC_QUARANTINED = 1,
    SC_IGNORED = 2,
    SC_CLEARED = 3
} ScanStatus;

typedef enum {
    JRN_REGISTER = 0,
    JRN_UPDATE = 1,
    JRN_REMOVE = 2
} JournalKind;

typedef struct {
    char id[17];
    char target[25];
    int64_t risk;
    int category;
    int64_t size_kb;
    int status;
} Entity;

typedef struct {
    Entity items[REG_CAP];
    int count;
    int open_count;
    int quarantined_count;
    int critical_count;
} Registry;

typedef struct {
    int kind;
    char scan_id[17];
    int64_t prev_risk;
    int prev_status;
    Entity snapshot;
} JournalEntry;

typedef struct {
    JournalEntry entries[JRN_CAP];
    int depth;
} Journal;

int lex_tokenize(const char *line, char tokens[][LEX_TOKEN_MAX], int cap);
int lex_valid_id(const char *token);
int lex_valid_target(const char *token);
int lex_parse_int(const char *token, int64_t low, int64_t high,
                  int64_t *value);
int lex_split_kv(const char *token, char *key, size_t key_cap,
                 char *value, size_t value_cap);
int lex_split_predicate(const char *token, char *field, size_t field_cap,
                        char *op, size_t op_cap, char *value,
                        size_t value_cap);

int dom_weight(int category);
int dom_category_from_name(const char *name);
const char *dom_category_name(int category);
int dom_status_from_name(const char *name);
const char *dom_status_name(int status);
int64_t dom_threat(int64_t risk, int category);
const char *dom_severity(int64_t risk);
int dom_auto_quarantine(const Entity *entity);
Entity dom_new_entity(const char *id, const char *target, int64_t risk,
                      int category, int64_t size_kb, int status);
void dom_clone(Entity *dst, const Entity *src);

void reg_init(Registry *reg);
int reg_index(const Registry *reg, const char *scan_id);
const Entity *reg_at(const Registry *reg, int index);
int reg_add(Registry *reg, const Entity *entity);
int reg_replace(Registry *reg, int index, const Entity *entity);
int reg_remove(Registry *reg, const char *scan_id, Entity *out);
int reg_count(const Registry *reg);

void jrn_init(Journal *jrn);
void jrn_record_register(Journal *jrn, const char *scan_id);
void jrn_record_update(Journal *jrn, const char *scan_id, int64_t prev_risk,
                       int prev_status);
void jrn_record_remove(Journal *jrn, const Entity *entity);
int64_t jrn_depth(const Journal *jrn);
void jrn_rollback(Journal *jrn, Registry *reg, int64_t count,
                  int64_t *restored);

StatusCode ops_register(Registry *reg, Journal *jrn,
                        char tokens[][LEX_TOKEN_MAX], int n,
                        char *out, size_t cap);
StatusCode ops_update(Registry *reg, Journal *jrn,
                      char tokens[][LEX_TOKEN_MAX], int n,
                      char *out, size_t cap);
StatusCode ops_remove(Registry *reg, Journal *jrn,
                      char tokens[][LEX_TOKEN_MAX], int n,
                      char *out, size_t cap);
StatusCode ops_rollback(Registry *reg, Journal *jrn,
                        char tokens[][LEX_TOKEN_MAX], int n,
                        char *out, size_t cap);

StatusCode srch_filter(const Registry *reg,
                       char tokens[][LEX_TOKEN_MAX], int n, FILE *out);
StatusCode srch_leaderboard(const Registry *reg,
                            char tokens[][LEX_TOKEN_MAX], int n,
                            FILE *out);
StatusCode met_report(const Registry *reg,
                      char tokens[][LEX_TOKEN_MAX], int n, FILE *out);

#endif
