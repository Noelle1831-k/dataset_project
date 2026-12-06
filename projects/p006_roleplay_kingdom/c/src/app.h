#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRUCTURES 256
#define HISTORY_LIMIT 512
#define MAX_TOKENS 16
#define TOKEN_MAX 128
#define OUT_MAX 32768
#define SID_MAX 32
#define KIND_MAX 6

typedef struct {
    char sid[SID_MAX + 1];
    char kind[KIND_MAX + 1];
    long long gold_cost;
    long long wood_cost;
    long long stone_cost;
    long long income;
    long long build_turn;
} Structure;

typedef struct {
    bool initialized;
    long long gold;
    long long food;
    long long wood;
    long long stone;
    long long turn;
    long long army;
    long long wins;
    long long territories;
    int count;
    Structure items[MAX_STRUCTURES];
} State;

typedef struct {
    long long gold;
    long long food;
    long long wood;
    long long stone;
    long long turn;
    long long army;
    long long wins;
    long long territories;
    int count;
    Structure rows[MAX_STRUCTURES];
} Frame;

typedef struct {
    Frame *frames;
    int count;
} History;

typedef struct {
    long long points;
    char sid[SID_MAX + 1];
    char kind[KIND_MAX + 1];
} RankRow;

bool is_blank(const char *line);
int tokenize(char *line, char tokens[][TOKEN_MAX], int max_tokens);
bool parse_integer(const char *text, long long *value);
const char *parse_int_code(const char *text, long long lo, long long hi, long long *value);
bool valid_id(const char *text);
bool valid_kind(const char *text);

void reset_state(State *state, long long gold, long long food, long long wood, long long stone);
int structure_count(const State *state);
long long total_cost(const Structure *structure);
Structure *find_structure(State *state, const char *sid);
const Structure *find_structure_const(const State *state, const char *sid);
bool has_structure(const State *state, const char *sid);
bool insert_structure(State *state, const Structure *structure);
bool at_capacity(const State *state);
long long prestige(const State *state);
void ordered_ids(const State *state, char ids[][SID_MAX + 1], int *count_out);

void do_init(State *state, char tokens[][TOKEN_MAX], int nargs, char *out);
void do_build(State *state, char tokens[][TOKEN_MAX], int nargs, char *out);
void do_recruit(State *state, char tokens[][TOKEN_MAX], int nargs, char *out);
void do_raid(State *state, char tokens[][TOKEN_MAX], int nargs, char *out);
void do_tick(State *state, char tokens[][TOKEN_MAX], int nargs, char *out);
void apply_income(State *state, const Structure *structure);

void capture_state(const State *state, Frame *frame);
void restore_state(State *state, const Frame *frame);
void history_clear(History *history);
void history_push(History *history, const State *state);
bool history_undo(History *history, State *state);
int history_depth(const History *history);

int select_structures(State *state, const char *kind, long long min_income,
                      Structure *rows_out);
long long income_total(const State *state, const char *kind);
void build_row(const Structure *structure, long long turn, char *out);
const char *parse_filter(char tokens[][TOKEN_MAX], int nargs, char *kind_out,
                         long long *floor_out);

long long structure_score(const Structure *structure, long long turn);
int rank_structures(const State *state, long long limit, RankRow *rows_out);
void render_ranking(const State *state, long long limit, char *out);
long long top_income(const State *state);

long long median_income(const long long *incomes, int count);
int collect_incomes(const State *state, long long *values_out);
void summarize_state(const State *state, char *out);

#endif
