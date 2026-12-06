#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MODULUS 2147483647LL
#define MULTIPLIER 48271LL
#define MAX_ROLLS 400
#define MAX_HISTORY 48
#define MIN_SIDES 2
#define MAX_SIDES 100
#define MAX_DICE 20
#define MAX_LEVELS 10
#define MAX_SEED 1000000000LL
#define TOKEN_COUNT 8
#define TOKEN_SIZE 64
#define LINE_SIZE 1024

typedef struct {
    int id;
    int faces[MAX_DICE];
    int face_count;
    long long total;
} Roll;

typedef struct {
    char kind[16];
    int ref;
    int sides;
    int dice;
    int levels;
    long long rng;
    int next_id;
    int count;
} Snapshot;

typedef struct {
    int sides;
    int dice;
    int levels;
    long long seed;
    long long rng;
    Roll rolls[MAX_ROLLS];
    int roll_count;
    int next_id;
    Snapshot history[MAX_HISTORY];
    int history_count;
    bool inited;
} State;

typedef struct {
    char items[TOKEN_COUNT][TOKEN_SIZE];
    int count;
} TokenList;

char *trim_text(char *text);
int tokenize(const char *line, TokenList *out);
bool parse_integer(const char *token, long long *value);
bool in_range(long long value, long long low, long long high);
bool parse_args(const TokenList *tokens, int wanted, long long *values);
const char *config_error(long long sides, long long dice, long long levels);

long long next_rng(State *state);
State make_store(int sides, int dice, int levels, long long seed);
Roll *add_roll(State *state, const int *faces, int face_count);
Roll *find_roll(State *state, long long roll_id);
bool is_full(const State *state);
void apply_config(State *state, int sides, int dice, int levels);

void roll_faces(State *state, int count, int *faces);
void cmd_init(State *state, const long long *values, bool ok);
void cmd_config(State *state, const long long *values, bool ok);
void cmd_drop(State *state, const TokenList *tokens);

void push_history(State *state, const char *kind, int ref);
bool undo(State *state, Snapshot *out);

void join_faces(const Roll *roll, char *out, size_t cap);
void cmd_query(State *state, const TokenList *tokens);
void cmd_list(State *state, const TokenList *tokens);

void cmd_rank(State *state, const TokenList *tokens);

void cmd_stats(const State *state);
void cmd_state(const State *state);

void dispatch(State *state, const TokenList *tokens);

#endif
