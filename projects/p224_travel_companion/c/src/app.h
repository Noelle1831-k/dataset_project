#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_LIMIT 16
#define NAME_LIMIT 24
#define START_LIMIT 1440
#define DIST_LIMIT 100000
#define COST_LIMIT 1000000
#define K_LIMIT 200
#define MAX_ROUTES 200
#define HISTORY_LIMIT 512
#define MODE_TEXT 8
#define FIELD_TEXT 8
#define KIND_TEXT 8
#define TOKEN_MAX 16
#define LINE_MAX_BYTES 4096

typedef struct {
    char id[ID_LIMIT + 1];
    char name[NAME_LIMIT + 1];
    char mode[MODE_TEXT];
    int start;
    int end;
    int dist;
    int cost;
    long long seq;
} Leg;

typedef struct {
    char kind[KIND_TEXT];
    char id[ID_LIMIT + 1];
    char field[FIELD_TEXT];
    Leg snapshot;
} HistoryEntry;

typedef struct {
    Leg routes[MAX_ROUTES];
    int count;
    long long sequence;
    HistoryEntry history[HISTORY_LIMIT];
    int hist_count;
} Store;

void copy_text(char *dst, size_t cap, const char *src);

int app_error_code(const char *code);
const char *app_error(void);
void app_clear_error(void);

int tokenize(char *line, char **tokens, int max_tokens);
int parse_int(const char *token, int lo, int hi, int *out);
const char *parse_id(const char *token);
const char *parse_name(const char *token);
const char *parse_mode(const char *token);
const char *parse_field(const char *token);
const char *parse_key(const char *token);
int parse_optional_int(const char *token, int lo, int hi, int *out, int *wild);
int require_args(int argc, int count);

int store_find(Store *st, const char *id);
Leg *store_need(Store *st, const char *id);
int store_insert(Store *st, const Leg *leg);
int store_remove(Store *st, const char *id);
void store_record(Store *st, const HistoryEntry *entry);

int add_leg(Store *st, const char *id, const char *name, const char *mode,
            int start, int end, int dist, int cost);
int update_leg(Store *st, const char *id, const char *field, const char *token);
int delete_leg(Store *st, const char *id);
int undo_last(Store *st);

int get_route(Store *st, const char *id);
int list_routes(Store *st, const char *mode, int max_cost);
int rank_routes(Store *st, int k, const char *key);
int plan_trip(Store *st, int win_start, int win_end);

int duration_of(const Leg *leg);
long long speed_index(const Leg *leg);
long long value_of(const Leg *leg);
int stats_report(Store *st);
int count_mode(Store *st, const char *mode);

int dispatch(Store *st, const char *cmd, char **args, int argc);

#endif
