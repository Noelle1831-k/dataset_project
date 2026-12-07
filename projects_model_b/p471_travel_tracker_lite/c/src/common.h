#ifndef TRAVEL_COMMON_H
#define TRAVEL_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MODE_PAST 0
#define MODE_PLANNED 1
#define SCORE_CAP 10000
#define SCORE_UNIT 25
#define DAYS_MIN 1
#define DAYS_MAX 45
#define BUDGET_MIN 0
#define BUDGET_MAX 60000
#define ID_MIN 3
#define ID_MAX 12
#define DEST_MIN 1
#define DEST_MAX 20
#define REG_MAX 512
#define JOURNAL_LIMIT 64
#define LEX_MAX_TOKENS 16
#define PAIR_MAX 10

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_CMD,
    ST_SYNTAX,
    ST_TYPE,
    ST_RANGE,
    ST_DUP,
    ST_POLICY
} StatusCode;

typedef struct {
    char id[16];
    char dest[24];
    int64_t days;
    int64_t budget;
    int64_t score;
    int mode;
} Trip;

typedef struct {
    Trip items[REG_MAX];
    int count;
} Registry;

typedef struct {
    char id[16];
    int present;
    Trip before;
} JournalEntry;

typedef struct {
    JournalEntry items[JOURNAL_LIMIT];
    int count;
} Journal;

typedef struct {
    const char *key;
    const char *val;
} Pair;

typedef struct {
    Pair items[PAIR_MAX];
    int count;
} Pairs;

typedef struct {
    bool has_mode;
    int mode;
    bool has_min_days;
    int64_t min_days;
    bool has_max_days;
    int64_t max_days;
    bool has_min_score;
    int64_t min_score;
} FilterSpec;

int lex_split(char *line, char **tokens, int cap);
const char *lex_command(char **tokens, int count, StatusCode *status);
StatusCode lex_pairs(char **tokens, int count, const char *const *allowed,
                     int allowed_count, Pairs *pairs);
const char *lex_find(const Pairs *pairs, const char *key);
StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_word(const char *text, size_t low, size_t high, char *out, size_t cap);
StatusCode lex_choice(const char *text, const char *const *choices, int count);

int64_t dom_score(int64_t budget, int64_t days);
StatusCode dom_build(const char *id, const char *dest, int64_t days, int64_t budget,
                     int mode, Trip *out);
int dom_mode(const char *text);

StatusCode reg_add(Registry *reg, const Trip *trip);
StatusCode reg_put(Registry *reg, const Trip *trip);
Trip *reg_find(Registry *reg, const char *id);
bool reg_remove(Registry *reg, const char *id);
int64_t reg_count_mode(const Registry *reg, int mode);
void reg_totals(const Registry *reg, int64_t *days, int64_t *budget);

StatusCode jrn_record(Journal *journal, const char *id, int present, const Trip *before);
StatusCode jrn_rollback(Journal *journal, int64_t count, Registry *reg);

StatusCode ops_register(Registry *reg, Journal *journal, const char *id, const char *dest,
                        int64_t days, int64_t budget, int mode, Trip *out);
StatusCode ops_update(Registry *reg, Journal *journal, const char *id, int64_t days,
                      int64_t budget, Trip *out);
StatusCode ops_remove(Registry *reg, Journal *journal, const char *id, Trip *out);
StatusCode ops_rollback(Registry *reg, Journal *journal, int64_t count);

bool srch_matches(const Trip *trip, const FilterSpec *spec);
int srch_select(const Registry *reg, const FilterSpec *spec, const char *sort_key,
                bool descending, int64_t limit, Trip *out, int cap);
int srch_leaderboard(const Registry *reg, int64_t top, Trip *out, int cap);

int64_t met_percentile(const int64_t *values, int count, int pct);
void met_summarize(const Registry *reg, int64_t *fields);
void met_render_report(const int64_t *fields, char *out, size_t cap);
void met_render_row(const Trip *trip, char *out, size_t cap);

const char *st_code(StatusCode status);
int run_stream(void);

#endif
