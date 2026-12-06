#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 12
#define MAX_NAME 72
#define MAX_FRAMES 4096
#define MAX_SESSIONS 32
#define MAX_UNDO 2048

typedef struct {
    int fid;
    int pid;
    char name[MAX_NAME];
    long long self_ms;
    long long cpu_ms;
    long long mem_kb;
    long long io_ops;
} Frame;

typedef struct {
    int kind;
    int fid;
    long long cpu;
    long long mem;
    long long io_ops;
    int count;
    Frame *copies;
} Action;

typedef struct {
    char sid[MAX_NAME];
    char name[MAX_NAME];
    Frame frames[MAX_FRAMES];
    int count;
    Action undo[MAX_UNDO];
    int undo_count;
} Session;

typedef struct {
    Session *sessions;
    int count;
    int cap;
} World;

typedef struct {
    char items[MAX_TOKENS][MAX_NAME];
    int count;
} TokenList;

typedef struct {
    long long value;
    int fid;
} RankRow;

typedef struct {
    int fid;
    long long value;
    int depth;
} HotSpot;

void tokens_split(const char *line, TokenList *out);
int line_is_blank(const char *line);
int parse_int_arg(const char *token, long long lo, long long hi, long long *value);
int parse_ident_arg(const char *token, char *out, int cap);
int parse_bounds(const char *lo_token, const char *hi_token, long long lo,
                 long long hi, long long *first, long long *second);

void store_init_frame(Frame *frame, int fid, int pid, const char *name, long long self_ms);
Session *store_new_session(World *world, const char *sid, const char *name);
Session *store_session(World *world, const char *sid);
int store_frame_count(const Session *session);
Frame *store_frame(Session *session, int fid);
const Frame *store_frame_const(const Session *session, int fid);
int store_ids(const Session *session, int *out, int cap);
int store_children(const Session *session, int pid, int *out, int cap);
int store_subtree(const Session *session, int fid, int *out, int cap);
int store_depth(const Session *session, int fid);
long long store_inclusive(const Session *session, int fid);
int store_metric(const Session *session, const Frame *frame, const char *metric,
                 long long *value);

void cmd_open(World *world, const TokenList *tokens);
void cmd_frame(World *world, const TokenList *tokens);
void cmd_rec(World *world, const TokenList *tokens);
void cmd_del(World *world, const TokenList *tokens);

void history_record_frame(Session *session, int fid);
void history_record_rec(Session *session, int fid, long long cpu, long long mem,
                        long long io_ops);
void history_record_del(Session *session, const Frame *copies, int count, int root);
void history_undo_last(Session *session, char *kind, int cap);
void cmd_undo(World *world, const TokenList *tokens);

int query_select(const Session *session, long long lo, long long hi, Frame *rows, int cap);
void query_format(const Frame *frame, char *out, int cap);
void cmd_list(World *world, const TokenList *tokens);

int ranking_rows(const Session *session, const char *metric, long long limit,
                 RankRow *rows, int cap);
void cmd_rank(World *world, const TokenList *tokens);

int analytics_values(const Session *session, long long *out, int cap);
long long analytics_median(const long long *values, int count);
HotSpot analytics_hot(const Session *session);
void cmd_stats(World *world, const TokenList *tokens);
void cmd_hot(World *world, const TokenList *tokens);

void dispatch(World *world, const TokenList *tokens);

#endif
