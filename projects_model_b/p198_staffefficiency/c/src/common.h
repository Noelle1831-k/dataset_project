#ifndef STAFFEFFICIENCY_COMMON_H
#define STAFFEFFICIENCY_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_TOKENS 32

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char ident[17];
    char role[8];
    int skill;
    int morale;
    int load;
} Employee;

typedef struct {
    char **items;
    size_t count;
    size_t capacity;
    bool overflow;
} TokenList;

typedef struct {
    Employee *items;
    size_t count;
    size_t capacity;
} Registry;

typedef struct {
    Employee *items;
    size_t count;
} Snapshot;

typedef struct {
    Snapshot *entries;
    size_t count;
    size_t capacity;
    size_t limit;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

typedef struct {
    char role[8];
    int64_t minimum;
    char order[8];
    int limit;
} SearchSpec;

void lex_init(TokenList *tokens);
void lex_free(TokenList *tokens);
int lex_split(const char *line, TokenList *tokens);
void lex_command(const TokenList *tokens, char output[32]);
bool lex_is_exit(const char *command);
bool lex_known_command(const char *command);
bool lex_parse_int(const char *token, int64_t low, int64_t high, int64_t *value);
bool lex_valid_id(const char *token);
bool lex_parse_kv(const char *token, char *key, size_t key_size,
                  char *value, size_t value_size);

bool dom_valid_role(const char *role);
int dom_clamp(int64_t value, int low, int high);
void dom_make_employee(Employee *employee, const char *ident,
                       const char *role, int skill);
int64_t dom_efficiency(const Employee *employee);
const char *dom_load_status(const Employee *employee);
const char *dom_band_for(int64_t efficiency);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
int reg_add(Registry *registry, const Employee *employee);
Employee *reg_find(Registry *registry, const char *ident);
size_t reg_count(const Registry *registry);
int reg_snapshot(const Registry *registry, Employee **out, size_t *count);
int reg_restore(Registry *registry, const Employee *saved, size_t count);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
int jrn_record(Journal *journal, const Registry *registry);
size_t jrn_depth(const Journal *journal);
int jrn_restore(Journal *journal, Registry *registry, int steps);

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal);
StatusCode ops_apply(OperationEngine *engine, const char *command,
                     const TokenList *args, FILE *out);

StatusCode srch_parse_filter(const TokenList *args, SearchSpec *spec,
                             const char **error);
void srch_filter(const Registry *registry, const TokenList *args, FILE *out);

void met_report(const Registry *registry, const TokenList *args, FILE *out);

#endif
