#ifndef P206_CHORD_COMMON_H
#define P206_CHORD_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_EVENTS 256
#define MAX_ARGS 10
#define MAX_HISTORY 64
#define MAX_OUT 64
#define LINE_CAP 192
#define LINE_BUF 1024

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_EXISTS,
    ST_NO_HISTORY,
    ST_SYNTAX
} StatusCode;

typedef struct {
    char key[24];
    char value[48];
} KeyValue;

typedef struct {
    int count;
    KeyValue items[MAX_ARGS];
} ArgList;

typedef struct {
    bool is_empty;
    bool valid;
    char command[24];
    ArgList args;
} ParsedLine;

typedef struct {
    int64_t id;
    char chord[8];
    char quality[12];
    int64_t beats;
    int64_t velocity;
} Event;

typedef struct {
    Event items[MAX_EVENTS];
    int count;
} Registry;

typedef struct {
    Registry snapshots[MAX_HISTORY];
    int count;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} Engine;

typedef struct {
    StatusCode status;
    int count;
    char lines[MAX_OUT][LINE_CAP];
} Outcome;

ParsedLine lex_decode(const char *raw);
bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
const char *lex_get(const ArgList *args, const char *key);
bool lex_has(const ArgList *args, const char *key);

StatusCode dom_token(const char *field, const char *value, char *out, size_t cap);
StatusCode dom_number(const char *field, const char *text, int64_t *out);
StatusCode dom_build(const ArgList *args, Event *out);
StatusCode dom_patch(const Event *base, const ArgList *patch, Event *out);
void dom_fields(const Event *event, char *buf, size_t cap);
void dom_render(const Event *event, char *buf, size_t cap);

void reg_init(Registry *registry);
int reg_find(const Registry *registry, int64_t event_id);
bool reg_contains(const Registry *registry, int64_t event_id);
bool reg_get(const Registry *registry, int64_t event_id, Event *out);
bool reg_add(Registry *registry, const Event *event);
bool reg_replace(Registry *registry, const Event *event);
bool reg_remove(Registry *registry, int64_t event_id);
int reg_count(const Registry *registry);
int64_t reg_total_beats(const Registry *registry);
int reg_ordered(const Registry *registry, Event *out);
void reg_snapshot(const Registry *registry, Registry *out);
void reg_restore(Registry *registry, const Registry *snapshot);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const Registry *registry);
int jrn_available(const Journal *journal);
void jrn_rollback(Registry *registry, Journal *journal, int64_t steps, Outcome *out);

void ops_init(Engine *engine);
void ops_add(Engine *engine, const ArgList *args, Outcome *out);
void ops_update(Engine *engine, const ArgList *args, Outcome *out);
void ops_remove(Engine *engine, const ArgList *args, Outcome *out);
void ops_inspect(Engine *engine, const ArgList *args, Outcome *out);
void ops_rollback(Engine *engine, const ArgList *args, Outcome *out);

void srch_filter(const Event *events, int count, const ArgList *args, Outcome *out);
void met_report(const Event *events, int count, Outcome *out);

const char *status_text(StatusCode status);
void out_error(Outcome *out, StatusCode status);
void out_ok(Outcome *out);
void out_line(Outcome *out, const char *line);

#endif
