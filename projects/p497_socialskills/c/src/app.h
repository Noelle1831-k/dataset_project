#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SKILL_COUNT 3
#define BASE_SCORE 200
#define SCORE_MIN 0
#define SCORE_MAX 1000
#define SCORE_READY 400
#define MAX_USERS 256
#define MAX_HISTORY 400
#define TOKEN_LEN 48
#define MAX_TOKENS 8
#define LINE_LEN 160

typedef struct {
    char uid[24];
    char name[24];
    int scores[SKILL_COUNT];
    int goals[SKILL_COUNT];
    long long xp;
    long long minutes;
} User;

typedef struct {
    User items[MAX_USERS];
    int count;
} Store;

typedef struct {
    int present;
    char uid[24];
    User user;
} Snapshot;

typedef struct {
    Snapshot items[MAX_HISTORY];
    int count;
} History;

extern const char *SKILLS_NAMES[SKILL_COUNT];

/* parser.c */
int split_line(const char *line, char tokens[][TOKEN_LEN], int max_tokens);
int is_uid(const char *tok);
int is_name(const char *tok);
int skill_index(const char *tok);
int parse_int(const char *tok, long long *out);
int in_range(long long value, long long low, long long high);

/* store.c */
void user_init(User *user, const char *uid, const char *name);
void user_copy(User *dst, const User *src);
int user_total(const User *user);
void store_init(Store *store);
int store_count(const Store *store);
int store_find(const Store *store, const char *uid);
int store_insert(Store *store, const User *user);
int store_drop(Store *store, const char *uid);
void store_restore(Store *store, const char *uid, int present, const User *user);

/* history.c */
void history_init(History *history);
void history_record(History *history, const char *uid, int present, const User *user);
int history_undo(History *history, Store *store, int count);
int history_depth(const History *history);

/* mutations.c */
const char *create_user(Store *store, History *history, const char *uid, const char *name);
const char *apply_score(Store *store, History *history, const char *uid, int skill, long long delta, int *out);
const char *apply_log(Store *store, History *history, const char *uid, int skill, long long minutes, int *out);
const char *set_goal(Store *store, History *history, const char *uid, int skill, long long target);
const char *delete_user(Store *store, History *history, const char *uid, char *out_name, int out_size);
int goal_ready(const User *user, int skill);
int ready_count(const User *user);
int is_active(const User *user, int skill);
int clamp_score(int value);

/* query.c */
int sorted_users(const Store *store, User *out, int max_out);
int filter_min(const Store *store, int skill, int minimum, User *out, int max_out);
int count_at_least(const Store *store, int skill, int minimum);
int active_count(const Store *store, int skill);
int lookup_prefix(const Store *store, const char *prefix, User *out, int max_out);

/* ranking.c */
int comes_before(const User *left, const User *right, int skill);
int order_users(const Store *store, int skill, User *out, int max_out);
int top_users(const Store *store, int skill, int limit, User *out, int max_out);
void format_rank(int rank, const User *user, int skill, char *out, int out_size);

/* analytics.c */
long long mean_of(const int *values, int count);
void stat_totals(const Store *store, long long *minutes, long long *xp);
void leader_of(const Store *store, char *out_id, int out_size, long long *out_total);
void goal_totals(const Store *store, int *achieved, int *defined);
void stats_report(const Store *store, int depth, char lines[][LINE_LEN], int *line_count);

#endif
