#ifndef SECURECAM_COMMON_H
#define SECURECAM_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <stdarg.h>

#define SC_ID_SIZE 17
#define SC_ZONE_SIZE 13
#define SC_MAX_RISK 1000
#define SC_ALERT_LEVEL 100
#define SC_MAX_TOKENS 64
#define SC_MAX_OUTPUT 64
#define SC_LINE_SIZE 512
#define SC_HISTORY_LIMIT 200

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_RANGE,
    ST_INTERNAL
} StatusCode;

typedef enum {
    CAM_ONLINE = 0,
    CAM_OFFLINE,
    CAM_TAMPERED
} CameraStatus;

typedef enum {
    KIND_MOTION = 0,
    KIND_NETWORK,
    KIND_ACCESS,
    KIND_TAMPER
} CameraKind;

typedef struct {
    char id[SC_ID_SIZE];
    char zone[SC_ZONE_SIZE];
    int priority;
    CameraStatus status;
    int64_t load;
    int64_t events;
    int64_t alerts;
} Camera;

typedef struct {
    Camera *items;
    size_t count;
    int64_t total_events;
    int64_t total_alerts;
} Snapshot;

typedef struct {
    Camera *items;
    size_t count;
    size_t capacity;
    int64_t total_events;
    int64_t total_alerts;
} Registry;

typedef struct {
    char action[16];
    Snapshot state;
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    char *tokens[SC_MAX_TOKENS];
    int count;
    bool overflow;
} TokenList;

typedef struct {
    char lines[SC_MAX_OUTPUT][SC_LINE_SIZE];
    int count;
} OutBuf;

typedef struct {
    char key[16];
    char value[256];
} KeyValue;

typedef struct {
    int64_t online;
    int64_t offline;
    int64_t tampered;
} StateCounts;

typedef struct {
    Registry registry;
    Journal journal;
} OpsEngine;

/* lexer */
void lex_split(char *line, TokenList *out);
void lex_upper(const char *source, char *dest, size_t capacity);
bool lex_parse_int(const char *token, int64_t *value);
bool lex_clean_id(const char *token, char out[SC_ID_SIZE]);
bool lex_clean_zone(const char *token, char out[SC_ZONE_SIZE]);
bool lex_parse_kv(const char *token, KeyValue *out);

/* domain */
Camera dom_build_camera(const char *id, const char *zone, int priority);
int64_t dom_risk(const Camera *camera);
bool dom_normalize_status(const char *token, CameraStatus *status);
bool dom_normalize_kind(const char *token, CameraKind *kind);
const char *dom_status_text(CameraStatus status);
const char *dom_kind_text(CameraKind kind);
int64_t dom_event_delta(int64_t severity, CameraKind kind);
bool dom_is_high_risk(const Camera *camera);

/* registry */
void reg_init(Registry *registry);
void reg_free(Registry *registry);
Camera *reg_find(Registry *registry, const char *id);
const Camera *reg_find_const(const Registry *registry, const char *id);
bool reg_add(Registry *registry, const Camera *camera);
bool reg_remove(Registry *registry, const char *id);
size_t reg_size(const Registry *registry);
bool reg_snapshot(const Registry *registry, Snapshot *snapshot);
void reg_restore(Registry *registry, const Snapshot *snapshot);
StateCounts reg_state_counts(const Registry *registry);

/* journal */
void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, Snapshot *snapshot, const char *action);
size_t jrn_depth(const Journal *journal);
bool jrn_can_rollback(const Journal *journal, int steps);
int jrn_rollback(Journal *journal, Registry *registry, int steps);

/* search */
bool srch_matches(const Camera *camera, const char *zone, const char *status,
                  int64_t min_risk);
bool srch_before(const Camera *left, const Camera *right, const char *mode);
size_t srch_select(const Camera *items, size_t count, const char *zone,
                   const char *status, int64_t min_risk, const char *mode,
                   int top, Camera **out);

/* metrics and rendering */
int64_t met_mean(const int64_t *values, size_t count);
int64_t met_median(const int64_t *values, size_t count);
int64_t met_percentile(const int64_t *values, size_t count, int64_t pct);
bool met_format_camera(const Camera *camera, char *buffer, size_t capacity);
bool met_format_report(const Registry *registry, char *buffer, size_t capacity);
void out_reset(OutBuf *out);
void out_add(OutBuf *out, const char *format, ...);

/* operations */
void ops_init(OpsEngine *engine);
void ops_free(OpsEngine *engine);
StatusCode ops_dispatch(OpsEngine *engine, const char *command, int argc,
                        char **argv, OutBuf *out);

#endif
