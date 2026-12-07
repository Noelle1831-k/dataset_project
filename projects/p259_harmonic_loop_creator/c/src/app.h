#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STEPS 64
#define MAX_HISTORY 64
#define ID_MAX 13
#define TOKEN_MAX 32
#define TOKEN_SLOTS 16
#define QUAL_MAX 8

typedef struct {
    char id[ID_MAX];
    int root;
    char quality[QUAL_MAX];
    int beats;
    int velocity;
} Step;

typedef struct {
    int bpm;
    int shift;
    Step steps[MAX_STEPS];
    int count;
} Snapshot;

typedef struct {
    int bpm;
    int shift;
    Step steps[MAX_STEPS];
    int count;
    Snapshot history[MAX_HISTORY];
    int hist_count;
} Store;

extern const char *ROOTS[12];
extern const char *QUAL_NAMES[9];
extern const int QUAL_IVS[9][4];
extern const int QUAL_LEN[9];

int split_tokens(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
int parse_int(const char *token, int low, int high, int *out);
int valid_id(const char *token);
int parse_root(const char *token, int *out);
int parse_quality(const char *token, char *out);
int quality_index(const char *name);
const char *note_name(int root, int shift);
int token_equals(const char *token, const char *word);
int is_blank_line(const char *line);

int store_index(Store *store, const char *step_id);
int store_full(Store *store);
int store_beats(Store *store);
Step *store_get(Store *store, const char *step_id);
void store_snapshot(Store *store, Snapshot *snap);
void store_restore(Store *store, Snapshot *snap);

void cmd_add(Store *store, char tokens[][TOKEN_MAX], int count);
void cmd_set(Store *store, char tokens[][TOKEN_MAX], int count);
void cmd_del(Store *store, char tokens[][TOKEN_MAX], int count);
void cmd_move(Store *store, char tokens[][TOKEN_MAX], int count);
void cmd_tempo(Store *store, char tokens[][TOKEN_MAX], int count);
void cmd_transpose(Store *store, char tokens[][TOKEN_MAX], int count);

void hist_push(Store *store);
int hist_depth(Store *store);
void cmd_undo(Store *store, char tokens[][TOKEN_MAX], int count);

void cmd_list(Store *store, char tokens[][TOKEN_MAX], int count);
void cmd_rank(Store *store, char tokens[][TOKEN_MAX], int count);
void cmd_stats(Store *store, char tokens[][TOKEN_MAX], int count);

void dispatch(Store *store, const char *line);

#endif
