#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMPLOYEES 64
#define MAX_SKUS 64
#define MAX_HISTORY 128
#define MAX_NAME 24
#define MAX_SKU 12
#define TOKEN_MAX 12
#define BUF_MAX 32768
#define INT_LIMIT 1000000000000000LL
#define SALARY_CAP 10000000LL
#define PRICE_CAP 100000000LL
#define QTY_CAP 100000LL
#define STEP_CAP 1000LL

typedef long long ll;

typedef struct {
    int id;
    char name[32];
    ll skill;
    ll salary;
} Employee;

typedef struct {
    char sku[16];
    ll qty;
    ll price;
    ll basis;
} SkuRec;

typedef struct {
    bool initialized;
    ll cash;
    ll capacity;
    ll tick;
    ll marketing;
    ll profit;
    ll revenue;
    Employee employees[MAX_EMPLOYEES];
    int emp_count;
    SkuRec skus[MAX_SKUS];
    int sku_count;
} State;

typedef struct {
    State snaps[MAX_HISTORY];
    int count;
} History;

typedef struct {
    char *items[TOKEN_MAX];
    int count;
} Tokens;

typedef struct {
    char text[BUF_MAX];
    size_t len;
} Buffer;

extern char g_error[24];

int fail(const char *code);
void buf_init(Buffer *buf);
void buf_add(Buffer *buf, const char *fmt, ...);
void parse_tokens(char *line, Tokens *toks);
int need(const Tokens *toks, int count);
int parse_int(const char *tok, ll *out);
int arg_int(const Tokens *toks, int index, ll *out);
int in_range(ll value, ll lo, ll hi);
int arg_range(const Tokens *toks, int index, ll lo, ll hi, ll *out);
int get_word(const Tokens *toks, int index, int upper, char *dst, size_t cap);

void state_reset(State *state, ll cash, ll capacity);
ll state_level(const State *state);
ll state_stock_total(const State *state);
ll state_basis_total(const State *state);
ll state_payroll(const State *state);
int state_find_emp(const State *state, int emp_id);
int state_find_sku(const State *state, const char *key);
int state_emp_ids(const State *state, int ids[], int max);
int state_sku_order(const State *state, int order[], int max);

int hire(State *state, const Tokens *toks, Buffer *out);
int fire(State *state, const Tokens *toks, Buffer *out);
int payraise(State *state, const Tokens *toks, Buffer *out);
int buy(State *state, const Tokens *toks, Buffer *out);
int price(State *state, const Tokens *toks, Buffer *out);
int sell(State *state, const Tokens *toks, Buffer *out);
int market(State *state, const Tokens *toks, Buffer *out);
int step(State *state, const Tokens *toks, Buffer *out);

void history_clear(History *history);
void history_push(History *history, const State *state);
int history_pop(History *history, State *out);
int history_depth(const History *history);
int undo(State *state, History *history, const Tokens *toks, Buffer *out);

int query(State *state, const Tokens *toks, Buffer *out);
int rank_top(State *state, const Tokens *toks, Buffer *out);

int state_line(State *state, const Tokens *toks, Buffer *out);
int stats_line(State *state, const Tokens *toks, Buffer *out);
void skill_profile(const State *state, ll *mean, ll *median, ll *low, ll *high, ll *stars);

int dispatch(State *state, History *history, const Tokens *toks, Buffer *out, int *quit);

#endif
