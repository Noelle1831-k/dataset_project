#ifndef APP_H
#define APP_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_AMOUNT 1000000000000LL
#define MAX_ID 1000000000LL
#define MAX_DAY 31
#define MAX_CATEGORY 15
#define MAX_TXNS 512
#define MAX_BUDGETS 64
#define MAX_HISTORY 64
#define MAX_TOKENS 12
#define TOKEN_LEN 32
#define OUTPUT_CAP 131072

typedef struct {
    long long id;
    char kind[3];
    char cat[MAX_CATEGORY + 1];
    long long amount;
    int day;
} Txn;

typedef struct {
    char cat[MAX_CATEGORY + 1];
    long long limit;
} Budget;

typedef struct {
    Txn txns[MAX_TXNS];
    int txn_count;
    Budget budgets[MAX_BUDGETS];
    int budget_count;
} State;

typedef struct {
    State state;
} Frame;

typedef struct {
    Frame frames[MAX_HISTORY];
    int count;
} History;

typedef struct {
    State state;
    History history;
} App;

typedef struct {
    char cat[MAX_CATEGORY + 1];
    long long spent;
} CatSpend;

int tokenize_line(const char *line, char tokens[][TOKEN_LEN], int capacity);
int parse_ll(const char *token, long long low, long long high, long long *value);
int valid_category(const char *token);
int valid_kind(const char *token);

Txn *find_txn(State *state, long long id);
Budget *find_budget(State *state, const char *category);

void history_record(History *history, const State *state);
int history_undo(History *history, State *state);
int history_depth(const History *history);

void cmd_add(State *state, History *history, char args[][TOKEN_LEN], int argc,
             char *out, size_t cap);
void cmd_update(State *state, History *history, char args[][TOKEN_LEN], int argc,
                char *out, size_t cap);
void cmd_delete(State *state, History *history, char args[][TOKEN_LEN], int argc,
                char *out, size_t cap);
void cmd_budget(State *state, History *history, char args[][TOKEN_LEN], int argc,
                char *out, size_t cap);
void cmd_query(const State *state, char args[][TOKEN_LEN], int argc,
               char *out, size_t cap);

int collect_spends(const State *state, CatSpend items[], int capacity);
void sort_spends(CatSpend items[], int count);
long long basis_points(long long spent, long long limit);
const char *budget_status(long long spent, long long limit);
void build_report(const State *state, char *out, size_t cap);
#endif
