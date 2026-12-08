#ifndef P266_COMMON_H
#define P266_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_PATTERNS 512
#define MAX_FIELDS 12
#define MAX_OUTPUT 256

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_SYNTAX,
    ST_RANGE, ST_ID, ST_EXISTS, ST_ROLLBACK
} StatusCode;

typedef struct {
    char key[24];
    char value[32];
} Field;

typedef struct {
    Field fields[MAX_FIELDS];
    int count;
} FieldSet;

typedef struct {
    char command[24];
    FieldSet args;
} ParsedLine;

typedef struct {
    char id[17];
    char motif[10];
    int64_t scale;
    int64_t rotation;
    int64_t opacity;
    char blend[12];
    int64_t tiles;
    int64_t rev;
    int64_t score;
} Pattern;

typedef struct {
    Pattern items[MAX_PATTERNS];
    int count;
} Registry;

typedef struct {
    Pattern *items;
    int count;
} Snapshot;

typedef struct {
    Snapshot *snaps;
    int count;
    int capacity;
} Journal;

typedef struct {
    int count;
    int limit;
    Pattern items[MAX_PATTERNS];
} Selection;

const char *st_name(StatusCode code);
int64_t dom_score(int64_t scale, int64_t rotation, int64_t opacity, int64_t tiles);
const char *dom_alert(int64_t score, int64_t opacity);
StatusCode dom_build(const FieldSet *fields, Pattern *out);
StatusCode dom_revise(const Pattern *current, const char *motif, int64_t scale,
                      int64_t rotation, int64_t opacity, const char *blend, int64_t tiles,
                      Pattern *out);

StatusCode lex_parse(const char *line, ParsedLine *out);
const char *lex_get(const FieldSet *fields, const char *key);
StatusCode lex_reject_unknown(const FieldSet *fields, const char *const allowed[], int count);
StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_id(const char *text, char out[17]);
StatusCode lex_choice(const char *text, const char *const choices[], int count, char out[16]);

void reg_init(Registry *reg);
Pattern *reg_find(Registry *reg, const char *id);
void reg_add(Registry *reg, const Pattern *pattern);
void reg_remove(Registry *reg, const char *id);
void reg_replace(Registry *reg, const Pattern *pattern);
int reg_all(Registry *reg, Pattern out[MAX_PATTERNS]);

void jrn_init(Journal *journal);
StatusCode jrn_capture(Journal *journal, const Registry *reg);
StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t steps);
int64_t jrn_remaining(const Journal *journal);
void jrn_free(Journal *journal);

StatusCode ops_define(Registry *reg, Journal *journal, const FieldSet *fields, char *out, size_t cap);
StatusCode ops_update(Registry *reg, Journal *journal, const FieldSet *fields, char *out, size_t cap);
StatusCode ops_remove(Registry *reg, Journal *journal, const FieldSet *fields, char *out, size_t cap);
StatusCode ops_rollback(Registry *reg, Journal *journal, const FieldSet *fields, char *out, size_t cap);

StatusCode srch_select(Registry *reg, const FieldSet *fields, Selection *out);
StatusCode srch_leaderboard(Registry *reg, const FieldSet *fields, Pattern out[MAX_PATTERNS], int *count);
int met_report(const Pattern *items, int count, char lines[3][MAX_OUTPUT]);
void met_item(const Pattern *pattern, char *out, size_t cap);

#endif
