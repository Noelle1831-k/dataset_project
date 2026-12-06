#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID_LEN 16
#define MAX_ID_STORE 17
#define MAX_TOKENS 12
#define MAX_DIGITS 15
#define MAX_LEVELS 64
#define MAX_HINTS 3
#define MAX_UNDO 100
#define MAX_TOP 50
#define MAX_PUZZLE_LEN 60
#define MOD_SEQ 1000003LL
#define MOD_PROD 1000000007LL

typedef struct {
    char id[MAX_ID_STORE];
    char gen[8];
    char op[10];
    int a;
    int b;
    int n;
    long long seq[MAX_PUZZLE_LEN];
    long long answer;
    int solved;
    int attempts;
    int hints;
    long long score;
} Level;

typedef struct {
    int solved;
    int attempts;
    int hints;
    long long score;
} Snapshot;

typedef struct {
    char kind[8];
    char id[MAX_ID_STORE];
    int has_snap;
    Snapshot snap;
} HistoryEntry;

typedef struct {
    Level levels[MAX_LEVELS];
    int count;
    HistoryEntry history[MAX_UNDO];
    int depth;
} Store;

int tokenize(char *line, char **toks, int max_toks);
int parse_int(const char *tok, long long *out);
int parse_id_token(const char *tok, char *out);
int parse_rule_token(const char *tok, const char *const *allowed, int count, char *out);

void store_init(Store *st);
int store_count(const Store *st);
int store_find(const Store *st, const char *id);
Level *store_get(Store *st, const char *id);
Level *store_add(Store *st, const char *id);
void store_remove(Store *st, const char *id);
int store_ordered(Store *st, Level **out, int cap);
int store_solved(Store *st, Level **out, int cap);
long long store_score_sum(const Store *st);
int store_hint_sum(const Store *st);
int store_attempt_sum(const Store *st);
void build_sequence(Level *level);
void compute_answer(Level *level);

void cmd_create(Store *st, char **toks, int ntok);
void cmd_answer(Store *st, char **toks, int ntok);
void cmd_hint(Store *st, char **toks, int ntok);
void cmd_undo(Store *st, char **toks, int ntok);

void cmd_show(Store *st, char **toks, int ntok);
void cmd_list(Store *st, char **toks, int ntok);
void cmd_top(Store *st, char **toks, int ntok);
void cmd_stats(Store *st, char **toks, int ntok);
long long best_score(Store *st);

void history_push(Store *st, const char *kind, const char *id, const Snapshot *snap);
Snapshot snapshot_of(const Level *level);
void restore_level(Level *level, const Snapshot *snap);

void print_err(const char *code);
int run_stream(void);
int dispatch(Store *st, char **toks, int ntok);

#endif
