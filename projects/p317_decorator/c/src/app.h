#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_BUFFER 21
#define KIND_BUFFER 16
#define COLOR_BUFFER 17
#define WORD_BUFFER 32
#define MAX_FIELDS 16
#define LINE_BUFFER 160

typedef struct {
    char id[ID_BUFFER];
    char kind[KIND_BUFFER];
    char color[COLOR_BUFFER];
    int w;
    int h;
} Asset;

typedef struct {
    char id[ID_BUFFER];
    char asset[ID_BUFFER];
    int x;
    int y;
    int scale;
} Deco;

typedef struct {
    char id[ID_BUFFER];
    char asset[ID_BUFFER];
    char kind[KIND_BUFFER];
    char color[COLOR_BUFFER];
    int x;
    int y;
    int scale;
    int area;
} DecoRecord;

typedef struct {
    char name[8];
    int word_count;
    char words[6][WORD_BUFFER];
    int num_count;
    int nums[5];
} Command;

typedef struct {
    Asset *assets;
    Deco *decos;
    int asset_count;
    int asset_capacity;
    int deco_count;
    int deco_capacity;
} Store;

typedef struct {
    Asset *assets;
    Deco *decos;
    int asset_count;
    int deco_count;
} Snapshot;

typedef struct {
    Snapshot *items;
    int depth;
    int capacity;
    int limit;
} History;

typedef struct {
    char (*items)[LINE_BUFFER];
    int count;
    int capacity;
} Lines;

void store_init(Store *store);
void store_free(Store *store);
Asset *store_find_asset(Store *store, const char *id);
int store_find_deco(const Store *store, const char *id);
int store_add_asset(Store *store, const Asset *asset);
int store_add_deco(Store *store, const Deco *deco);
void store_move_deco(Store *store, int index, int x, int y);
int store_scale_deco(Store *store, int index, int scale);
void store_delete_deco(Store *store, int index);
DecoRecord *store_records(const Store *store, int *count);
Snapshot store_snapshot(const Store *store);
void snapshot_free(Snapshot *snap);
void store_restore(Store *store, const Snapshot *snap);

void history_init(History *history, int limit);
void history_free(History *history);
void history_remember(History *history, const Store *store);
int history_depth(const History *history);
bool history_undo(History *history, Store *store, int count);

int footprint_width(const Asset *asset, const Deco *deco);
int footprint_height(const Asset *asset, const Deco *deco);
int deco_area(const Asset *asset, const Deco *deco);
bool intersects(const Asset *asset, const Deco *deco, int x1, int y1, int x2, int y2);

int tokenize(char *line, char **fields, int maximum);
bool is_ident(const char *text);
bool is_color(const char *text);
bool is_kind(const char *text);
bool parse_int_bounded(const char *text, int low, int high, int *value);
bool parse_mutation(char **fields, int count, Command *out, char *error);

void lines_init(Lines *lines);
void lines_free(Lines *lines);
void lines_push(Lines *lines, const char *text);

void apply_command(Store *store, History *history, const Command *command, char *output);
void format_record(const DecoRecord *record, char *output);
void run_query(Store *store, const Command *command, Lines *lines);
void run_top(Store *store, int limit, const char *kind, Lines *lines);
void run_hist(Store *store, const char *field, Lines *lines);
void run_stats(Store *store, Lines *lines);
void dispatch(Store *store, History *history, char **fields, int count, Lines *lines);
int run_stream(void);

#endif
