#ifndef APP_H
#define APP_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROFILES 200
#define MAX_HISTORY 64
#define MAX_INTERESTS 6
#define ID_LEN 16
#define WORD_LEN 16
#define TAG_LEN 12

typedef struct {
    char id[ID_LEN + 1];
    char name[WORD_LEN + 1];
    int age;
    char city[WORD_LEN + 1];
    char interests[MAX_INTERESTS][TAG_LEN + 1];
    int interest_count;
} Profile;

typedef struct {
    Profile items[MAX_PROFILES];
    int count;
} Store;

typedef struct {
    char action[64];
    Store snapshot;
} HistoryEntry;

typedef struct {
    int limit;
    int count;
    int head;
    HistoryEntry entries[MAX_HISTORY];
} History;

typedef struct {
    char id[ID_LEN + 1];
    int score;
    int shared;
    int same_city;
    int age_gap;
} MatchResult;

typedef struct {
    char id[ID_LEN + 1];
    int age;
    char city[WORD_LEN + 1];
    int shared;
} SearchResult;

int tokenize_line(char *line, char **tokens, int max_tokens);
int parse_int(const char *token, int *out);
int valid_id(const char *token);
int valid_word(const char *token);
int parse_interests(const char *text, char out[][TAG_LEN + 1], int *count);
int contains_interest(const Profile *profile, const char *tag);
int normalize_city(const char *token, char *out);

void store_init(Store *store);
int store_count(const Store *store);
int store_exists(const Store *store, const char *id);
Profile *store_find(Store *store, const char *id);
const Profile *store_find_const(const Store *store, const char *id);
void store_put(Store *store, const Profile *profile);
int store_remove(Store *store, const char *id);
void store_snapshot(const Store *store, Store *snapshot);
void store_restore(Store *store, const Store *snapshot);
int store_sorted(const Store *store, const Profile **out, int cap);
int compare_ids(const char *left, const char *right);

void history_init(History *history);
void history_record(History *history, const char *action, const Store *store);
int history_undo(History *history, Store *store, char *action, size_t action_size);
int history_depth(const History *history);

int mutation_add(Store *store, History *history, char **args, int argc,
                 char *out, size_t out_size);
int mutation_update(Store *store, History *history, char **args, int argc,
                    char *out, size_t out_size);
int mutation_delete(Store *store, History *history, char **args, int argc,
                    char *out, size_t out_size);

int common_interest_count(const Profile *profile, char tags[][TAG_LEN + 1],
                          int tag_count);
int same_city_count(const Profile *left, const Profile *right);
int age_gap(const Profile *left, const Profile *right);
int search_candidates(const Store *store, char tags[][TAG_LEN + 1],
                      int tag_count, int min_age, int max_age,
                      SearchResult *out, int cap);

int compatibility_score(const Profile *target, const Profile *candidate,
                        int shared);
int rank_matches(const Store *store, const Profile *target, int limit,
                 MatchResult *out, int cap);
void rank_search(SearchResult *rows, int count);

void compute_stats(const Store *store, char *out, size_t out_size);
#endif
