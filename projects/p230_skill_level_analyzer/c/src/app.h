#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ID 2000000000
#define MAX_NAME 31
#define MAX_SKILLS 1000
#define MAX_HISTORY 4096
#define MAX_TOKENS 16
#define MAX_LINE 65536

typedef struct {
    int id;
    char name[MAX_NAME + 1];
    int attr;
    int complexity;
    int progression;
} Skill;

typedef struct {
    Skill items[MAX_SKILLS];
    int count;
} Store;

typedef struct {
    char kind[8];
    Skill snapshot;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int count;
} History;

typedef struct {
    int position;
    Skill skill;
    int score;
    char tier[16];
} RankRow;

typedef struct {
    int count;
    int average;
    int minimum;
    int maximum;
    int median;
    int tiers[5];
} Stats;

extern char g_error[16];

int fail_with(const char *code);
char *trim_line(char *line);
int split_tokens(char *line, char *tokens[], int max_tokens);
int parse_integer(const char *text, int *out);
int parse_positive(const char *text, int *out);
int parse_bounded(const char *text, int low, int high, int *out);
int parse_name(const char *text, char *out, size_t capacity);
int parse_tier(const char *text, char *out, size_t capacity);
const char *tier_name(int index);
int require_count(int actual, int expected);

void store_clear(Store *store);
int store_has(const Store *store, int id);
int store_get(const Store *store, int id, Skill *out);
int store_insert(Store *store, const Skill *record);
int store_replace(Store *store, const Skill *record);
int store_remove(Store *store, int id, Skill *out);
int store_size(const Store *store);

int create_skill(Store *store, History *history, char *tokens[], Skill *out);
int update_skill(Store *store, History *history, char *tokens[], Skill *old, Skill *fresh);
int delete_skill(Store *store, History *history, char *tokens[], Skill *out);

void history_clear(History *history);
int history_empty(const History *history);
int history_full(const History *history);
int history_depth(const History *history);
int history_record_add(History *history, const Skill *skill);
int history_record_update(History *history, const Skill *snapshot);
int history_record_delete(History *history, const Skill *snapshot);
int history_undo(History *history, Store *store, char kind[8], int *skill_id);

int matches_tier(const Skill *skill, const char *wanted);
int query_tier(const Store *store, const char *wanted, Skill *out, int capacity, int *count);
int query_range(const Store *store, int low, int high, Skill *out, int capacity, int *count);

int position_rows(const Store *store, int limit, RankRow *out, int capacity, int *count);

int difficulty(const Skill *skill);
const char *tier_for(int score);
int tier_index(int score);
void statistics(const Store *store, Stats *out);

#endif
