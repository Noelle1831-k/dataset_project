#ifndef P083_COMMON_H
#define P083_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define REG_CAP 512
#define JRN_CAP 512
#define MAX_ARGS 12
#define MAX_LINES 128
#define LINE_CAP 256

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_BAD_SYNTAX, ST_NOT_FOUND, ST_EMPTY, ST_EXISTS } StatusCode;

typedef struct {
    char ident[33];
    char vault[25];
    char service[49];
    char secret[65];
    char grade[10];
    int64_t strength;
    int64_t version;
} Entry;

typedef struct {
    int64_t length, classes, unique, repeats, common, strength;
    char grade[10];
} Analysis;

typedef struct {
    int count;
    char keys[MAX_ARGS][32];
    char values[MAX_ARGS][128];
} Args;

typedef struct {
    int count;
    char text[MAX_LINES][LINE_CAP];
} Lines;

typedef struct {
    Entry entries[REG_CAP];
    int count;
    int64_t revision;
} Registry;

typedef struct {
    struct { int kind; Entry saved; } records[JRN_CAP];
    int count;
} Journal;

const char *status_code(StatusCode status);
bool lex_valid_id(const char *value);
bool lex_valid_vault(const char *value);
bool lex_valid_service(const char *value);
bool lex_valid_secret(const char *value);
bool lex_parse_bounded(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_tokenize(const char *line, char *command, Args *args);
const char *arg_get(const Args *args, const char *key);

const char *dom_grade_for(int64_t score);
bool dom_grade_valid(const char *value);
void dom_analyze(const char *secret, Analysis *out);
void dom_make_entry(Entry *out, const char *ident, const char *vault,
                    const char *service, const char *secret, int64_t version);

void reg_init(Registry *reg);
int reg_find(const Registry *reg, const char *ident);
bool reg_contains(const Registry *reg, const char *ident);
Entry *reg_get(Registry *reg, const char *ident);
void reg_add(Registry *reg, const Entry *entry);
void reg_drop(Registry *reg, const char *ident);
void reg_replace(Registry *reg, const Entry *entry);
void reg_restore(Registry *reg, const Entry *entry);
int64_t reg_bump(Registry *reg);

void jrn_init(Journal *jrn);
void jrn_note_register(Journal *jrn, const Entry *entry);
void jrn_note_update(Journal *jrn, const Entry *before);
void jrn_note_remove(Journal *jrn, const Entry *before);
int jrn_size(const Journal *jrn);
int jrn_rollback(Journal *jrn, Registry *reg, int64_t steps);

StatusCode ops_ensure_keys(const Args *args, const char *const *required, int required_n,
                           const char *const *optional, int optional_n);
StatusCode ops_register(Registry *reg, Journal *jrn, const Args *args, Lines *lines);
StatusCode ops_update(Registry *reg, Journal *jrn, const Args *args, Lines *lines);
StatusCode ops_remove(Registry *reg, Journal *jrn, const Args *args, Lines *lines);
StatusCode ops_analyze(const Registry *reg, const Args *args, Lines *lines);
StatusCode ops_rollback(Registry *reg, Journal *jrn, const Args *args, Lines *lines);

int srch_render_filter(const Registry *reg, const char *vault, int64_t minimum,
                       const char *grade, const char *order, int64_t limit, Lines *out);
int srch_top_entries(const Registry *reg, int64_t count, const Entry **out, int capacity);
int64_t met_percentile90(const int64_t *scores, int n);
void met_render_report(const Registry *reg, int64_t top, Lines *out);

#endif
