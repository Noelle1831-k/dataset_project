#ifndef KINGDOM_COMMON_H
#define KINGDOM_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <stdarg.h>

#define MAX_LINE 400
#define MAX_TOKEN 48
#define MAX_ARGS 12
#define WORLD_COUNT 8
#define JOURNAL_LIMIT 200
#define INT_LIMIT 1000000000
#define RESOURCE_MAX 1000000

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_SYNTAX,
    ST_RANGE,
    ST_STATE,
    ST_CONFLICT,
    ST_NOT_FOUND,
    ST_RESOURCE,
    ST_EMPTY,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char key[MAX_TOKEN + 1];
    char val[MAX_TOKEN + 1];
} Arg;

typedef struct {
    int count;
    Arg items[MAX_ARGS];
} Args;

typedef struct {
    bool blank;
    char command[MAX_TOKEN + 1];
    Args args;
} ParsedLine;

typedef struct {
    char **items;
    int count;
    int cap;
} LineList;

void lines_init(LineList *list);
void lines_push(LineList *list, const char *text);
void lines_pushf(LineList *list, const char *fmt, ...);
void lines_free(LineList *list);
const char *status_name(StatusCode status);

StatusCode lex_parse_line(const char *line, ParsedLine *out);
StatusCode lex_parse_int(const char *text, int64_t *out);
StatusCode lex_parse_word(const char *text, char *out, size_t cap);
bool args_has(const Args *args, const char *key);
StatusCode args_int(const Args *args, const char *key, int64_t *out);
StatusCode args_int_opt(const Args *args, const char *key, int64_t fallback, int64_t *out);
StatusCode args_word(const Args *args, const char *key, char *out, size_t cap);
StatusCode args_only(const Args *args, const char *const *allowed, int count);

typedef struct {
    int64_t id;
    const char *name;
    int64_t defense;
    int64_t income;
    int64_t loot;
} Province;

typedef struct {
    int64_t gold;
    int64_t wood;
    int64_t food;
} Cost;

extern const Province WORLD[WORLD_COUNT];
const Province *dom_province(int64_t id);
bool dom_build_cost(const char *kind, Cost *out);
bool dom_unit_cost(const char *kind, Cost *out);
bool dom_unit_power(const char *kind, int64_t *out);
bool dom_is_develop_kind(const char *kind);
bool dom_is_sort_key(const char *kind);

typedef struct {
    bool inited;
    int64_t turn;
    int64_t gold;
    int64_t food;
    int64_t wood;
    int64_t pop;
    int64_t land;
    int64_t owned[WORLD_COUNT];
    int owned_count;
    int64_t farm;
    int64_t market;
    int64_t lumber;
    int64_t barracks;
    int64_t inf;
    int64_t arc;
    int64_t cav;
    int64_t wins;
    int64_t losses;
    int64_t marches;
    int64_t develops;
    int64_t steps;
    int64_t undos;
} State;

typedef struct {
    State state;
} Registry;

void dom_new_state(State *state, int64_t gold, int64_t food, int64_t wood,
                   int64_t pop, int64_t land);
int64_t dom_troops(const State *state);
int64_t dom_capacity(const State *state);
int64_t dom_score(const State *state);

void reg_start(Registry *reg, int64_t gold, int64_t food, int64_t wood,
               int64_t pop, int64_t land);
bool reg_initialized(const Registry *reg);
bool reg_owns(const Registry *reg, int64_t tid);
void reg_annex(Registry *reg, int64_t tid, int64_t extra_land);
int64_t reg_troops(const Registry *reg);
int64_t reg_capacity(const Registry *reg);
void reg_bump(Registry *reg, const char *counter);

typedef struct {
    char op[16];
    State snapshot;
} JournalEntry;

typedef struct {
    JournalEntry entries[JOURNAL_LIMIT];
    int head;
    int count;
} JournalLog;

void jrn_init(JournalLog *journal);
void jrn_record(JournalLog *journal, const char *op, const State *state);
bool jrn_rollback(JournalLog *journal, char *op, size_t cap, State *out);
int jrn_depth(const JournalLog *journal);

typedef struct {
    Registry *reg;
    JournalLog *journal;
} Engine;

StatusCode ops_init(Engine *engine, const Args *args, LineList *out);
StatusCode ops_develop(Engine *engine, const Args *args, LineList *out);
StatusCode ops_march(Engine *engine, const Args *args, LineList *out);
StatusCode ops_step(Engine *engine, const Args *args, LineList *out);
StatusCode ops_undo(Engine *engine, const Args *args, LineList *out);
void ops_tick(Engine *engine);

enum { OWNED_ANY = 0, OWNED_YES = 1, OWNED_NO = 2 };
enum { SORT_DEF = 0, SORT_INCOME = 1, SORT_LOOT = 2, SORT_ID = 3 };

typedef struct {
    int owned_mode;
    int64_t min_def;
    int sort_mode;
    int64_t top;
} FilterQuery;

StatusCode srch_parse(const Args *args, FilterQuery *query);
int srch_select(const State *state, const FilterQuery *query,
                const Province *rows[WORLD_COUNT]);
StatusCode srch_render(const State *state, const Args *args, LineList *out);

typedef struct {
    int64_t count;
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t outliers;
} DefenseStats;

int met_owned_rows(const State *state, const Province *rows[WORLD_COUNT]);
void met_stats(const Province *const *rows, int count, DefenseStats *stats);
int64_t met_top_income(const Province *const *rows, int count);
StatusCode met_report(const State *state, LineList *out);

#endif
