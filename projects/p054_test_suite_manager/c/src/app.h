#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CASES 300
#define MAX_SUITES 50
#define DURATION_MAX 100000
#define INT_LIMIT 2147483647
#define MAX_ID_LEN 24
#define TOKEN_LEN 160
#define MAX_TOKENS 12
#define HISTORY_LIMIT 500
#define NAME_LEN 25

typedef struct CaseItem CaseItem;
struct CaseItem {
    char cid[NAME_LEN];
    char suite[NAME_LEN];
    int priority;
    int duration;
};

typedef struct Store Store;
struct Store {
    char suite_ids[MAX_SUITES][NAME_LEN];
    long long budgets[MAX_SUITES];
    int suite_count;
    CaseItem cases[MAX_CASES];
    int case_count;
};

typedef struct Record Record;
struct Record {
    int op;
    char sid[NAME_LEN];
    CaseItem item;
    int has_item;
};

typedef struct History History;
struct History {
    Record items[HISTORY_LIMIT];
    int count;
};

enum { OP_NONE = 0, OP_SUITE = 1, OP_CASE = 2, OP_UPDATE = 3, OP_DEL = 4 };

/* parser.c */
int split_line(const char *line, char (*tokens)[TOKEN_LEN], int max_tokens);
int parse_uint(const char *tok, long long *out);
int parse_range(const char *tok, long long low, long long high, long long *out);
int valid_id(const char *tok);
void command_name(const char *tok, char *out);

/* store.c */
void init_store(Store *st);
int find_suite(const Store *st, const char *sid);
int find_case(const Store *st, const char *cid);
long long score_of(const CaseItem *item);
const char *add_suite(Store *st, const char *sid, long long budget);
const char *add_case(Store *st, const CaseItem *item);
long long fold_durations(const Store *st, const char *sid);
int drop_suite(Store *st, const char *sid);

/* mutations.c */
void cmd_suite(Store *st, History *hist, char (*tokens)[TOKEN_LEN], int count);
void cmd_case(Store *st, History *hist, char (*tokens)[TOKEN_LEN], int count);
void cmd_update(Store *st, History *hist, char (*tokens)[TOKEN_LEN], int count);
void cmd_del(Store *st, History *hist, char (*tokens)[TOKEN_LEN], int count);

/* history.c */
void push_record(History *hist, const Record *rec);
void cmd_undo(Store *st, History *hist, char (*tokens)[TOKEN_LEN], int count);

/* query.c */
int matches(const CaseItem *item, const char *sid, int min_priority);
void sort_by_priority(CaseItem *items, int count);
void cmd_query(Store *st, History *hist, char (*tokens)[TOKEN_LEN], int count);

/* ranking.c */
void sort_by_score(CaseItem *items, int count);
void cmd_rank(Store *st, History *hist, char (*tokens)[TOKEN_LEN], int count);
void cmd_schedule(Store *st, History *hist, char (*tokens)[TOKEN_LEN], int count);

/* analytics.c */
long long mean_score(const CaseItem *items, int count);
int lower_median(const int *values, int count);
int over_budget_count(const Store *st);
void cmd_stats(Store *st, History *hist, char (*tokens)[TOKEN_LEN], int count);

/* main.c */
int dispatch(Store *st, History *hist, char (*tokens)[TOKEN_LEN], int count);
int run(void);

#endif
