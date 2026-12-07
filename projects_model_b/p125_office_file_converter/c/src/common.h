#ifndef P125_COMMON_H
#define P125_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_RECORDS 1024
#define MAX_TOKENS 16
#define TOKEN_LEN 32
#define MAX_JOURNAL 50

typedef enum {
    ST_OK = 0, ST_BAD_SYNTAX, ST_BAD_ARG, ST_BAD_ID, ST_BAD_KIND,
    ST_BAD_FORMAT, ST_BAD_VALUE, ST_BAD_FIELD, ST_DUPLICATE,
    ST_NOT_FOUND, ST_EMPTY
} StatusCode;

typedef struct {
    char id[TOKEN_LEN], kind[TOKEN_LEN], src[TOKEN_LEN], dst[TOKEN_LEN], status[TOKEN_LEN];
    int64_t size, priority, score, attempts;
} Record;

typedef struct {
    Record items[MAX_RECORDS];
    int count;
} Registry;

typedef struct {
    Record *items;
    int count;
} Snapshot;

typedef struct {
    Snapshot entries[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    int has_kind, has_src, has_dst, has_status;
    int has_min_size, has_max_size, has_min_score;
    char kind[TOKEN_LEN], src[TOKEN_LEN], dst[TOKEN_LEN], status[TOKEN_LEN];
    char sort_key[TOKEN_LEN], order[TOKEN_LEN];
    int64_t min_size, max_size, min_score, top;
} Query;

const char *status_text(StatusCode code);

int lex_tokenize(const char *line, char tokens[][TOKEN_LEN], int max_tokens);
int lex_int(const char *token, int64_t low, int64_t high, int64_t *value);
int lex_id(const char *token, char *value);
int lex_word(const char *token, const char *const *allowed, int count, char *value);
int lex_split(const char *token, char *key, char *value);

int dom_kind_ok(const char *kind);
int dom_fmt_ok(const char *kind, const char *format);
int dom_all_fmt_ok(const char *format);
int dom_status_ok(const char *status);
int dom_profile_ok(const char *profile);
int64_t dom_score(const char *kind, int64_t size, const char *profile);
void dom_build(Record *record, const char *id, const char *kind, const char *src,
               const char *dst, int64_t size, int64_t priority);

void reg_init(Registry *registry);
int reg_add(Registry *registry, const Record *record);
Record *reg_find(Registry *registry, const char *id);
int reg_remove(Registry *registry, const char *id);
int reg_sorted(const Registry *registry, Record *output);
int64_t reg_status_count(const Registry *registry, const char *status);

Snapshot reg_snapshot(const Registry *registry);
void reg_restore(Registry *registry, const Snapshot *snapshot);
void snap_free(Snapshot *snapshot);

StatusCode ops_register(Registry *registry, char tokens[][TOKEN_LEN], int count, Record *output);
StatusCode ops_update(Registry *registry, char tokens[][TOKEN_LEN], int count,
                      char *id, int64_t *changes);
StatusCode ops_remove(Registry *registry, char tokens[][TOKEN_LEN], int count, char *id);
StatusCode ops_convert(Registry *registry, char tokens[][TOKEN_LEN], int count,
                       char *id, int64_t *score);

void jrn_init(Journal *journal);
void jrn_push(Journal *journal, Snapshot *snapshot);
int jrn_depth(const Journal *journal);
int jrn_rollback(Journal *journal, Registry *registry, int64_t steps);
void jrn_free(Journal *journal);

StatusCode srch_run(const Registry *registry, char tokens[][TOKEN_LEN], int count,
                    Record *selected, int *selected_count);

int64_t met_median(int64_t *values, int count);
int64_t met_percentile(int64_t *values, int count, int64_t percent);
void met_record(const Record *record, char *output, size_t capacity);
void met_report(const Registry *registry, int journal_depth, char *output, size_t capacity);
#endif
