#ifndef APP_H
#define APP_H

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MS 3600000
#define MAX_SCORE 1000
#define MAX_CLIPS_LIMIT 100
#define MAX_ID_LEN 16
#define STORE_CAPACITY 200
#define HISTORY_LIMIT 100
#define DEFAULT_TARGET_MS 60000
#define DEFAULT_MAX_CLIPS 10
#define DEFAULT_MIN_SCORE 0
#define LINE_MAX_LEN 512
#define MAX_TOKENS 16
#define OUT_CAP 256
#define OUT_LEN 200
#define ID_BUF_LEN 24

typedef struct {
    char id[ID_BUF_LEN];
    int start;
    int end;
    int score;
} Clip;

typedef struct {
    Clip clips[STORE_CAPACITY];
    int count;
    int target_ms;
    int max_clips;
    int min_score;
} Store;

typedef struct {
    Store *snaps[HISTORY_LIMIT];
    int len;
    int dropped;
} History;

typedef struct {
    char text[OUT_CAP][OUT_LEN];
    int count;
} Out;

typedef struct {
    int code;
    long long value;
} Parsed;

enum { PARSE_OK = 0, PARSE_TYPE = 1, PARSE_RANGE = 2 };

int is_space_char(char ch);
int tokenize_line(const char *line, char *work, char **tokens, int max_tokens);
bool is_digit_run(const char *tok);
bool parse_integer(const char *tok, long long *out_value);
bool valid_id(const char *tok);
Parsed classify_int(const char *tok, long long lo, long long hi);
const char *parse_code_label(int code);
void out_reset(Out *out);
void out_add(Out *out, const char *text);
void out_addf(Out *out, const char *format, ...);
bool word_equals(const char *word, const char *upper_target);

void store_init(Store *store);
int store_count(const Store *store);
bool store_has(const Store *store, const char *cid);
Clip *store_find(Store *store, const char *cid);
const Clip *store_find_const(const Store *store, const char *cid);
bool store_put(Store *store, const char *cid, int start, int end, int score);
bool store_drop(Store *store, const char *cid);
void store_set_config(Store *store, int target_ms, int max_clips, int min_score);
Store *store_snapshot(const Store *store);
void store_restore(Store *store, const Store *snap);

void history_init(History *hist);
int history_depth(const History *hist);
void history_push(Store *store, History *hist);
void history_free(History *hist);
void cmd_undo(Store *store, History *hist, char **tokens, int ntok, Out *out);

void cmd_config(Store *store, History *hist, char **tokens, int ntok, Out *out);
void cmd_add(Store *store, History *hist, char **tokens, int ntok, Out *out);
void cmd_update(Store *store, History *hist, char **tokens, int ntok, Out *out);
void cmd_del(Store *store, History *hist, char **tokens, int ntok, Out *out);

int cmp_id(const void *pa, const void *pb);
int clip_duration(const Clip *clip);
void cmd_list(const Store *store, char **tokens, int ntok, Out *out);

int cmp_rank(const void *pa, const void *pb);
bool overlaps(const Clip *a, const Clip *b);
int gather_eligible(const Store *store, Clip *pool);
void cmd_build(const Store *store, char **tokens, int ntok, Out *out);

int interval_pairs(const Clip *clips, int n);
int median_score(int *scores, int n);
void cmd_stats(const Store *store, char **tokens, int ntok, Out *out);

void dispatch(Store *store, History *hist, char **tokens, int ntok, Out *out);
int main(void);

#endif
