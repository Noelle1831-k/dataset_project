#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROJECTS 64
#define MAX_CLIPS 1024
#define MAX_HISTORY 4096
#define MAX_ID 25
#define TOKEN_COUNT 16
#define TOKEN_LEN 64

enum ActionKind {
    ACT_CREATE = 1,
    ACT_ADD = 2,
    ACT_MOVE = 3,
    ACT_UPDATE = 4,
    ACT_REMOVE = 5
};

typedef struct {
    char code[16];
} Err;

typedef struct {
    char id[MAX_ID];
    int rows;
    int cols;
    int active;
} Project;

typedef struct {
    char id[MAX_ID];
    char project_id[MAX_ID];
    int cell;
    long long duration_ms;
    long long speed_bp;
    int active;
} Clip;

typedef struct {
    int kind;
    char project_id[MAX_ID];
    char clip_id[MAX_ID];
    int has_prior;
    int prior_index;
    Clip prior;
} HistoryEntry;

typedef struct {
    Project projects[MAX_PROJECTS];
    int project_count;
    Clip clips[MAX_CLIPS];
    int clip_count;
    HistoryEntry history[MAX_HISTORY];
    int history_count;
} Store;

typedef struct {
    char words[TOKEN_COUNT][TOKEN_LEN];
    int count;
} TokenList;

void err_clear(Err *err);
int fail(Err *err, const char *code);
int tokenize_line(const char *line, TokenList *tokens);
int valid_id(const char *text);
int check_id(const char *text, Err *err);
int parse_integer(const char *text, int low, int high, int *out, Err *err);
int expect_argc(const TokenList *tokens, int expected, Err *err);

void copy_id(char *target, const char *source);
Project *find_project(Store *store, const char *pid);
int find_project_index(Store *store, const char *pid);
Clip *find_clip(Store *store, const char *cid);
int find_clip_index(Store *store, const char *cid);
Clip *cell_owner(Store *store, const char *pid, int cell);
int cell_count(const Project *project);
int add_project(Store *store, const char *pid, int rows, int cols);
int add_clip(Store *store, const char *pid, const char *cid,
             int cell, long long duration_ms, long long speed_bp);

int history_record(Store *store, int kind, const char *pid, const char *cid,
                   const Clip *prior, int prior_index, Err *err);
const char *history_undo(Store *store, Err *err);

int create_project(Store *store, const char *pid, int rows, int cols, Err *err);
int add_clip_command(Store *store, const char *pid, const char *cid,
                     int cell, long long duration_ms, long long speed_bp, Err *err);
int move_clip_command(Store *store, const char *cid, int cell, Err *err);
int update_clip_command(Store *store, const char *cid,
                        long long duration_ms, long long speed_bp, Err *err);
int remove_clip_command(Store *store, const char *cid, Err *err);

int query_report(Store *store, const char *pid, const char *field,
                 int low, int high, Err *err);
long long effective_ms(const Clip *clip);
int comes_before(const Clip *left, const Clip *right);
int rank_report(Store *store, const char *pid, int limit, Err *err);
long long median_value(long long *values, int count);
int stats_report(Store *store, const char *pid, Err *err);

int dispatch(Store *store, const char *line, Err *err);
int run_cli(void);

#endif
