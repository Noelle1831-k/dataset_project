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

#define LX_MAX_KEY 16
#define LX_MAX_VAL 24
#define LX_MAX_TOKENS 12
#define LX_TOKEN_MAX 64
#define LX_MAX_PAIRS 12

#define DOM_CAPACITY 64
#define DOM_QTY_MIN 1
#define DOM_QTY_MAX 999
#define DOM_VALUE_MIN 1
#define DOM_VALUE_MAX 100000
#define DOM_EXPIRES_MAX 1000000
#define DOM_CLOCK_MAX 1000000
#define DOM_ID_MAX 24

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_DUP_ID,
    ST_NOT_FOUND,
    ST_CAPACITY,
    ST_NO_HISTORY,
    ST_EMPTY,
    ST_UNKNOWN_CMD,
    ST_INTERNAL
} StatusCode;

const char *st_name(StatusCode code);

typedef struct {
    char key[LX_MAX_KEY + 1];
    char value[LX_MAX_VAL + 1];
} Pair;

typedef struct {
    Pair items[LX_MAX_PAIRS];
    int count;
} PairList;

StatusCode lex_tokenize(const char *line, char tokens[][LX_TOKEN_MAX], int *count);
StatusCode lex_pairs(char tokens[][LX_TOKEN_MAX], int count, PairList *out);
const char *lex_get(const PairList *list, const char *key);
bool lex_has(const PairList *list, const char *key);
StatusCode lex_int(const char *raw, int64_t low, int64_t high, int64_t *out);
StatusCode lex_id(const char *raw, char *out);
StatusCode lex_enum(const char *raw, const char *const *allowed, int n, int *out);

typedef struct {
    char id[DOM_ID_MAX + 1];
    char category[16];
    int64_t qty;
    int64_t value;
    int64_t expires;
    int64_t seq;
} Item;

typedef struct {
    bool has_qty;
    bool has_value;
    bool has_expires;
    int64_t qty;
    int64_t value;
    int64_t expires;
} ItemPatch;

extern const char *const DOM_CATEGORIES[6];
extern const char *const DOM_STATUSES[2];
extern const char *const DOM_SORT_KEYS[3];

const char *dom_status(const Item *item, int64_t clock);
int64_t dom_total(const Item *item);
StatusCode dom_format(const Item *item, int64_t clock, char *out, size_t cap);
StatusCode dom_build(const PairList *pairs, int64_t seq, Item *out);
StatusCode dom_patch(const PairList *pairs, ItemPatch *out);

typedef struct {
    Item items[DOM_CAPACITY];
    int count;
    int64_t sequence;
} Registry;

void reg_init(Registry *reg);
int reg_size(const Registry *reg);
Item *reg_find(Registry *reg, const char *id);
bool reg_remove(Registry *reg, const char *id);
StatusCode reg_insert(Registry *reg, const Item *item);
int reg_ordered(const Registry *reg, Item *out);
int64_t reg_total_units(const Registry *reg);
int64_t reg_total_worth(const Registry *reg);
int64_t reg_expired(const Registry *reg, int64_t clock);

typedef enum {
    JRN_CREATE = 0,
    JRN_UPDATE,
    JRN_REMOVE
} JournalKind;

typedef struct {
    JournalKind kind;
    Item snapshot;
} JournalEntry;

typedef struct {
    JournalEntry entries[DOM_CAPACITY];
    int count;
} Journal;

void jrn_init(Journal *journal);
void jrn_create(Journal *journal, const Item *item);
void jrn_update(Journal *journal, const Item *before);
void jrn_remove(Journal *journal, const Item *item);
StatusCode jrn_revert(Journal *journal, Registry *reg, int64_t count, int64_t *applied);

typedef struct {
    Registry registry;
    Journal journal;
    int64_t clock;
} Engine;

void ops_init(Engine *eng);
StatusCode ops_register(Engine *eng, const PairList *pairs, char *out, size_t cap);
StatusCode ops_update(Engine *eng, const PairList *pairs, char *out, size_t cap);
StatusCode ops_remove(Engine *eng, const PairList *pairs, char *out, size_t cap);
StatusCode ops_tick(Engine *eng, const PairList *pairs, char *out, size_t cap);
StatusCode ops_rollback(Engine *eng, const PairList *pairs, char *out, size_t cap);

StatusCode srch_filter(const Registry *reg, const PairList *pairs, int64_t clock,
                       Item *out, int cap, int *count);
typedef struct {
    int64_t score;
    char id[DOM_ID_MAX + 1];
} RankEntry;
StatusCode srch_leaderboard(const Registry *reg, const PairList *pairs,
                            RankEntry *out, int cap, int *shown, int64_t *rank);

typedef struct {
    int64_t count;
    int64_t qty;
    int64_t value;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t expired;
    int64_t active;
} Summary;

int64_t met_percentile(const int64_t *values, int count, int64_t step);
int64_t met_median(const int64_t *values, int count);
StatusCode met_summarize(const Item *items, int count, int64_t clock, Summary *out);
StatusCode met_format(const Summary *summary, char *out, size_t cap);

#endif
