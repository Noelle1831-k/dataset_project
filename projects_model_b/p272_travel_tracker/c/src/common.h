#ifndef TRAVEL_COMMON_H
#define TRAVEL_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_FIELDS 16
#define FIELD_KEY_MAX 24
#define FIELD_VALUE_MAX 64
#define TRIP_ID_MAX 24
#define TRIP_DEST_MAX 24
#define TRIP_ACTIVITY_MAX 16
#define REGISTRY_CAP 1024
#define JOURNAL_CAP 1024
#define LINE_CAP 4096

typedef enum { ST_OK = 0, ST_BAD_CMD, ST_SYNTAX, ST_DUP_FIELD, ST_MISSING_ARG,
               ST_BAD_ARG, ST_BAD_INT, ST_RANGE, ST_EXISTS, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct { char key[FIELD_KEY_MAX + 1]; char value[FIELD_VALUE_MAX + 1]; } Field;

typedef struct {
    char name[16];
    Field fields[MAX_FIELDS];
    int count;
    StatusCode error;
} Command;

typedef struct {
    char id[TRIP_ID_MAX + 1];
    char dest[TRIP_DEST_MAX + 1];
    int64_t year, days, cost, rating, photos;
    char activity[TRIP_ACTIVITY_MAX + 1];
} Trip;

const char *lex_status_code(StatusCode status);
int lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
int lex_parse_word(const char *text, size_t max_len, char *out);
int lex_parse_line(const char *raw, Command *command);
const Field *lex_find(const Field *fields, int count, const char *key);

extern const char *const dom_activities[5];
extern const char *const dom_trip_fields[8];
StatusCode dom_build_trip(const Field *fields, int count, Trip *trip);
StatusCode dom_apply_changes(const Trip *trip, const Field *fields, int count, Trip *updated);
const char *dom_status(const Trip *trip);

typedef struct { Trip trips[REGISTRY_CAP]; int count; } Registry;
void reg_init(Registry *registry);
Trip *reg_get(Registry *registry, const char *id);
const Trip *reg_get_const(const Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, const Trip *trip);
int reg_remove(Registry *registry, const char *id, Trip *removed);
void reg_replace(Registry *registry, const Trip *trip);
void reg_restore(Registry *registry, const char *id, const Trip *snapshot);
int reg_all(const Registry *registry, Trip *out);
int reg_count(const Registry *registry);

typedef struct {
    char kind[8];
    char id[TRIP_ID_MAX + 1];
    bool has_snapshot;
    Trip snapshot;
} JournalEntry;

typedef struct { JournalEntry entries[JOURNAL_CAP]; int depth; } Journal;
void jrn_init(Journal *journal);
void jrn_record_add(Journal *journal, const Trip *trip);
void jrn_record_update(Journal *journal, const Trip *before);
void jrn_record_remove(Journal *journal, const Trip *before);
StatusCode jrn_rollback(Registry *registry, Journal *journal, int steps);

typedef struct { Registry *registry; Journal *journal; } OperationEngine;
void ops_init(OperationEngine *engine, Registry *registry, Journal *journal);
StatusCode ops_add(OperationEngine *engine, const Command *command, char *message, size_t cap);
StatusCode ops_update(OperationEngine *engine, const Command *command, char *message, size_t cap);
StatusCode ops_remove(OperationEngine *engine, const Command *command, char *message, size_t cap);
StatusCode ops_rollback(OperationEngine *engine, const Command *command, char *message, size_t cap);

StatusCode srch_filter(const Trip *trips, int count, const Field *fields, int field_count,
                       Trip *out, int *out_count);
StatusCode srch_leaderboard(const Trip *trips, int count, const Field *fields, int field_count,
                            char *metric, size_t metric_cap, Trip *out, int *out_count);

int met_render_row(const Trip *trip, char *out, size_t cap);
int met_render_rank(int rank, const Trip *trip, const char *metric, char *out, size_t cap);
StatusCode met_report(const Trip *trips, int count, const Field *fields, int field_count,
                      char *out, size_t cap);
#endif
