#ifndef TRIP_PLANNER_COMMON_H
#define TRIP_PLANNER_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TOKEN 33
#define MAX_TOKENS 16
#define MODE_COUNT 6

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY,
               ST_EXISTS, ST_SYNTAX, ST_COMMAND } StatusCode;

typedef struct {
    char id[MAX_TOKEN];
    char origin[MAX_TOKEN];
    char destination[MAX_TOKEN];
    int64_t distance;
    int64_t duration;
    int64_t cost;
    int64_t transfers;
    char mode[16];
} Route;

typedef struct {
    int has_distance, has_duration, has_cost, has_transfers, has_mode;
    int64_t distance, duration, cost, transfers;
    char mode[16];
} RouteUpdate;

typedef struct {
    Route *items;
    size_t count;
    size_t capacity;
} Registry;

typedef struct {
    int had_before;
    Route before;
    Route after;
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    size_t count;
    size_t capacity;
} JournalLog;

typedef struct {
    Registry registry;
    JournalLog journal;
} OperationEngine;

extern const char *const MODE_NAMES[MODE_COUNT];
int dom_mode_valid(const char *mode);
int64_t dom_mode_penalty(const char *mode);
int64_t dom_score(const Route *route);
int lex_split(const char *line, char tokens[][MAX_TOKEN], int limit);
int lex_identifier(const char *token);
StatusCode lex_integer(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode dom_parse_route(char tokens[][MAX_TOKEN], int count, Route *out);
StatusCode dom_parse_update(char tokens[][MAX_TOKEN], int count, RouteUpdate *out);
Route dom_apply_update(const Route *route, const RouteUpdate *fields);
StatusCode reg_init(Registry *registry);
void reg_free(Registry *registry);
int reg_find(const Registry *registry, const char *id);
int reg_contains(const Registry *registry, const char *id);
StatusCode reg_put(Registry *registry, const Route *route);
int reg_remove(Registry *registry, const char *id);
size_t reg_count(const Registry *registry);
int64_t reg_total_cost(const Registry *registry);
int64_t reg_total_duration(const Registry *registry);
int64_t reg_max_distance(const Registry *registry);
StatusCode jrn_init(JournalLog *journal);
void jrn_free(JournalLog *journal);
StatusCode jrn_record(JournalLog *journal, int had_before,
                      const Route *before, const Route *after);
size_t jrn_size(const JournalLog *journal);
int64_t jrn_rollback(JournalLog *journal, Registry *registry, int64_t steps);
void ops_init(OperationEngine *engine);
void ops_free(OperationEngine *engine);
void ops_register(OperationEngine *engine, char tokens[][MAX_TOKEN], int count);
void ops_update(OperationEngine *engine, char tokens[][MAX_TOKEN], int count);
void ops_remove(OperationEngine *engine, char tokens[][MAX_TOKEN], int count);
void ops_rollback(OperationEngine *engine, char tokens[][MAX_TOKEN], int count);
void srch_filter(const Registry *registry, char tokens[][MAX_TOKEN], int count);
void srch_plan(const Registry *registry, char tokens[][MAX_TOKEN], int count);
void met_render_route(const Route *route, char *buffer, size_t size);
void met_render_plan(int rank, const Route *route, char *buffer, size_t size);
int64_t met_median(int64_t *values, size_t count);
void met_report(const Registry *registry);
void cli_dispatch(OperationEngine *engine, const char *command,
                   char tokens[][MAX_TOKEN], int count);
#endif
