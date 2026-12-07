#ifndef ART_COMMON_H
#define ART_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define FIELD_MAX 24
#define ID_MAX 20
#define LABEL_MAX 16

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY,
    ST_CONFLICT, ST_STATE, ST_SYNTAX, ST_UNKNOWN
} StatusCode;

typedef struct {
    char key[20];
    char value[40];
} Field;

typedef struct {
    Field items[FIELD_MAX];
    size_t count;
} Fields;

typedef struct {
    bool ok;
    char command[32];
    Fields fields;
} Parsed;

typedef struct {
    char id[ID_MAX];
    char kind[LABEL_MAX];
    char status[LABEL_MAX];
    int64_t palette;
    int64_t complexity;
    int64_t score;
    int64_t rev;
} Asset;

typedef struct {
    char **items;
    size_t count;
    size_t capacity;
} StrList;

typedef struct {
    Asset *items;
    size_t count;
    size_t capacity;
    int64_t alerts;
} Registry;

typedef struct {
    bool existed;
    Asset prior;
} JournalSnap;

typedef struct {
    char id[ID_MAX];
    JournalSnap *snaps;
    size_t count;
    size_t capacity;
} JournalBucket;

typedef struct {
    JournalBucket *buckets;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

Parsed lex_parse_line(const char *line);
bool lex_decode_int(const char *raw, int64_t *value);
void lex_upper(const char *raw, char *out, size_t size);
bool lex_normalize_id(const char *raw, char *out, size_t size);
const char *lex_field(const Fields *fields, const char *key);
const char *lex_code_name(StatusCode code);

bool dom_is_kind(const char *value);
bool dom_is_status(const char *value);
bool dom_transition_ok(const char *from, const char *to);
StatusCode dom_build_asset(const char *id, const Fields *fields, Asset *out);
StatusCode dom_apply_update(const Asset *asset, const Fields *fields, Asset *out);
int64_t dom_alert_weight(const Asset *asset);

bool reg_init(Registry *registry);
void reg_free(Registry *registry);
StatusCode reg_add(Registry *registry, const Asset *asset);
Asset *reg_find(Registry *registry, const char *id);
void reg_put(Registry *registry, const Asset *asset);
bool reg_remove(Registry *registry, const char *id);
Asset *reg_all_sorted(const Registry *registry, size_t *count);

bool jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, const char *id, bool existed, const Asset *prior);
size_t jrn_depth(const Journal *journal, const char *id);
bool jrn_rollback(Journal *journal, const char *id, int64_t steps, Registry *registry);

void sl_init(StrList *list);
void sl_free(StrList *list);
bool sl_push(StrList *list, const char *text);

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal);
StatusCode ops_register(OperationEngine *engine, const Fields *fields, StrList *out);
StatusCode ops_update(OperationEngine *engine, const Fields *fields, StrList *out);
StatusCode ops_remove(OperationEngine *engine, const Fields *fields, StrList *out);
StatusCode ops_rollback(OperationEngine *engine, const Fields *fields, StrList *out);
StatusCode ops_inspect(OperationEngine *engine, const Fields *fields, Asset **result);

StatusCode srch_filter(const Registry *registry, const Fields *fields, StrList *out);
StatusCode srch_leaderboard(const Registry *registry, const Fields *fields, StrList *out);
int64_t met_floor_mean(const int64_t *values, size_t count);
int64_t met_median(const int64_t *values, size_t count);
void met_format_asset(const Asset *asset, char *out, size_t size);
void met_format_rank(int64_t rank, const Asset *asset, char *out, size_t size);
void met_report(const Registry *registry, char *out, size_t size);

#endif
