#ifndef SECUREPORT_COMMON_H
#define SECUREPORT_COMMON_H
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
#define LEX_TOKEN_CAP 128
#define DOM_IDENT_CAP 40
#define DOM_PEER_CAP 72
#define DOM_ENUM_CAP 16

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char tok[LEX_MAX_TOKENS][LEX_TOKEN_CAP];
    int count;
} LexLine;

typedef struct {
    char ident[DOM_IDENT_CAP];
    int64_t port;
    char proto[DOM_ENUM_CAP];
    char peer[DOM_PEER_CAP];
    char tier[DOM_ENUM_CAP];
    int64_t risk;
    bool active;
} DomEntry;

typedef struct {
    DomEntry *items;
    size_t count;
    size_t capacity;
} Registry;

typedef struct {
    DomEntry *rows;
    size_t count;
    char action[DOM_ENUM_CAP];
} JState;

typedef struct {
    JState *states;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    Registry *reg;
    Journal *journal;
} OperationEngine;

typedef struct {
    int64_t count;
    int64_t blocked;
    int64_t mean;
    int64_t median;
    int64_t min;
    int64_t max;
    int64_t p90;
} MetReport;

bool lex_split(const char *line, LexLine *out);
void lex_upper(char *text);
int64_t lex_parse_int(const char *text, int64_t low, int64_t high, bool *ok);
bool lex_parse_rollback(const LexLine *args, int64_t *out);
bool lex_parse_limit(const LexLine *args, int64_t *out, bool *has_value);

bool dom_make_entry(const char *ident, int64_t port, const char *proto,
                    const char *peer, const char *tier, int64_t risk, DomEntry *out);
bool dom_update_entry(DomEntry *entry, const char *field, const char *raw);
bool dom_valid_field(const char *field);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
DomEntry *reg_get(Registry *reg, const char *ident);
bool reg_contains(const Registry *reg, const char *ident);
bool reg_add(Registry *reg, const DomEntry *entry);
bool reg_remove(Registry *reg, const char *ident);
DomEntry *reg_all(const Registry *reg, size_t *count);
DomEntry *reg_active(const Registry *reg, size_t *count);
bool reg_snapshot(const Registry *reg, DomEntry **rows, size_t *count);
void reg_restore(Registry *reg, const DomEntry *rows, size_t count);
void reg_counters(const Registry *reg, int64_t *active, int64_t *blocked);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, const char *action, const Registry *reg);
bool jrn_rollback(Journal *journal, Registry *reg, int64_t steps, int64_t *applied);
size_t jrn_depth(const Journal *journal);

bool srch_filter(DomEntry *rows, size_t count, const char *field,
                 const char *op, const char *value, size_t *matched);
size_t srch_leaderboard(DomEntry *rows, size_t count, int64_t limit);

MetReport met_calculate(const DomEntry *rows, size_t count);
void met_print_report(const DomEntry *rows, size_t count);

void ops_init(OperationEngine *engine, Registry *reg, Journal *journal);
void ops_handle(OperationEngine *engine, const char *command, const LexLine *args);
void ops_format_entry(const DomEntry *entry, char *buffer, size_t cap);

#endif
