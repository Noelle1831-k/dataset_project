#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <errno.h>
#include <stdarg.h>

#define ID_CAP 33
#define MAX_TOKENS 24
#define DAY_MINUTES 1440
#define PRIORITY_MIN 0
#define PRIORITY_MAX 100
#define DURATION_MIN 1
#define DURATION_MAX 1440
#define REG_INITIAL 8
#define HISTORY_INITIAL 8

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_RANGE,
    ST_FIELD,
    ST_DUPLICATE,
    ST_NOT_FOUND,
    ST_CONFLICT,
    ST_STATE,
    ST_NO_HISTORY,
    ST_UNKNOWN_CMD,
    ST_INTERNAL
} StatusCode;

typedef enum { STATUS_PENDING = 0, STATUS_ACTIVE, STATUS_DONE } TaskStatus;
typedef enum { SORT_ID = 0, SORT_TITLE, SORT_PRIORITY, SORT_DURATION, SORT_START } SortKey;

typedef struct {
    char id[ID_CAP];
    char title[ID_CAP];
    int64_t priority;
    int64_t duration;
    TaskStatus status;
    int64_t start;
} Task;

typedef struct {
    Task *items;
    size_t count;
    size_t capacity;
} Registry;

typedef struct {
    Task *items;
    size_t count;
} Snapshot;

typedef struct {
    Snapshot *items;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    char *data;
    size_t length;
    size_t capacity;
} Buf;

typedef struct {
    bool has_status;
    TaskStatus status;
    int scheduled_mode;
    int64_t pmin;
    int64_t pmax;
    SortKey sort_key;
    bool descending;
    int64_t limit;
} FilterSpec;

void buf_init(Buf *buf);
void buf_clear(Buf *buf);
void buf_free(Buf *buf);
bool buf_append(Buf *buf, const char *text);
bool buf_appendf(Buf *buf, const char *format, ...);

const char *st_name(StatusCode code);
TaskStatus dom_status_from(const char *text);
const char *dom_status_text(TaskStatus status);
void dom_make_task(Task *task, const char *id, const char *title, int64_t priority, int64_t duration);
bool dom_scheduled(const Task *task);
int64_t dom_end(const Task *task);
bool dom_overlap(int64_t first_start, int64_t first_end, int64_t second_start, int64_t second_end);
bool dom_conflict(const Task *first, const Task *second);
void dom_render(const Task *task, Buf *out);

int lex_split(char *line, char **tokens, int maximum);
StatusCode lex_integer(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_id(const char *text, char *out);
StatusCode lex_title(const char *text, char *out);
StatusCode lex_status(const char *text, TaskStatus *out);
StatusCode lex_filter(char **tokens, int count, FilterSpec *spec);

StatusCode reg_init(Registry *registry);
void reg_free(Registry *registry);
size_t reg_count(const Registry *registry);
StatusCode reg_add(Registry *registry, const Task *task);
Task *reg_find(Registry *registry, const char *task_id);
StatusCode reg_put(Registry *registry, const Task *task);
bool reg_remove(Registry *registry, const char *task_id);
bool reg_has_conflict(const Registry *registry, const Task *task);
size_t reg_scheduled_count(const Registry *registry);
int64_t reg_scheduled_minutes(const Registry *registry);
StatusCode reg_snapshot(const Registry *registry, Snapshot *snapshot);
void snapshot_free(Snapshot *snapshot);
void reg_restore(Registry *registry, const Snapshot *snapshot);

StatusCode jrn_init(Journal *journal);
void jrn_free(Journal *journal);
size_t jrn_available(const Journal *journal);
StatusCode jrn_remember(Journal *journal, const Registry *registry);
StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t count);

StatusCode ops_register(Registry *registry, Journal *journal, const Task *task);
StatusCode ops_update_text(Registry *registry, Journal *journal, const char *task_id,
                           const char *field, const char *value);
StatusCode ops_update_number(Registry *registry, Journal *journal, const char *task_id,
                             const char *field, int64_t value);
StatusCode ops_schedule(Registry *registry, Journal *journal, const char *task_id, int64_t start);
StatusCode ops_remove(Registry *registry, Journal *journal, const char *task_id);
StatusCode ops_rollback(Registry *registry, Journal *journal, int64_t count);

StatusCode srch_filter(const Registry *registry, const FilterSpec *spec, Buf *out);
StatusCode srch_leaderboard(const Registry *registry, int64_t count, Buf *out);
StatusCode met_report(const Registry *registry, Buf *out);

int main(void);
