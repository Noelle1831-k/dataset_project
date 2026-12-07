#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DEPT_COUNT 4
#define MAX_TOKENS 8
#define MAX_TOKEN_LEN 32
#define MAX_LINES 12
#define LINE_LEN 192
#define TICK_BUDGET 4000
#define MAX_NETS 4000
#define HISTORY_LIMIT 64
#define MAX_MONEY 1000000000LL
#define MAX_INT 1000000000000000LL
#define LEVEL_STEP 100000
#define LEVEL_CAP 10
#define BASE_PRICE 10000

typedef long long ll;

typedef struct {
    int initialized;
    ll cash;
    ll base_rev;
    ll base_opex;
    ll price_bp;
    ll ticks;
    ll total_rev;
    ll total_opex;
    ll invested;
    ll levels[DEPT_COUNT];
    ll dept_invest[DEPT_COUNT];
    ll nets[MAX_NETS];
    int net_count;
    ll best;
    ll worst;
} State;

typedef struct {
    char label[16];
    State saved;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[HISTORY_LIMIT];
    int start;
    int count;
} History;

typedef struct {
    char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
    int count;
} Tokens;

typedef struct {
    char lines[MAX_LINES][LINE_LEN];
    int count;
} Lines;

typedef struct {
    const char *name;
    ll level;
    ll invested;
    ll score;
} RankRow;

int split_tokens(const char *line, Tokens *tokens);
int parse_ll(const char *text, ll *out);
int parse_nonneg(const char *text, ll *out);
void upper_copy(char *dst, const char *src, size_t cap);
void lines_reset(Lines *out);
void lines_push(Lines *out, const char *text);
int lines_is_error(const Lines *out);

const char *dept_name(int code);
int dept_code(const char *name);
void new_state(State *state);
ll level_for(ll amount);
void copy_state(State *dst, const State *src);

ll trunc_div(ll num, ll den);
ll tick_revenue(const State *state);
ll tick_opex(const State *state);
void do_init(const Tokens *tokens, State *state, Lines *out);
void do_step(const Tokens *tokens, State *state, Lines *out);
void do_invest(const Tokens *tokens, State *state, Lines *out);
void do_price(const Tokens *tokens, State *state, Lines *out);

void init_history(History *history);
void clear_history(History *history);
void record_action(History *history, const char *label, const State *saved);
int history_depth(const History *history);
void history_last(const History *history, char *out, size_t cap);
void undo_action(History *history, State *state, Lines *out);

void do_query(const Tokens *tokens, const State *state, const History *history, Lines *out);

ll dept_score(ll level, ll invested);
void rank_rows(const State *state, RankRow rows[DEPT_COUNT]);
void rank_lines(const State *state, Lines *out);

ll net_total(const State *state);
ll median_net(const State *state);
ll runway_ticks(const State *state);
void stats_lines(const State *state, Lines *out);
ll valuation_of(const State *state);
const char *grade_for(ll valuation);
void eval_lines(const State *state, Lines *out);

#endif
