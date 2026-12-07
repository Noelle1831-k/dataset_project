#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTS 200
#define MAX_HISTORY 4096
#define MAX_TOKENS 10
#define MAX_TOKEN_LEN 64
#define MAX_LINE 4096
#define MAX_OUTPUT 65536
#define ID_LEN 17

typedef struct {
    char qid[ID_LEN];
    int tier;
    int enemy;
    int skill;
    int time;
} Quest;

typedef struct {
    Quest quests[MAX_QUESTS];
    int count;
    int capacity;
} Store;

typedef struct {
    char action[8];
    Quest before;
    char qid[ID_LEN];
    int has_before;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int count;
} History;

typedef struct {
    char items[MAX_TOKENS][MAX_TOKEN_LEN];
    int count;
} Tokens;

typedef struct {
    char *data;
    size_t length;
    size_t capacity;
} Out;

void out_init(Out *out, char *storage, size_t capacity);
void out_append(Out *out, const char *format, ...);

int tokenize_line(const char *line, Tokens *tokens);
int valid_id(const char *text);
int parse_int(const char *text, long long *value);
int parse_range(const char *text, int low, int high, int *value, const char **error);
int parse_field(const char *text, char *field);
void field_range(const char *field, int *low, int *high);
int parse_command(const Tokens *tokens, char *command);
int parse_tier_spec(const char *text, int *tier, const char **error);

void store_init(Store *store);
void store_reset(Store *store, int capacity);
Quest *store_get(Store *store, const char *qid);
int store_add(Store *store, const Quest *quest);
int store_remove(Store *store, const char *qid);

void history_init(History *history);
void history_clear(History *history);
void history_record(History *history, const char *action, const Quest *before, const char *qid);
int history_undo(History *history, Store *store, char *action, char *qid);

int calculate_score(int tier, int enemy, int skill, int time);
const char *grade_for(int score);
int quest_score(const Quest *quest);
void rank_quests(Store *store, int limit, Out *out);

int query_one(Store *store, const Tokens *tokens, Out *out, const char **error);
int list_quests(Store *store, const Tokens *tokens, Out *out, const char **error);

int add_quest(Store *store, History *history, const Tokens *tokens, Out *out, const char **error);
int update_quest(Store *store, History *history, const Tokens *tokens, Out *out, const char **error);
int delete_quest(Store *store, History *history, const Tokens *tokens, Out *out, const char **error);

void format_quest(const Quest *quest, Out *out);
void stats_report(Store *store, Out *out);

#endif
