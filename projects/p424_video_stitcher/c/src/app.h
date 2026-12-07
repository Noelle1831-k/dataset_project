#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CLIPS 1024
#define MAX_ID 17
#define MAX_FRAMES 64
#define OUT_SIZE 32768

typedef struct {
    char id[MAX_ID];
    char src[MAX_ID];
    int dur;
    int tier;
    int trans;
} Clip;

typedef struct {
    Clip clips[MAX_CLIPS];
    int count;
    char kind[16];
    char tag[MAX_ID];
} Frame;

typedef struct {
    Clip clips[MAX_CLIPS];
    int count;
    int version;
} Store;

typedef struct {
    Frame *frames;
    int count;
    int limit;
} History;

typedef struct {
    char id[MAX_ID];
    int value;
} RankRow;

/* parser.c */
int tokenize(char *line, char **tokens, int max);
int is_ident(const char *text);
int parse_uint(const char *text, long lo, long hi, int *out);
int parse_dur(const char *text, int *out);
int parse_tier(const char *text, int *out);
int parse_trans(const char *text, int *out);
const char *parse_record(char **fields, int nfields, Clip *out);
const char *parse_slice_args(char **args, int argc, int *start, int *count);
void set_err(char *out, const char *code);
void set_ok(char *out, const char *text);

/* store.c */
void store_init(Store *st);
int store_index(const Store *st, const char *cid);
int store_add(Store *st, const Clip *clip);
int store_remove(Store *st, const char *cid);
int store_move(Store *st, const char *cid, int pos);
int clip_base(const Clip *clip);
int overlap_of(const Clip *left, const Clip *right);
int cost_at(const Store *st, int pos);
int total_overlap(const Store *st);

/* mutations.c */
void cmd_add(Store *st, History *hist, char **args, int argc, char *out);
void cmd_import(Store *st, History *hist, char **args, int argc, char *out);
void cmd_set(Store *st, History *hist, char **args, int argc, char *out);
void cmd_del(Store *st, History *hist, char **args, int argc, char *out);
void cmd_move(Store *st, History *hist, char **args, int argc, char *out);

/* history.c */
int hist_init(History *hist, int limit);
void hist_push(History *hist, const Store *st, const char *kind, const char *tag);
void hist_undo(History *hist, Store *st, char *out);
int hist_depth(const History *hist);
void hist_clear(History *hist);
int replay_forward(Store *st, const char *kind, const char *tag, char *log, int logcap);
int trim_history(History *hist, int keep);

/* query.c */
int match_clip(const Clip *clip, const char *kind, int arg, const char *src);
void cmd_query(const Store *st, char **args, int argc, char *out);
void cmd_list(const Store *st, int start, int count, char *out);

/* ranking.c */
int rank_value(const Clip *clip, const char *key, int cost);
int rank_ascending(const char *key);
void cmd_rank(const Store *st, char **args, int argc, char *out);
void best_cost_id(const Store *st, char *out, int cap);

/* analytics.c */
void cmd_stats(const Store *st, char *out);
int lower_median(const Clip *clips, int count);
int format_report(const Store *st, char *out, int cap);

#endif
