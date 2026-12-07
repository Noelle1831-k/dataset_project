#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define APP_ID_SIZE 25
#define APP_SPORT_SIZE 17
#define APP_PLAYER_SIZE 33
#define APP_ACTION_SIZE 8

typedef struct {
    char id[APP_ID_SIZE];
    char sport[APP_SPORT_SIZE];
    char player[APP_PLAYER_SIZE];
    int goals;
    int assists;
    int minutes;
    int rating;
} Match;

typedef struct {
    Match *items;
    size_t count;
    size_t capacity;
} MatchList;

typedef struct {
    MatchList records;
} Store;

typedef struct {
    char action[APP_ACTION_SIZE];
    char id[APP_ID_SIZE];
    bool has_before;
    Match before;
    bool has_after;
    Match after;
} HistoryEntry;

typedef struct {
    HistoryEntry *items;
    size_t count;
    size_t capacity;
} History;

typedef struct {
    char id[APP_ID_SIZE];
    char sport[APP_SPORT_SIZE];
    char player[APP_PLAYER_SIZE];
    int goals;
    int assists;
    int minutes;
    int rating;
} AddFields;

typedef struct {
    char id[APP_ID_SIZE];
    int goals;
    int assists;
    int minutes;
    int rating;
} UpdateFields;

typedef struct {
    bool has_sport;
    char sport[APP_SPORT_SIZE];
    bool has_minimum;
    int minimum;
} ListOptions;

typedef struct {
    int limit;
    bool has_sport;
    char sport[APP_SPORT_SIZE];
} TopOptions;

typedef struct {
    bool has_sport;
    char sport[APP_SPORT_SIZE];
} StatsOptions;

typedef struct {
    char action[APP_ACTION_SIZE];
    char id[APP_ID_SIZE];
} MutationResult;

typedef struct {
    bool found;
    Match record;
    int score;
} BestMatch;

typedef struct {
    int count;
    int goals;
    int assists;
    int minutes;
    int average;
    char best_id[APP_ID_SIZE];
    int best_score;
} StatsSummary;

void match_list_init(MatchList *list);
bool match_list_push(MatchList *list, const Match *record);
void match_list_free(MatchList *list);

void store_init(Store *store);
void store_free(Store *store);
const char *store_add(Store *store, const Match *record);
const Match *store_get(const Store *store, const char *id);
const char *store_replace(Store *store, const Match *record);
const char *store_remove(Store *store, const char *id);
const char *store_snapshot(const Store *store, MatchList *out);
size_t store_size(const Store *store);

void history_init(History *history);
void history_free(History *history);
bool history_push(History *history, const HistoryEntry *entry);
bool history_pop(History *history, HistoryEntry *out);
size_t history_size(const History *history);

const char *parse_integer(const char *text, int *value);
const char *parse_required(const char *text, int low, int high, int *value);
const char *parse_token(const char *text, size_t limit, char *out);
const char *parse_sport(const char *text, char *out);
const char *parse_add(char *args[], size_t count, AddFields *out);
const char *parse_update(char *args[], size_t count, UpdateFields *out);
const char *parse_id(char *args[], size_t count, char *out);
const char *parse_list(char *args[], size_t count, ListOptions *out);
const char *parse_top(char *args[], size_t count, TopOptions *out);
const char *parse_stats(char *args[], size_t count, StatsOptions *out);

const char *apply_add(Store *store, History *history, const AddFields *fields,
                      MutationResult *result);
const char *apply_update(Store *store, History *history, const UpdateFields *fields,
                         MutationResult *result);
const char *apply_delete(Store *store, History *history, const char *id,
                         MutationResult *result);
const char *apply_undo(Store *store, History *history, MutationResult *result);

const char *query_filter(const Store *store, bool has_sport, const char *sport,
                         bool has_minimum, int minimum, MatchList *out);
const char *query_list(const Store *store, bool has_sport, const char *sport,
                       bool has_minimum, int minimum, MatchList *out);
int count_matches(const Store *store, bool has_sport, const char *sport);

int performance_score(const Match *record);
bool rank_matches(const MatchList *matches, int limit, MatchList *ranked);
void best_match(const MatchList *matches, BestMatch *best);

void summarize(const MatchList *matches, StatsSummary *summary);
void print_stats(const StatsSummary *summary);

#endif
