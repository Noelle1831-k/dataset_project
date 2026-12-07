#ifndef TRAFFIC_COMMON_H
#define TRAFFIC_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_FIELDS 12
#define REG_MAX_ROWS 512
#define NODE_MAX 512
#define TEXT_MAX 512

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_RANGE,
    ST_NOT_FOUND,
    ST_DUPLICATE,
    ST_EMPTY,
    ST_NO_ROUTE,
    ST_SYNTAX
} StatusCode;

typedef struct {
    char key[24];
    char value[48];
} Field;

typedef struct {
    char verb[16];
    Field fields[LEX_MAX_FIELDS];
    int nfields;
} ParsedLine;

typedef struct {
    char sid[25];
    char a[17];
    char b[17];
    char cls[4];
    int64_t length;
    int64_t flow;
    int64_t accidents;
    int64_t quality;
} Segment;

typedef struct {
    Segment *items;
    int count;
    int cap;
    int64_t rev;
} Registry;

typedef struct {
    Segment *segs;
    int count;
    int64_t rev;
} Snapshot;

typedef struct {
    Snapshot *snaps;
    int count;
    int cap;
} JournalLog;

typedef struct {
    Registry reg;
    JournalLog journal;
} OperationEngine;

/* --- lexer --------------------------------------------------------------- */
const char *st_text(StatusCode status);
const Field *lex_find(const ParsedLine *parsed, const char *key);
StatusCode lex_parse_line(const char *line, ParsedLine *out);
StatusCode lex_int(const ParsedLine *parsed, const char *key, int64_t low,
                   int64_t high, bool required, int64_t fallback, int64_t *out);
StatusCode lex_name(const ParsedLine *parsed, const char *key, bool node,
                    char *out, size_t cap);
StatusCode lex_enum(const ParsedLine *parsed, const char *key,
                    const char *const *allowed, int nallowed, bool required,
                    const char *fallback, char *out, size_t cap);

/* --- domain -------------------------------------------------------------- */
int64_t dom_idiv(int64_t numerator, int64_t denominator);
int64_t dom_speed(const Segment *seg);
int64_t dom_travel_time(const Segment *seg);
int64_t dom_weight(const Segment *seg, const char *pref);
bool dom_congested(const Segment *seg);
StatusCode dom_build(const char *sid, const char *a, const char *b,
                     const char *cls, int64_t length, int64_t quality,
                     Segment *out);
void dom_render(const Segment *seg, char *out, size_t cap);
Segment dom_copy(const Segment *seg);

/* --- registry ------------------------------------------------------------ */
void reg_init(Registry *reg);
void reg_free(Registry *reg);
Segment *reg_find(Registry *reg, const char *sid);
StatusCode reg_put(Registry *reg, const Segment *seg);
bool reg_drop(Registry *reg, const char *sid);
int reg_count(const Registry *reg);
int reg_ordered(const Registry *reg, Segment *out, int cap);
int64_t reg_bump(Registry *reg);
StatusCode reg_snapshot(const Registry *reg, Snapshot *out);
void reg_restore(Registry *reg, const Snapshot *snap);
void snap_free(Snapshot *snap);

/* --- journal ------------------------------------------------------------- */
void jrn_init(JournalLog *journal);
void jrn_free(JournalLog *journal);
void jrn_record(JournalLog *journal, Snapshot *snap);
int64_t jrn_depth(const JournalLog *journal);
bool jrn_can_rewind(const JournalLog *journal, int64_t steps);
Snapshot *jrn_rewind(JournalLog *journal, int64_t steps);

/* --- operations ---------------------------------------------------------- */
void ops_init(OperationEngine *engine);
void ops_free(OperationEngine *engine);
StatusCode ops_commit(OperationEngine *engine);
StatusCode ops_register(OperationEngine *engine, const ParsedLine *parsed,
                        char *out, size_t cap);
StatusCode ops_update(OperationEngine *engine, const ParsedLine *parsed,
                      char *out, size_t cap);
StatusCode ops_remove(OperationEngine *engine, const ParsedLine *parsed,
                      char *out, size_t cap);
StatusCode ops_inspect(OperationEngine *engine, const ParsedLine *parsed,
                       char *out, size_t cap);
StatusCode ops_rollback(OperationEngine *engine, const ParsedLine *parsed,
                        char *out, size_t cap);

/* --- search -------------------------------------------------------------- */
StatusCode srch_filter(const Registry *reg, const ParsedLine *parsed,
                       Segment *rows, int cap, int *matched, int *kept);
StatusCode srch_route(const Registry *reg, const char *src, const char *dst,
                      const char *pref, int64_t *cost, int64_t *hops,
                      char *path, size_t cap);

/* --- metrics ------------------------------------------------------------- */
int64_t met_lower_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int64_t num,
                       int64_t den);
StatusCode met_report(const Registry *reg, char *out, size_t cap);

#endif /* TRAFFIC_COMMON_H */
