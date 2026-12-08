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

#define MAX_LINE_LEN 2048
#define MAX_ID_LEN 12
#define MAX_FIELDS 8
#define MAX_KEY_LEN 16
#define MAX_VALUE_LEN 64
#define MAX_VERB_LEN 16
#define MAX_ROLLBACK 1000
#define MAX_LINES 640
#define MODE_COUNT 5

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char key[MAX_KEY_LEN + 4];
    char value[MAX_VALUE_LEN];
} Field;

typedef struct {
    char verb[MAX_VERB_LEN + 1];
    Field fields[MAX_FIELDS];
    int field_count;
} Request;

typedef enum { FK_INT = 0, FK_ID, FK_MODE, FK_CHOICE } FieldKind;

typedef struct {
    const char *key;
    FieldKind kind;
    int64_t low;
    int64_t high;
    const char *options[6];
    int option_count;
    const char *code;
} FieldSpec;

typedef struct {
    FieldSpec specs[8];
    int count;
} Schema;

typedef struct {
    char key[MAX_KEY_LEN + 4];
    int is_num;
    int64_t num;
    char text[MAX_VALUE_LEN];
} ValueItem;

typedef struct {
    ValueItem items[MAX_FIELDS];
    int count;
} ValueSet;

typedef struct {
    char id[MAX_ID_LEN + 1];
    int mode;
    int64_t dist_m;
    int64_t dur_min;
    int64_t cost_cents;
} Route;

typedef struct {
    Route *routes;
    int count;
    int capacity;
} Snapshot;

typedef struct {
    char label[8];
    Snapshot snap;
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    int count;
    int capacity;
} Journal;

typedef struct {
    Route *routes;
    int count;
    int capacity;
    int64_t mode_counts[MODE_COUNT];
} Registry;

typedef struct {
    Registry registry;
    Journal journal;
} Engine;

typedef struct {
    char **rows;
    int count;
    int capacity;
} Lines;

int lex_tokenize(const char *line, Request *out, const char **err);
int lex_blank(const char *line);
int lex_decode_int(const char *raw, int64_t low, int64_t high, int64_t *out);
int lex_decode_id(const char *raw, char *out);
int lex_decode_request(const Request *req, const Schema *schema, const char *const *required,
                       int required_count, ValueSet *out, const char **err);
int val_has(const ValueSet *values, const char *key);
int64_t val_num(const ValueSet *values, const char *key);
const char *val_text(const ValueSet *values, const char *key);

const char *dom_mode_name(int mode);
int dom_mode_index(const char *name);
int64_t dom_efficiency(const Route *route);
int dom_invariant(const Route *route);
int dom_field_bounds(const char *field, int64_t *low, int64_t *high);
void dom_build(const ValueSet *values, Route *out);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
int reg_find_index(const Registry *reg, const char *rid);
Route *reg_find(Registry *reg, const char *rid);
int reg_add(Registry *reg, const Route *route);
int reg_update(Registry *reg, const char *rid, const char *field, int64_t value);
int reg_remove(Registry *reg, const char *rid);
int reg_ordered(const Registry *reg, Route **out, int *count);
void reg_totals(const Registry *reg, int64_t *dist, int64_t *dur, int64_t *cost);
int reg_snapshot(const Registry *reg, Snapshot *out);
void reg_restore(Registry *reg, const Snapshot *snap);
int64_t reg_mode_count(const Registry *reg, int mode);
void snap_free(Snapshot *snap);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
int jrn_record(Journal *journal, const char *label, const Snapshot *state);
int jrn_depth(const Journal *journal);
int jrn_undo(Journal *journal, int64_t n, Snapshot *out, const char **err, int64_t *actual);

void ops_init(Engine *engine);
void ops_free(Engine *engine);
int ops_is_mutation(const char *verb);
void ops_apply(Engine *engine, const Request *req, Lines *lines);
const Schema *ops_add_schema(void);
const Schema *ops_update_schema(void);
const Schema *ops_id_schema(void);
const Schema *ops_rollback_schema(void);
const Schema *ops_filter_schema(void);
const Schema *ops_rank_schema(void);

int srch_matches(const Route *route, const ValueSet *values);
int srch_less(const Route *left, const Route *right, const char *mode);
void srch_filter(const Registry *reg, const ValueSet *values, Lines *lines);
void srch_rank(const Registry *reg, const ValueSet *values, Lines *lines);

void met_route_line(const Route *route, char *buf, size_t size);
int64_t met_mean(const int64_t *scores, int count);
int64_t met_median(int64_t *scores, int count);
int64_t met_percentile(int64_t *scores, int count, int pct);
void met_report(const Registry *reg, Lines *lines);
void met_inspect(const Registry *reg, const char *rid, Lines *lines);

void lines_init(Lines *lines);
void lines_push(Lines *lines, const char *text);
void lines_free(Lines *lines);
int app_run(FILE *in, FILE *out);

#endif
