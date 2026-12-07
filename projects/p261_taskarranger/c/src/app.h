#ifndef TASKARRANGER_APP_H
#define TASKARRANGER_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKEN 64
#define MAX_TOKENS 12
#define HISTORY_LIMIT 64
#define SLOT_STEP 5
#define DAY_MINUTES 1440
#define MAX_PRIORITY 5
#define MAX_DURATION 480
#define MAX_ID 16
#define MAX_TITLE 24

typedef struct {
    char task_id[MAX_ID + 1];
    char title[MAX_TITLE + 1];
    char category[16];
    int priority;
    int duration;
    int start;
} Task;

typedef struct {
    Task *items;
    int count;
    int capacity;
} Store;

typedef struct {
    Store frames[HISTORY_LIMIT];
    int depth;
} History;

const char *category_name(int index);
int category_index(const char *name);
int tokenize_line(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
bool parse_int(const char *token, int *value);
void copy_text(char *dst, size_t size, const char *src);
bool valid_id(const char *text);
bool valid_title(const char *text);
bool valid_category(const char *text);
bool valid_priority(int value);
bool valid_duration(int value);
bool valid_start(int value);
bool valid_span(int start, int duration);

void store_init(Store *store);
void store_free(Store *store);
bool store_reserve(Store *store, int need);
Task *store_find(Store *store, const char *task_id);
bool store_add(Store *store, const Task *task);
void store_remove(Store *store, const char *task_id);
bool store_overlaps(const Store *store, int start, int duration, const char *skip_id);
bool store_snapshot(const Store *store, Store *out);
void store_assign(Store *dst, const Store *src);
void task_render(const Task *task, char *out, size_t size);

void history_init(History *history);
void history_free(History *history);
void history_push(History *history, Store *snapshot);
bool history_undo(History *history, Store *store);

const char *do_add(Store *store, char args[][MAX_TOKEN], int nargs);
const char *do_update(Store *store, char args[][MAX_TOKEN], int nargs);
const char *do_delete(Store *store, char args[][MAX_TOKEN], int nargs);
const char *do_schedule(Store *store, char args[][MAX_TOKEN], int nargs);

void render_list(const Store *store, char args[][MAX_TOKEN], int nargs);
void render_top(const Store *store, char args[][MAX_TOKEN], int nargs);
void render_stats(const Store *store);

#endif
