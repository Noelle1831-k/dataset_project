#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

#define APP_ID_MAX 32
#define APP_TOKEN_MAX 96
#define APP_LINE_MAX 160
#define APP_MAX_RECORDS 1000
#define APP_MAX_HISTORY 512
#define APP_MAX_TOKENS 16
#define APP_MAX_LINES 1002

typedef struct {
    char file_id[APP_ID_MAX + 1];
    char lang[5];
    int loc;
    int indent;
    int depth;
    int docs;
    int unused;
} CodeFile;

typedef struct {
    int capacity;
    int count;
    CodeFile **records;
} Store;

typedef struct {
    char action[8];
    char file_id[APP_ID_MAX + 1];
    CodeFile before;
    bool has_before;
} HistoryEntry;

typedef struct {
    int limit;
    int count;
    HistoryEntry *entries;
} History;

typedef struct {
    int score;
    char grade;
    int issues;
} Evaluation;

typedef struct {
    char file_id[APP_ID_MAX + 1];
    int score;
    char grade;
    int issues;
} RankRow;

void app_code_copy(CodeFile *dst, const CodeFile *src);
bool app_store_init(Store *store, int capacity);
void app_store_free(Store *store);
int app_store_count(const Store *store);
bool app_store_contains(const Store *store, const char *file_id);
CodeFile *app_store_get(Store *store, const char *file_id);
CodeFile *app_store_at(Store *store, int index);
bool app_store_add(Store *store, const CodeFile *record);
bool app_store_remove(Store *store, const char *file_id);
bool app_store_restore(Store *store, const CodeFile *record);

int app_tokenize(const char *line, char tokens[][APP_TOKEN_MAX], int max_tokens);
bool app_parse_int(const char *text, int low, int high, int *value);
bool app_valid_id(const char *text);
bool app_parse_lang(const char *text, char out[5]);
bool app_parse_lang_filter(const char *text, char out[5]);

void app_add_file(Store *store, History *history, char args[][APP_TOKEN_MAX], int arg_count, char *result);
void app_update_file(Store *store, History *history, char args[][APP_TOKEN_MAX], int arg_count, char *result);
void app_delete_file(Store *store, History *history, char args[][APP_TOKEN_MAX], int arg_count, char *result);

void app_history_init(History *history, int limit);
void app_history_free(History *history);
void app_history_record(History *history, const char *action, const char *file_id, const CodeFile *before);
bool app_history_pop(History *history, HistoryEntry *entry);
void app_undo(Store *store, History *history, char *result);

bool app_query_matches(const CodeFile *record, const char *lang_filter);
int app_query_select(Store *store, const char *lang_filter, CodeFile *rows[], int max_rows);

Evaluation app_evaluate(const CodeFile *record);
void app_statistics(Store *store, const char *lang_filter, char *result);

int app_ranking_rows(Store *store, const char *lang_filter, int min_score, RankRow *rows, int max_rows);
int app_ranking_lines(Store *store, const char *lang_filter, int limit, int min_score,
                      char lines[][APP_LINE_MAX], int max_lines);

int app_dispatch(Store *store, History *history, char tokens[][APP_TOKEN_MAX], int count,
                 char lines[][APP_LINE_MAX], int max_lines);
