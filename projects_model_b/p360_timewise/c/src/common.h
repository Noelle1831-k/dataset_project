#ifndef TIMEWISE_COMMON_H
#define TIMEWISE_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define TW_MAX_TASKS 512
#define TW_MAX_ARGS 8
#define TW_TOKEN 64
#define TW_ID 16
#define TW_TITLE 24
#define TW_KEY 17
#define TW_TITLE_KEY 25

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_SYNTAX,
    ST_EXISTS, ST_RANGE, ST_UNKNOWN
} StatusCode;

typedef struct {
    char id[TW_KEY];
    char title[TW_TITLE_KEY];
    int priority;
    int64_t estimate;
    int64_t spent;
} Task;

typedef struct {
    Task tasks[TW_MAX_TASKS];
    int count;
} TaskRegistry;

typedef struct {
    Task tasks[TW_MAX_TASKS];
    int count;
} Snapshot;

typedef struct {
    char label[24];
    Snapshot image;
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    int count;
    int capacity;
} JournalLog;

typedef struct {
    char verb[16];
    char args[TW_MAX_ARGS][TW_TOKEN];
    int argc;
} Line;

typedef struct {
    TaskRegistry *registry;
    JournalLog *journal;
} OpsEngine;

StatusCode lex_line(const char *raw, Line *line);
StatusCode lex_int(const char *token, int64_t low, int64_t high, int64_t *value);
StatusCode lex_name(const char *token, size_t limit);
StatusCode lex_status(const char *token, bool allow_all, char *out);
bool lex_arity(const Line *line, int expected);

const char *dom_status(const Task *task);
int64_t dom_progress(const Task *task);
int64_t dom_remaining(const Task *task);
void dom_init(Task *task, const char *id, const char *title, int priority, int64_t estimate);

void reg_init(TaskRegistry *registry);
bool reg_add(TaskRegistry *registry, const Task *task);
Task *reg_get(TaskRegistry *registry, const char *id);
bool reg_remove(TaskRegistry *registry, const char *id);
void reg_snapshot(const TaskRegistry *registry, Snapshot *snapshot);
void reg_restore(TaskRegistry *registry, const Snapshot *snapshot);
int reg_count_status(const TaskRegistry *registry, const char *status);
void reg_totals(const TaskRegistry *registry, int64_t *estimate, int64_t *spent);

bool jrn_init(JournalLog *journal);
void jrn_free(JournalLog *journal);
bool jrn_record(JournalLog *journal, const Snapshot *snapshot, const char *label);
int jrn_size(const JournalLog *journal);
StatusCode jrn_rollback(JournalLog *journal, TaskRegistry *registry, int amount,
                        int *remaining);

StatusCode ops_register(OpsEngine *engine, const char *id, const char *title,
                        int priority, int64_t estimate, char *out, size_t size);
StatusCode ops_update(OpsEngine *engine, const char *id, int priority, int64_t estimate,
                      char *out, size_t size);
StatusCode ops_progress(OpsEngine *engine, const char *id, int64_t minutes,
                        char *out, size_t size);
StatusCode ops_remove(OpsEngine *engine, const char *id, char *out, size_t size);
StatusCode ops_rollback(OpsEngine *engine, int amount, char *out, size_t size);

int srch_filter(const TaskRegistry *registry, const char *status, int low, int high,
                int limit, const Task *selected[], int capacity);
int64_t met_median_priority(const TaskRegistry *registry);
int64_t met_percentile90(const TaskRegistry *registry);
void met_render_report(const TaskRegistry *registry, char *out, size_t size);
void met_render_task(const Task *task, char *out, size_t size);

#endif
