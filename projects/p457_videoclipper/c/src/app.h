#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MS 1000000LL
#define MAX_NUMBER 1000000000LL
#define MAX_CLIPS 4096
#define MAX_HISTORY 8192
#define ID_MAX 40
#define SOURCE_MAX 70
#define TOKEN_MAX 80
#define TOKEN_LIMIT 8
#define OUTPUT_MAX 160

#define ACT_ADD 0
#define ACT_TRIM 1
#define ACT_DELETE 2

typedef struct {
    char id[ID_MAX];
    char source[SOURCE_MAX];
    long long start;
    long long end;
} Clip;

typedef struct {
    int action;
    char id[ID_MAX];
    int has_item;
    Clip item;
} HistoryEntry;

typedef struct {
    Clip clips[MAX_CLIPS];
    int count;
    HistoryEntry history[MAX_HISTORY];
    int history_count;
} Store;

int tokenize_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
int valid_token(const char *value, size_t max_length);
int parse_int(const char *text, long long *out);
int in_range(long long value, long long low, long long high);
void normalize_command(const char *token, char *out, size_t out_size);

Clip *find_clip(Store *store, const char *clip_id);
int has_clip(Store *store, const char *clip_id);
void put_clip(Store *store, const Clip *clip);
int remove_clip(Store *store, const char *clip_id);
int clips_in_id_order(Store *store, Clip **out, int capacity);
int live_durations(Store *store, long long *out, int capacity);

void record_add(Store *store, const char *clip_id);
void record_change(Store *store, int action, const Clip *clip);
int undo(Store *store, long long steps);

int add_clip(Store *store, const char *clip_id, const char *source,
    const char *start_text, const char *end_text, char *out, size_t out_size);
int trim_clip(Store *store, const char *clip_id, const char *start_text,
    const char *end_text, char *out, size_t out_size);
int delete_clip(Store *store, const char *clip_id, char *out, size_t out_size);

void list_clips(Store *store, const char *min_text, const char *max_text);
void rank_clips(Store *store, const char *count_text);
void print_stats(Store *store);

#endif
