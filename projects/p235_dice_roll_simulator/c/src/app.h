#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROLLS 200
#define MAX_HISTORY 128
#define MAX_DICE 8
#define MAX_ACTIONS 2048
#define MAX_TOKEN 64
#define MAX_KIND 12
#define MAX_LABEL 8
#define MAX_DETAIL 40

typedef struct {
    int id;
    int dice[MAX_DICE];
    int ndice;
    int total;
    int score;
    char kind[MAX_KIND];
} Roll;

typedef struct {
    int seq;
    char label[MAX_LABEL];
    char detail[MAX_DETAIL];
} Action;

typedef struct {
    Roll rolls[MAX_ROLLS];
    int nrolls;
    int next_id;
    long long rng;
    int action_len;
    int action_seq;
    char label[MAX_LABEL];
    char detail[MAX_DETAIL];
} Snapshot;

typedef struct {
    bool ready;
    int dice;
    int sides;
    int seed;
    long long rng;
    Roll rolls[MAX_ROLLS];
    int nrolls;
    int next_id;
    Snapshot history[MAX_HISTORY];
    int nhistory;
    Action actions[MAX_ACTIONS];
    int nactions;
    int undos;
    int action_seq;
} State;

State *state_new(void);
void state_reset(State *st, int dice, int sides, int seed);
int next_value(State *st);
int find_roll(State *st, int rid);
void push_snapshot(State *st, const char *label, const char *detail);
void record_action(State *st, const char *label, const char *detail);

void out_clear(char *out, size_t cap);
void out_line(char *out, size_t cap, const char *fmt, ...);
char *trim_line(char *text);
int tokenize(char *line, char *toks[], int max_toks);
int parse_int(const char *tok, int *value);
int parse_range(const char *tok, int lo, int hi, int *value);

void cmd_init(State *st, char *toks[], int n, char *out, size_t cap);
void cmd_roll(State *st, char *toks[], int n, char *out, size_t cap);
void cmd_drop(State *st, char *toks[], int n, char *out, size_t cap);
void cmd_undo(State *st, char *toks[], int n, char *out, size_t cap);
void cmd_query(State *st, char *toks[], int n, char *out, size_t cap);
void cmd_rank(State *st, char *toks[], int n, char *out, size_t cap);
void cmd_stats(State *st, char *toks[], int n, char *out, size_t cap);

void score_roll(const int *dice, int n, int total, int sides, int *score, char *kind);
void sorted_faces(const int *dice, int n, int *arr);
int is_straight(const int *arr, int n);
int better(const Roll *a, const Roll *b);
void format_faces(const int *dice, int n, char *buf, size_t cap);

void dispatch(State *st, char *toks[], int n, char *out, size_t cap);

#endif
