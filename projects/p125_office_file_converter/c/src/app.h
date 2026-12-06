#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_JOBS 1024
#define MAX_HISTORY 8192
#define MAX_TOKENS 8
#define MAX_ID 24
#define MAX_LINE 1024

#define DEFAULT_PRIORITY 40
#define MAX_BYTES 1000000000LL
#define MAX_PAGES 10000LL

typedef struct {
    char id[32];
    char src[8];
    char dst[8];
    char status[8];
    long long bytes;
    long long pages;
    long long priority;
    long long cost;
    long long quality;
    int used;
} Job;

typedef struct {
    Job jobs[MAX_JOBS];
    int count;
} Store;

typedef struct {
    char cmd[8];
    char id[32];
    int has_snap;
    Job snap;
} Record;

typedef struct {
    Record records[MAX_HISTORY];
    int depth;
} History;

Store *store_create(void);
void store_destroy(Store *store);
Job *store_find(Store *store, const char *jid);
Job *store_must_get(Store *store, const char *jid, const char **err);
void store_put(Store *store, const Job *job);
int store_drop(Store *store, const char *jid);
bool store_snapshot(Store *store, const char *jid, Job *out);
void store_restore(Store *store, const char *jid, int present, const Job *snap);
long long store_total_bytes(const Store *store);
int store_pending(Store *store, Job *out, int cap);
int store_done(Store *store, Job *out, int cap);
int count_where(const Store *store, const char *status);

History *history_create(void);
void history_destroy(History *history);
int history_push(History *history, const char *cmd, const char *jid, int has_snap,
                 const Job *snap);
int undo(Store *store, History *history, const char **err);

void to_upper_copy(const char *text, char *out, size_t size);
int tokenize_line(char *text, char **tokens, int max_tokens);
int expect_args(int nargs, int want, const char **err);
bool is_int_token(const char *tok);
int parse_int_token(const char *tok, long long low, long long high, long long *out,
                    const char **err);
int validate_id(const char *tok, const char **err);
int parse_format(const char *tok, char *out, const char **err);
int resolve_conversion(const char *src_tok, const char *dst_tok, char *src_out,
                       char *dst_out, const char **err);
long long cost_of(const char *src, const char *dst, long long nbytes, long long pages);
long long quality_of(const char *dst, long long nbytes);

int cmd_add(Store *store, History *history, char **args, int nargs, const char **err);
int cmd_set(Store *store, History *history, char **args, int nargs, const char **err);
int cmd_run(Store *store, History *history, char **args, int nargs, const char **err);
int cmd_del(Store *store, History *history, char **args, int nargs, const char **err);

int cmd_list(Store *store, char **args, int nargs, const char **err);
int sort_by_id(const void *left, const void *right);

bool rank_less(const Job *a, const Job *b);
int top_pending(Store *store, long long limit, Job *out, int cap);
int cmd_rank(Store *store, char **args, int nargs, const char **err);

long long mean_of(long long total, long long count);
long long median_of(long long *values, int count);
int cmd_stats(Store *store, char **args, int nargs, const char **err);

#endif
