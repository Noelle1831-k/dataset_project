#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUILDING_COUNT 5
#define UNIT_COUNT 3
#define MAX_TOKENS 8
#define TOKEN_MAX 32
#define NAME_MAX_LEN 16
#define HISTORY_MAX 20
#define MAX_ROWS 8
#define MAX_LINES 64
#define LINE_MAX 96

typedef struct {
    long long gold;
    long long food;
    long long wood;
    int buildings[BUILDING_COUNT];
    int units[UNIT_COUNT];
    long long turn;
    long long raids;
    long long wins;
    long long deserters;
} Empire;

typedef struct {
    long long gold;
    long long food;
    long long wood;
    int bcounts[BUILDING_COUNT];
    int ucounts[UNIT_COUNT];
    long long turn;
    long long raids;
    long long wins;
    long long deserters;
} Snapshot;

typedef struct {
    char key[24];
    int count;
} Row;

typedef struct {
    char tokens[MAX_TOKENS][TOKEN_MAX];
    int count;
} TokenList;

typedef struct {
    char lines[MAX_LINES][LINE_MAX];
    int count;
} LineList;

typedef struct {
    Snapshot frames[HISTORY_MAX];
    int count;
} History;

extern const char *BUILDING_ORDER[BUILDING_COUNT];
extern const char *UNIT_ORDER[UNIT_COUNT];
extern const long long MAX_RESOURCE;
extern const long long MAX_COUNT;
extern const long long MAX_GARRISON;
extern const long long MAX_TICKS;

void tokenize_line(const char *line, TokenList *out);
bool parse_int_token(const char *tok, long long *out);
bool parse_bounded_token(const char *tok, long long low, long long high,
                         long long *out);
bool parse_name_token(const char *tok, char *out, size_t out_size);

int building_index(const char *name);
int unit_index(const char *name);
void empire_init(Empire *emp, long long gold, long long food, long long wood);
void empire_capture(const Empire *emp, Snapshot *snap);
void empire_restore(Empire *emp, const Snapshot *snap);
long long total_buildings(const Empire *emp);
long long total_units(const Empire *emp);
long long building_cost_gold(int index);
long long building_cost_wood(int index);
long long unit_cost_gold(int index);
long long unit_cost_food(int index);

long long attack_power(const Empire *emp);
long long defense_value(const Empire *emp);
long long upkeep_value(const Empire *emp);
int remove_units(Empire *emp, long long losses);
bool affordable_build(const Empire *emp, int index, long long count);
bool affordable_train(const Empire *emp, int index, long long count);
void apply_build(Empire *emp, int index, long long count, LineList *out);
void apply_train(Empire *emp, int index, long long count, LineList *out);
void apply_raid(Empire *emp, const char *target, long long garrison,
                LineList *out);
void apply_tick(Empire *emp, long long ticks, LineList *out);

void history_init(History *hist);
void history_clear(History *hist);
int history_depth(const History *hist);
void history_push(History *hist, const Empire *emp);
int history_undo(History *hist, Empire *emp);

void query_buildings(const Empire *emp, LineList *out);
void query_units(const Empire *emp, LineList *out);
void query_resources(const Empire *emp, int depth, LineList *out);
void query_top(const Empire *emp, long long k, LineList *out);
void query_range(const Empire *emp, long long low, long long high,
                 LineList *out);

int collect_rows(const Empire *emp, Row *rows);
bool row_before(const Row *lhs, const Row *rhs);
void sort_rows(Row *rows, int count);
int top_k_rows(const Empire *emp, long long k, Row *rows);
bool strongest(const Empire *emp, Row *out);

long long score_value(const Empire *emp);
long long ratio_percent(long long part, long long whole);
void analytics_stats(const Empire *emp, int depth, LineList *out);

void lines_add(LineList *out, const char *text);
void lines_clear(LineList *out);

#endif
