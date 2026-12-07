#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 256
#define MAX_HISTORY 1024
#define MAX_LINE 4096
#define MAX_TOKENS 32
#define ID_LIMIT 24
#define TITLE_LIMIT 40

typedef struct {
    char task_id[ID_LIMIT + 1];
    char title[TITLE_LIMIT + 1];
    int priority;
    int duration;
    int deadline;
    int progress;
} Task;

typedef struct {
    Task items[MAX_TASKS];
    int count;
} Store;

typedef enum {
    ACTION_ADD,
    ACTION_UPDATE,
    ACTION_DEL,
    ACTION_PROGRESS
} ActionType;

typedef struct {
    ActionType action;
    char task_id[ID_LIMIT + 1];
    Task before;
    bool has_before;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int count;
} History;

int tokenize_line(char *line, char **tokens, int max_tokens);
bool parse_integer(const char *text, int *value);
bool valid_id(const char *value);
bool valid_title(const char *value);
void copy_text(char *target, size_t capacity, const char *source);

void store_init(Store *store);
Task *store_find(Store *store, const char *task_id);
bool store_exists(const Store *store, const char *task_id);
bool store_insert(Store *store, const Task *task);
bool store_remove(Store *store, const char *task_id);
int store_count(const Store *store);

void history_init(History *history);
void history_record(History *history, ActionType action,
                    const Task *before, const char *task_id);
void history_undo(History *history, Store *store, char **parts, int nparts);

void cmd_add(Store *store, History *history, char **parts, int nparts);
void cmd_update(Store *store, History *history, char **parts, int nparts);
void cmd_delete(Store *store, History *history, char **parts, int nparts);
void cmd_progress(Store *store, History *history, char **parts, int nparts);
void cmd_list(Store *store, char **parts, int nparts);
int ranking_order(Store *store, Task **output);
void cmd_rank(Store *store, char **parts, int nparts);
void cmd_schedule(Store *store, char **parts, int nparts);
void cmd_stats(Store *store, char **parts, int nparts);
void dispatch(Store *store, History *history, char **parts, int nparts);

#endif
