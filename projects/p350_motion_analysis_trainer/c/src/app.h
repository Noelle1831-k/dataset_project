#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 100000
#define MAX_SCORE 1000
#define MAX_FRAMES 100000
#define MAX_RECORDS 128
#define MAX_BUDGET 1000
#define HISTORY_CAP 64
#define OUTLIER_DELTA 200
#define SPORT_COUNT 4
#define MAX_TOKENS 10
#define TOKEN_LEN 48
#define ATHLETE_LEN 40
#define SPORT_LEN 8
#define BUF_LEN 8192

typedef struct {
    int id;
    char athlete[ATHLETE_LEN];
    char sport[SPORT_LEN];
    int score;
    int frames;
} Record;

typedef struct {
    Record items[MAX_RECORDS];
    int count;
    int capacity;
} Store;

typedef struct {
    int kind;
    int id;
    char athlete[ATHLETE_LEN];
    char sport[SPORT_LEN];
    int score;
    int frames;
} UndoOp;

typedef struct {
    UndoOp ops[HISTORY_CAP];
    int count;
} History;

typedef struct {
    char code[12];
    int value;
} ParseResult;

typedef struct {
    int count;
    int sum_frames;
    int mean;
    int median;
    int low;
    int high;
    int outliers;
} Stats;

typedef struct {
    int value;
    int chosen[MAX_RECORDS];
    int chosen_count;
} DrillPlan;

int tokenize_line(const char *line, char tokens[][TOKEN_LEN], int max_tokens);
bool parse_integer(const char *tok, int *out);
ParseResult parse_id(const char *tok);
ParseResult parse_score(const char *tok);
ParseResult parse_frames(const char *tok);
ParseResult parse_sport(const char *tok);
ParseResult parse_budget(const char *tok);
const char *sport_at(int index);
bool valid_athlete(const char *tok);
void buf_reset(char *buf, size_t cap);
void buf_add(char *buf, size_t cap, const char *fmt, ...);

void store_init(Store *store);
void store_reset(Store *store);
int store_size(const Store *store);
Record *store_get(Store *store, int id);
bool store_contains(const Store *store, int id);
bool store_insert(Store *store, const Record *rec);
bool store_remove(Store *store, int id);
int store_all(const Store *store, Record *out, int cap);
int store_by_sport(const Store *store, const char *sport, Record *out, int cap);

void mutation_add(Store *store, History *history, int id, const char *athlete,
                  const char *sport, int score, int frames, char *out, size_t cap);
void mutation_update(Store *store, History *history, int id, int score, int frames,
                     char *out, size_t cap);
void mutation_delete(Store *store, History *history, int id, char *out, size_t cap);

void history_init(History *history);
void history_push_delete(History *history, int id);
void history_push_update(History *history, int id, int score, int frames);
void history_push_add(History *history, const Record *rec);
void history_push(History *history, const UndoOp *op);
void history_undo(History *history, Store *store, char *out, size_t cap);

bool record_better(const Record *left, const Record *right);
void sort_records(Record *rows, int n);
int scan_range(const Store *store, const char *sport, int lo, int hi, Record *out, int cap);
void format_listing(const Record *hits, int n, char *out, size_t cap);
void collect_scores(const Record *records, int n, int *scores);

int ranked_records(const Record *pool, int n, Record *out, int cap);
int top_k(const Store *store, int k, const char *sport, bool filter_sport,
          Record *out, int cap);
void format_ranking(const Record *rows, int n, char *out, size_t cap);

void summarize(const Record *records, int n, Stats *stats);
void format_stats(const Stats *stats, char *out, size_t cap);
void plan_drill(const Record *records, int n, int budget, DrillPlan *plan);
void format_drill(const DrillPlan *plan, char *out, size_t cap);

#endif
