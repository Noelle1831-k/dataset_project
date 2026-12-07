#ifndef BACKUP_COMMON_H
#define BACKUP_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

#define LEX_ID_MAX 24
#define LEX_TARGET_MAX 32
#define LEX_MAX_RAW 32
#define LEX_MAX_ARGS 16
#define LEX_ERR_MAX 16

#define DOM_SIZE_MAX ((int64_t)1000000)
#define DOM_RATIO_MAX ((int64_t)10000)
#define OPS_BUDGET_MAX ((int64_t)999999999)
#define SRCH_TOPK_MAX ((int64_t)100000000)

typedef struct {
    char verb[16];
    char *raw[LEX_MAX_RAW];
    int raw_count;
} Token;

typedef struct {
    const char *key;
    const char *value;
} ArgPair;

typedef struct {
    ArgPair pairs[LEX_MAX_ARGS];
    int count;
} ArgList;

typedef struct {
    char ident[LEX_ID_MAX + 1];
    char target[LEX_TARGET_MAX + 1];
    char mode[5];
    int64_t size;
    int64_t ratio;
} Archive;

typedef struct {
    Archive *items;
    size_t count;
} Snapshot;

typedef struct {
    Archive *items;
    size_t count;
    size_t capacity;
} Registry;

typedef struct {
    char op[12];
    Snapshot state;
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    char mode[5];
    int64_t min_size;
    int64_t max_size;
    int has_target;
    const char *target;
    char sort[6];
    char dir[5];
    int has_topk;
    int64_t topk;
} FilterCriteria;

typedef struct {
    int64_t count;
    int64_t total;
    int64_t units;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t max;
    int64_t min;
    int64_t outliers;
    int64_t full;
    int64_t incr;
} Metrics;

/* lexer */
int lex_tokenize(char *line, Token *token);
int lex_valid_id(const char *value);
int lex_valid_target(const char *value);
StatusCode lex_decode_int(const char *text, int64_t *out, char err[LEX_ERR_MAX]);
StatusCode lex_decode_bounded(const char *text, int64_t low, int64_t high,
                              int64_t *out, char err[LEX_ERR_MAX]);
StatusCode lex_split_args(const Token *token, ArgList *args, char err[LEX_ERR_MAX]);
StatusCode lex_check_keys(const ArgList *args, const char *const *allowed,
                          int allowed_count, char err[LEX_ERR_MAX]);
int lex_has(const ArgList *args, const char *key);
const char *lex_value(const ArgList *args, const char *key);
const char *lex_require(const ArgList *args, const char *key, char err[LEX_ERR_MAX]);

/* domain */
StatusCode dom_normalize_mode(const char *value, char out[5], char err[LEX_ERR_MAX]);
int64_t dom_default_ratio(const char *mode);
StatusCode dom_build(const char *ident, const char *target, const char *mode,
                     int64_t size, int has_ratio, int64_t ratio, Archive *out,
                     char err[LEX_ERR_MAX]);
int64_t dom_effective(const Archive *archive);
int64_t dom_restore_cost(const Archive *archive);
const char *dom_restore_status(int64_t cost, int has_budget, int64_t budget,
                               int64_t *remaining);

/* registry */
void reg_init(Registry *registry);
void reg_free(Registry *registry);
StatusCode reg_add(Registry *registry, const Archive *archive);
Archive *reg_find(Registry *registry, const char *ident);
int reg_remove(Registry *registry, const char *ident);
size_t reg_count(const Registry *registry);
int64_t reg_total_size(const Registry *registry);
int64_t reg_total_units(const Registry *registry);
void reg_snapshot(const Registry *registry, Snapshot *snapshot);
void reg_load(Registry *registry, const Snapshot *snapshot);
void reg_snapshot_free(Snapshot *snapshot);

/* journal */
void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_push(Journal *journal, const char *op, Snapshot *snapshot);
size_t jrn_depth(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps,
                        int64_t *depth_out, char err[LEX_ERR_MAX]);

/* operations */
StatusCode ops_register(Registry *registry, Journal *journal, const ArgList *args,
                        char out[], size_t cap, char err[LEX_ERR_MAX]);
StatusCode ops_update(Registry *registry, Journal *journal, const ArgList *args,
                      char out[], size_t cap, char err[LEX_ERR_MAX]);
StatusCode ops_remove(Registry *registry, Journal *journal, const ArgList *args,
                      char out[], size_t cap, char err[LEX_ERR_MAX]);
StatusCode ops_restore(Registry *registry, const ArgList *args,
                       char out[], size_t cap, char err[LEX_ERR_MAX]);
StatusCode ops_rollback(Registry *registry, Journal *journal, const ArgList *args,
                        char out[], size_t cap, char err[LEX_ERR_MAX]);

/* search */
StatusCode srch_parse_filter(const ArgList *args, FilterCriteria *criteria,
                             char err[LEX_ERR_MAX]);
size_t srch_select(const Archive *items, size_t count,
                   const FilterCriteria *criteria, Archive **out);

/* metrics */
void met_compute(const Archive *items, size_t count, Metrics *metrics);
void met_render_report(const Metrics *metrics, char out[], size_t cap);
void met_print_filter(Archive *rows, size_t count);

#endif
