#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENEMY 10000
#define MAX_SKILLS 100
#define MAX_TIME 10000
#define MIN_TIME 1
#define MAX_LIMIT 10000
#define MAX_UNDO 10000
#define MAX_TOKEN 64
#define MAX_TOKENS 16

typedef struct {
    long long enemy;
    long long skills;
    long long limit;
} QuestParams;

typedef struct {
    long long enemy;
    long long skills;
    long long timeLimit;
    long long revision;
} Snapshot;

typedef struct {
    char *qid;
    long long enemy;
    long long skills;
    long long timeLimit;
    long long revision;
    int deleted;
} Quest;

typedef struct {
    Quest **items;
    size_t count;
    size_t capacity;
    size_t totalCreated;
} Store;

typedef struct {
    int op;
    char *qid;
    Snapshot snap;
} Record;

typedef struct {
    long long difficulty;
    Quest *quest;
} RankEntry;

typedef struct {
    int ok;
    const char *error;
    char grade[16];
    long long low;
    long long high;
    long long limit;
} QueryFilters;

typedef struct {
    long long count;
    long long total;
    long long mean;
    long long median;
    long long high;
    long long low;
    long long histogram[5];
} StatsReport;

char *dup_string(const char *text);
int split_line(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
int parse_uint(const char *token, long long *out);
int valid_id(const char *token);
int in_range_ll(long long value, long long low, long long high);
int parse_quest_params(char tokens[][MAX_TOKEN], int count, QuestParams *out);
int params_in_range(const QuestParams *params);

Quest *quest_create(const char *qid, long long enemy, long long skills, long long timeLimit);
Snapshot quest_snapshot(const Quest *quest);
void quest_restore(Quest *quest, const Snapshot *snap);

void store_init(Store *store);
void store_reset(Store *store);
int store_add(Store *store, Quest *quest);
Quest *store_find(Store *store, const char *qid);
Quest *store_find_active(Store *store, const char *qid);
int store_mark_deleted(Store *store, const char *qid, int flag);
int store_drop(Store *store, const char *qid);
size_t store_size(const Store *store);

extern const char *const GRADE_NAMES[5];
long long compute_difficulty(const Quest *quest);
const char *grade_of(long long difficulty);
int grade_index(const char *name);
int rank_compare(const void *left, const void *right);
void rank_sort(RankEntry *entries, size_t *count, long long limit);
void cmd_rate(Store *store, char tokens[][MAX_TOKEN], int ntok);

void history_reset(void);
void record_add(const char *qid);
void record_update(const char *qid, const Snapshot *snap);
void record_delete(const char *qid);
int history_depth(void);
int undo_apply(Store *store, long long count);
void cmd_undo(Store *store, char tokens[][MAX_TOKEN], int ntok);

void cmd_add(Store *store, char tokens[][MAX_TOKEN], int ntok);
void cmd_update(Store *store, char tokens[][MAX_TOKEN], int ntok);
void cmd_delete(Store *store, char tokens[][MAX_TOKEN], int ntok);

int parse_filters(char tokens[][MAX_TOKEN], int ntok, QueryFilters *out);
size_t collect_entries(Store *store, const QueryFilters *filters, RankEntry *entries);
void cmd_query(Store *store, char tokens[][MAX_TOKEN], int ntok);

void summarize(Store *store, StatsReport *report);
void cmd_stats(Store *store, char tokens[][MAX_TOKEN], int ntok);

int handle_line(Store *store, const char *line);
int run_app(void);

#endif
