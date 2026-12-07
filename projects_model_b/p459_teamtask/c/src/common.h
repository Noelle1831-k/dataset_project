#ifndef TEAMTASK_COMMON_H
#define TEAMTASK_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#define TOKEN_MAX 64
#define MAX_TOKENS 12
#define MAX_TASKS 512
#define MAX_RESULT 513
#define LINE_MAX_LEN 160
typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef struct {
    char id[33];
    char owner[33];
    int64_t priority;
    int64_t points;
    int64_t due;
    char status[8];
} Task;
typedef struct {
    char owner[33];
    int64_t done_count;
    int64_t done_points;
} RankRow;
typedef struct {
    char member[33];
    int64_t tasks, open, done, points, done_points, completion, median, p90;
} Summary;
typedef struct {
    Task *items;
    int64_t count;
    int64_t capacity;
} Registry;
typedef struct {
    Task *items;
    int64_t count;
} Snapshot;
typedef struct {
    Snapshot *items;
    int64_t count;
    int64_t capacity;
} Journal;
typedef struct {
    Registry *registry;
    Journal *journal;
} OpEngine;
typedef struct {
    char lines[MAX_RESULT][LINE_MAX_LEN];
    int64_t count;
    int stop;
} Result;
int lex_tokenize(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
int lex_integer(const char *token, int64_t *value);
int lex_bounded(const char *token, int64_t low, int64_t high, int64_t *value, char error[8]);
int lex_identifier(const char *token);
int lex_assignment(const char *token, char key[16], char value[TOKEN_MAX]);
int dom_valid_status(const char *status);
int dom_valid_transition(const char *current, const char *target);
Task dom_build_task(const char *id, const char *owner, int64_t priority, int64_t points, int64_t due);
void dom_render_task(const Task *task, char out[LINE_MAX_LEN]);
void reg_init(Registry *registry);
void reg_free(Registry *registry);
int reg_exists(const Registry *registry, const char *id);
Task *reg_fetch(Registry *registry, const char *id);
int reg_insert(Registry *registry, const Task *task);
int reg_remove(Registry *registry, const char *id);
int64_t reg_count(const Registry *registry);
int reg_snapshot(const Registry *registry, Snapshot *snapshot);
void snap_free(Snapshot *snapshot);
void reg_restore(Registry *registry, const Snapshot *snapshot);
void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
int jrn_record(Journal *journal, const Snapshot *snapshot);
int jrn_empty(const Journal *journal);
int jrn_rewind(Journal *journal, int64_t count, int64_t *actual, Snapshot *target);
void ops_init(OpEngine *engine, Registry *registry, Journal *journal);
void res_add(Result *result, const char *line);
void ops_create(OpEngine *engine, char args[][TOKEN_MAX], int n, Result *result);
void ops_update(OpEngine *engine, char args[][TOKEN_MAX], int n, Result *result);
void ops_remove(OpEngine *engine, char args[][TOKEN_MAX], int n, Result *result);
void ops_rollback(OpEngine *engine, char args[][TOKEN_MAX], int n, Result *result);
int srch_filter(const Registry *registry, const char *status, int64_t min_priority, Task out[], int max);
int srch_leaderboard(const Registry *registry, int64_t limit, RankRow out[], int max);
void met_dashboard(const Registry *registry, const char *owner, Summary *summary);
void met_dashboard_line(const Summary *summary, char out[LINE_MAX_LEN]);
void met_rank_line(int64_t position, const RankRow *row, char out[LINE_MAX_LEN]);
void met_count_line(int64_t count, char out[LINE_MAX_LEN]);
#endif
