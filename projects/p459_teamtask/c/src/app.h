#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 4096
#define MAX_MEMBERS 512
#define MAX_HISTORY 8192
#define ID_MAX 16
#define TITLE_MAX 128
#define OUT_MAX 65536

enum UndoKind {
    KIND_TASK_ADD = 1,
    KIND_MEMBER_ADD = 2,
    KIND_TASK_DEL = 3,
    KIND_ASSIGN = 4,
    KIND_LOG = 5,
    KIND_STATUS = 6
};

typedef struct {
    char id[ID_MAX];
    char title[TITLE_MAX];
    char assignee[ID_MAX];
    int priority;
    int deadline;
    int estimate;
    int logged;
    char status[8];
} Task;

typedef struct {
    char id[ID_MAX];
    char name[ID_MAX];
    int capacity;
} Member;

typedef struct {
    int kind;
    char id[ID_MAX];
    Task prev;
} UndoEntry;

typedef struct {
    Task tasks[MAX_TASKS];
    int task_count;
    Member members[MAX_MEMBERS];
    int member_count;
    UndoEntry history[MAX_HISTORY];
    int history_count;
    int now;
    int seq;
} Store;

void to_upper(char *text);
int parse_int(const char *text, int *out);
int in_range(int value, int low, int high);
int parse_status(const char *text, char *out);
int valid_id(const char *text);
int tokenize(char *line, char **tokens, int max_tokens);
void join_title(char **tokens, int start, int count, char *out, size_t out_size);
void copy_text(char *dst, size_t size, const char *src);
void append_text(char *out, size_t cap, const char *text);
void append_int(char *out, size_t cap, int value);

void init_store(Store *store);
int task_index(Store *store, const char *tid);
int member_index(Store *store, const char *mid);
Task *find_task(Store *store, const char *tid);
Member *find_member(Store *store, const char *mid);
void copy_task(Task *dst, const Task *src);
int progress_of(const Task *task);
void remove_task_at(Store *store, int index);
void remove_member_at(Store *store, int index);

void record_add(Store *store, int kind, const char *id);
void record_prev(Store *store, int kind, const char *id, const Task *prev);
void undo(Store *store, char *out);

void cmd_member(Store *store, char **args, int argc, char *out);
void cmd_task(Store *store, char **args, int argc, char *out);
void cmd_assign(Store *store, char **args, int argc, char *out);
void cmd_log(Store *store, char **args, int argc, char *out);
void cmd_status(Store *store, char **args, int argc, char *out);
void cmd_del(Store *store, char **args, int argc, char *out);

void cmd_list(Store *store, char **args, int argc, char *out);
void cmd_rank(Store *store, char **args, int argc, char *out);
void cmd_stats(Store *store, char **args, int argc, char *out);

#endif
