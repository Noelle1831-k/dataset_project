#ifndef PAINTPAL_APP_H
#define PAINTPAL_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PP_MAX_ITEMS 900
#define PP_MAX_HISTORY 1000
#define PP_ID_SIZE 25
#define PP_COLOR_SIZE 8
#define PP_NAME_SIZE 12
#define PP_TEXT_SIZE 25

typedef struct Item {
    char id[PP_ID_SIZE];
    int layer;
    int x;
    int y;
    int w;
    int h;
    char color[PP_COLOR_SIZE];
    char brush[PP_NAME_SIZE];
    int size;
    int opacity;
    char blend[PP_NAME_SIZE];
} Item;

typedef enum ActionKind {
    PP_ACTION_ADD = 1,
    PP_ACTION_UPDATE = 2,
    PP_ACTION_DELETE = 3
} ActionKind;

typedef struct Action {
    int kind;
    char id[PP_ID_SIZE];
    int has_previous;
    Item previous;
} Action;

typedef struct Store {
    int width;
    int height;
    int ready;
    Item items[PP_MAX_ITEMS];
    int item_count;
    Action history[PP_MAX_HISTORY];
    int history_count;
} Store;

typedef struct RankEntry {
    long long value;
    const Item *item;
} RankEntry;

typedef struct ModifySpec {
    char id[PP_ID_SIZE];
    char field[16];
    char text[PP_TEXT_SIZE];
    int number;
    int is_numeric;
} ModifySpec;

int pp_split(char *line, char **out, int cap);
int pp_parse_uint(const char *text, int *out);
int pp_valid_id(const char *text);
int pp_valid_color(const char *text);
int pp_int_in(const char *text, int low, int high, int *out, const char **err);
int pp_parse_stroke(char **args, int count, Item *item, const char **err);
int pp_parse_modify(char **args, int count, ModifySpec *spec, const char **err);
int pp_parse_filter_layer(const char *text, int *layer, const char **err);
int pp_parse_filter_blend(const char *text, char *blend, const char **err);

void pp_store_init(Store *state);
void pp_reset_canvas(Store *state, int width, int height);
int pp_find_item(const Store *state, const char *id);
int pp_insert_item(Store *state, const Item *item);
void pp_replace_item(Store *state, const Item *item);
int pp_remove_item(Store *state, const char *id);
int pp_collect_sorted(const Store *state, const Item **out, int cap);
long long pp_clipped_area(const Store *state, const Item *item);
long long pp_stroke_weight(const Store *state, const Item *item);
int pp_item_matches(const Item *item, const ModifySpec *spec);

void pp_record(Store *state, int kind, const char *id, const Item *previous);
void pp_undo(Store *state);

void pp_add_stroke(Store *state, char **args, int count);
void pp_modify_stroke(Store *state, char **args, int count);
void pp_delete_stroke(Store *state, char **args, int count);

long long pp_metric_value(const Store *state, const Item *item, const char *metric);
int pp_ranked(const Store *state, const char *metric, int layer,
              RankEntry *out, int cap);
int pp_top_items(const Store *state, const char *metric, int k, int layer,
                 RankEntry *out, int cap);

void pp_query(Store *state, char **args, int count);
void pp_stats(const Store *state);

#endif
