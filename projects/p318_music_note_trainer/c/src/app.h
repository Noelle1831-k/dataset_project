#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 2048
#define MAX_TOKENS 12
#define MAX_LINE 2048

typedef struct {
    int id;
    int note;
    int interval;
    int difficulty;
    int attempts;
    int correct;
} Exercise;

typedef struct {
    Exercise items[MAX_ITEMS];
    int count;
} Store;

typedef struct {
    int kind;
    int id;
    int note;
    int interval;
    int difficulty;
    int attempts;
    int correct;
} HistoryEntry;

typedef struct {
    HistoryEntry *entries;
    int count;
    int capacity;
} History;

int parse_int(const char *token, long long *value);
int in_range(long long value, long long low, long long high);
int split_line(char *line, char **tokens, int max_tokens);
int parse_integers(char **tokens, int count, long long *values);

void store_init(Store *store);
int store_add(Store *store, const Exercise *item);
Exercise *store_get(Store *store, int id);
int store_remove(Store *store, int id);
int store_size(const Store *store);

void history_init(History *history);
void history_free(History *history);
void history_record_add(History *history, int id);
void history_record_answer(History *history, const Exercise *item);
void history_record_update(History *history, const Exercise *item);
void history_record_delete(History *history, const Exercise *item);
int history_undo(Store *store, History *history);

int add_exercise(Store *store, History *history, int id, int note,
                 int interval, int difficulty, char *result, size_t size);
int answer_exercise(Store *store, History *history, int id, int pitch,
                    char *result, size_t size);
int update_exercise(Store *store, History *history, int id, int note,
                    int interval, int difficulty, char *result, size_t size);
int delete_exercise(Store *store, History *history, int id,
                    char *result, size_t size);

int target_pitch(int note, int interval);
int is_correct_answer(const Exercise *item, int pitch);
Exercise *find_exercise(Store *store, int id);
int query_matching(Store *store, int low, int high, Exercise **rows);
int count_matching(Store *store, int low, int high);

int accuracy_bp(const Exercise *item);
int compare_rank(const void *left, const void *right);
void ranking_sort(Exercise **rows, int count);

void format_rank_row(const Exercise *item, char *result, size_t size);
void format_stats(const Store *store, char *result, size_t size);

#endif
