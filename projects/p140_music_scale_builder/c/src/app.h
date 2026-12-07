#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SCALES 64
#define MAX_DEGREES 12
#define MAX_HISTORY 16
#define MAX_TOKENS 8
#define MAX_TOKEN 64
#define MAX_ID 16
#define INT_LIMIT 1000000
#define INT_CHARS 12

typedef struct {
    char id[MAX_ID + 1];
    int root;
    int lo;
    int hi;
    int ndeg;
    int deg[MAX_DEGREES];
} Scale;

typedef struct {
    Scale scales[MAX_SCALES];
    int nscales;
} State;

typedef struct {
    State snapshots[MAX_HISTORY];
    int count;
} History;

typedef struct {
    char tok[MAX_TOKENS][MAX_TOKEN + 1];
    int ntok;
} Tokens;

int io_tokenize(const char *line, Tokens *out);
int parse_int_token(const char *text, int *value);
int valid_id(const char *text);
void out_err(const char *code);
const char *cli_id(const Tokens *t, int index, const char **err);
int cli_int(const Tokens *t, int index, const char **err);
int cli_ranged(const Tokens *t, int index, int low, int high, const char **err);

void state_init(State *st);
Scale *store_find(State *st, const char *id);
void store_insert(State *st, const Scale *scale);
int scale_span(const Scale *s);
void sort_degrees(Scale *s);

void mut_create(State *st, History *hist, const Tokens *t);
void mut_add(State *st, History *hist, const Tokens *t);
void mut_set(State *st, History *hist, const Tokens *t);
void mut_delete(State *st, History *hist, const Tokens *t);
void mut_range(State *st, History *hist, const Tokens *t);

void history_push(State *st, History *hist);
int history_undo(State *st, History *hist);
void cmd_undo(State *st, History *hist, const Tokens *t);

void query_show(State *st, const Tokens *t);
void query_list(State *st, const Tokens *t);

int rank_before(const Scale *a, const Scale *b);
void rank_top(State *st, const Tokens *t);

void analytics_stats(State *st, const Tokens *t);

void dispatch(State *st, History *hist, const Tokens *t, const char *command);

#endif
