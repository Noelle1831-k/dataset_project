#ifndef P338_COMMON_H
#define P338_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TOKENS 12
#define TOKEN_LEN 64
#define MAX_STAFF 64
#define MAX_MENU 64
#define MAX_EVENTS 1000
#define EVENT_LEN 512

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_DUPLICATE,
               ST_NO_INIT, ST_RANGE, ST_SYNTAX, ST_POLICY } StatusCode;

typedef struct { char items[MAX_TOKENS][TOKEN_LEN]; int n; } Tokens;
typedef struct { char key[16]; char val[48]; } Pair;
typedef struct { Pair items[MAX_TOKENS]; int n; } Pairs;

typedef struct { char id[16]; int64_t skill, wage; } Staff;
typedef struct { char id[16]; int64_t price, cost, quality, sold, revenue, food_cost; } MenuItem;
typedef struct {
    Staff staff[MAX_STAFF]; int staff_n;
    MenuItem menu[MAX_MENU]; int menu_n;
} Registry;
typedef struct {
    char events[MAX_EVENTS][EVENT_LEN]; int n;
    int64_t base_budget, base_seats; bool active;
} Journal;
typedef struct {
    bool initialized;
    int64_t budget, seats, reputation, tick, revenue, cost, served, turned;
    Registry reg;
    Journal jr;
} Game;
typedef struct { char ids[MAX_MENU][16]; int64_t vals[MAX_MENU]; int n; } Ranking;

const char *st_code(StatusCode status);
StatusCode lex_tokenize(const char *line, Tokens *out);
StatusCode lex_slice(const Tokens *src, int start, Tokens *out);
StatusCode lex_parse_pairs(const Tokens *tokens, Pairs *out);
StatusCode lex_only_keys(const Pairs *pairs, const char **allowed, int count);
const char *lex_value(const Pairs *pairs, const char *key);
StatusCode lex_parse_i64(const char *text, int64_t *out);
StatusCode lex_bounded(const Pairs *pairs, const char *key, int64_t low, int64_t high, int64_t *out);
void lex_upper(char *text);

Game dom_make_game(int64_t budget, int64_t seats, bool initialized);
void dom_reset(Game *game, int64_t budget, int64_t seats);
int64_t dom_clamp_rep(int64_t value);
StatusCode dom_make_staff(Staff *out, const char *id, int64_t skill, int64_t wage);
StatusCode dom_make_menu(MenuItem *out, const char *id, int64_t price, int64_t cost, int64_t quality);

void reg_reset(Registry *reg);
int reg_find_staff(const Registry *reg, const char *id);
int reg_find_menu(const Registry *reg, const char *id);
StatusCode reg_add_staff(Registry *reg, const char *id, int64_t skill, int64_t wage);
StatusCode reg_add_menu(Registry *reg, const char *id, int64_t price, int64_t cost, int64_t quality);
StatusCode reg_remove_staff(Registry *reg, const char *id);
StatusCode reg_remove_menu(Registry *reg, const char *id);
int64_t reg_wages(const Registry *reg);
int64_t reg_skill_total(const Registry *reg);

void jrn_start(Journal *journal, int64_t budget, int64_t seats);
StatusCode jrn_record(Journal *journal, const Tokens *tokens);
StatusCode jrn_rollback(Journal *journal, int64_t count, int64_t *remaining);
StatusCode jrn_baseline(const Journal *journal, int64_t *budget, int64_t *seats);

StatusCode ops_handle(Game *game, const Tokens *tokens, bool record, char *out, size_t cap);
StatusCode ops_rollback(Game *game, const Tokens *args, char *out, size_t cap);

StatusCode srch_value(const MenuItem *item, const char *key, int64_t *out);
StatusCode srch_top(const Registry *reg, const char *key, int limit, Ranking *out);
StatusCode srch_filter_menu(const Registry *reg, int64_t low, int64_t high, char ids[][16], int *count);
StatusCode srch_filter_staff(const Registry *reg, int64_t low, int64_t high, char ids[][16], int *count);

int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
StatusCode met_summary(const Game *game, char *out, size_t cap);
StatusCode met_top(const Game *game, const char *key, int limit, char *out, size_t cap);
StatusCode met_filter(const Game *game, const char *kind, int64_t low, int64_t high, char *out, size_t cap);

#endif
