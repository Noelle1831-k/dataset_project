#ifndef COMMON_H
#define COMMON_H

#include <ctype.h>
#include <inttypes.h>
#include <limits.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DOM_MAX_DATASETS 32
#define DOM_MAX_OBSERVATIONS 1000
#define DOM_MAX_VALUE 1000000000LL
#define DOM_TOP_K_MAX 64
#define DOM_ROLLBACK_MAX 1000
#define LEX_TOKENS_MAX 8
#define LEX_TOKEN_MAX 64

#define ERR_SYNTAX "ERR SYNTAX"
#define ERR_UNKNOWN "ERR UNKNOWN"
#define ERR_BAD_ARG "ERR BAD_ARG"
#define ERR_RANGE "ERR RANGE"
#define ERR_DUP_ID "ERR DUP_ID"
#define ERR_NO_ID "ERR NO_ID"
#define ERR_EMPTY "ERR EMPTY"
#define ERR_LIMIT "ERR LIMIT"

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char items[LEX_TOKENS_MAX][LEX_TOKEN_MAX];
    size_t count;
} LexLine;

typedef struct {
    int64_t *values;
    size_t count;
    size_t capacity;
} DomValues;

typedef struct {
    char ds_id[17];
    char label[25];
    int64_t *values;
    size_t count;
    size_t capacity;
    long long created;
} DomDataset;

typedef struct {
    DomDataset datasets[DOM_MAX_DATASETS];
    size_t count;
    long long observations;
    long long revision;
    long long next_seq;
} Registry;

typedef struct {
    DomDataset datasets[DOM_MAX_DATASETS];
    size_t count;
    long long observations;
    long long revision;
    long long next_seq;
} Snapshot;

typedef struct {
    Snapshot snapshot;
    char op[12];
    char ds_id[17];
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    size_t depth;
    size_t capacity;
    char last_op[12];
} Journal;

typedef struct {
    Registry *registry;
    Journal journal;
} Engine;

typedef struct {
    char **items;
    size_t count;
    size_t capacity;
} Reply;

typedef struct {
    int64_t value;
    long long count;
} Row;

typedef struct {
    long long inside;
    long long below;
    long long above;
} Scan;

typedef struct {
    long long n;
    long long distinct;
    long long sum;
    long long mean100;
    long long median100;
    long long mode;
    long long min;
    long long max;
} Stats;

size_t lex_tokenize(const char *line, LexLine *out);
StatusCode lex_int(const char *token, int64_t *out);
bool lex_id(const char *token);
bool lex_label(const char *token);

void dom_init(DomDataset *dataset);
void dom_free(DomDataset *dataset);
void dom_copy(DomDataset *dst, const DomDataset *src);
bool dom_push(DomDataset *dataset, int64_t value);
size_t dom_distinct(const DomDataset *dataset);
int64_t dom_trunc_div(int64_t num, int64_t den);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
size_t reg_size(const Registry *registry);
bool reg_has(const Registry *registry, const char *ds_id);
DomDataset *reg_find(Registry *registry, const char *ds_id);
DomDataset *reg_create(Registry *registry, const char *ds_id, const char *label);
bool reg_add_value(Registry *registry, DomDataset *dataset, int64_t value);
void reg_snapshot(const Registry *registry, Snapshot *snapshot);
void reg_restore(Registry *registry, const Snapshot *snapshot);
void reg_free_snapshot(Snapshot *snapshot);
void reg_mark_mutation(Registry *registry);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_record(Journal *journal, Snapshot *snapshot, const char *op,
                const char *ds_id);
size_t jrn_depth(const Journal *journal);
const char *jrn_last_op(const Journal *journal);
size_t jrn_undo(Journal *journal, Registry *registry, size_t count);

size_t srch_frequency(const DomDataset *dataset, Row *rows, size_t capacity);
size_t srch_leaderboard(const DomDataset *dataset, Row *rows, size_t capacity,
                        size_t limit);
Scan srch_range(const DomDataset *dataset, int64_t low, int64_t high);
void srch_extremes(const DomDataset *dataset, int64_t *smallest, int64_t *largest);

void reply_init(Reply *reply);
void reply_add(Reply *reply, const char *text);
void reply_addf(Reply *reply, const char *format, ...);
void reply_free(Reply *reply);

Stats met_compute(const DomDataset *dataset);
void met_render_register(Reply *reply, const char *ds_id, const char *label);
void met_render_add(Reply *reply, const char *ds_id, int64_t value, size_t total);
void met_render_freq(Reply *reply, const DomDataset *dataset, const Row *rows,
                     size_t row_count);
void met_render_leaderboard(Reply *reply, const DomDataset *dataset,
                            const Row *rows, size_t row_count, size_t limit);
void met_render_stats(Reply *reply, const DomDataset *dataset, const Stats *stats);
void met_render_filter(Reply *reply, const DomDataset *dataset, int64_t low,
                       int64_t high, const Scan *scan);
void met_render_inspect(Reply *reply, const DomDataset *dataset,
                        long long revision, size_t depth, const char *last_op);
void met_render_rollback(Reply *reply, size_t undone, long long revision);

void eng_init(Engine *engine, Registry *registry);
void eng_free(Engine *engine);
void ops_register(Engine *engine, const char *ds_id, const char *label,
                  Reply *reply);
void ops_add(Engine *engine, const char *ds_id, int64_t value, Reply *reply);
void ops_freq(Engine *engine, const char *ds_id, Reply *reply);
void ops_leaderboard(Engine *engine, const char *ds_id, size_t limit,
                     Reply *reply);
void ops_stats(Engine *engine, const char *ds_id, Reply *reply);
void ops_filter(Engine *engine, const char *ds_id, int64_t low, int64_t high,
                Reply *reply);
void ops_inspect(Engine *engine, const char *ds_id, Reply *reply);
void ops_rollback(Engine *engine, size_t count, Reply *reply);

#endif
