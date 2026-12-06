#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID_LEN 31
#define MAX_NAME_LEN 63
#define MAX_CATEGORY_LEN 31
#define ID_BUF 32
#define NAME_BUF 64
#define CAT_BUF 32
#define TOKEN_BUF 128
#define MAX_TOKENS 10
#define MAX_SKILLS 1024
#define MAX_HISTORY 1024
#define TOP_LIMIT 100
#define INT_LIMIT 1000000000000LL

typedef struct {
    char sid[ID_BUF];
    char name[NAME_BUF];
    char category[CAT_BUF];
    int difficulty;
    int target;
    long long total_reps;
    long long total_points;
    long long best;
    int log_count;
    int status;
} Skill;

typedef struct {
    int existed;
    Skill prev;
} Snapshot;

typedef struct {
    Skill skills[MAX_SKILLS];
    int count;
    Snapshot history[MAX_HISTORY];
    int hist_count;
} Store;

int tokenize_line(const char *line, char tokens[][TOKEN_BUF], int max_tokens);
int parse_int(const char *token, long long *out);
int is_ident(const char *token, int max_len);

void store_init(Store *store);
int store_count(const Store *store);
int store_find(const Store *store, const char *sid);
Skill *store_get(Store *store, const char *sid);
int store_add(Store *store, const Skill *skill);
int store_remove_at(Store *store, int idx);
void skill_init(Skill *skill, const char *sid, const char *name, const char *category, int difficulty, int target);
void skill_clone(Skill *dst, const Skill *src);
int progress_of(const Skill *skill);
int status_index(const char *token);
const char *skill_status_name(const Skill *skill);
int store_collect(Store *store, const char *category, Skill *pool[], int capacity);

void history_record(Store *store, int existed, const Skill *prev);
void history_undo(Store *store);

void do_add(Store *store, char tokens[][TOKEN_BUF], int count);
void do_log(Store *store, char tokens[][TOKEN_BUF], int count);
void do_set(Store *store, char tokens[][TOKEN_BUF], int count);
void do_del(Store *store, char tokens[][TOKEN_BUF], int count);

void query_list(Store *store, const char *category);
void query_search(Store *store, const char *term);

int rank_compare(const void *lhs, const void *rhs);
void ranking_top(Store *store, int k, const char *category);
void ranking_best_id(Store *store, char *out, int out_size);

void analytics_stats(Store *store);

int dispatch(Store *store, char tokens[][TOKEN_BUF], int count);

#endif
