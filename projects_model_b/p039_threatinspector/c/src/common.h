#ifndef THREAT_INSPECTOR_COMMON_H
#define THREAT_INSPECTOR_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_RECORDS 1000
#define MAX_ARGS 13
#define MAX_TOKENS 14
#define MAX_SAFE_NUMBER 1000000
#define MAX_OUTPUT_LINES 128
#define MAX_OUTPUT_COL 320

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_ARGS,
    ST_ID,
    ST_NAME,
    ST_KIND,
    ST_SCORE,
    ST_VERDICT,
    ST_NOT_FOUND,
    ST_DUPLICATE,
    ST_RANGE,
    ST_CAPACITY,
    ST_UNKNOWN,
    ST_INTERNAL
} StatusCode;

typedef struct {
    char key[16];
    char value[64];
} ArgPair;

typedef struct {
    bool blank;
    char command[16];
    ArgPair args[MAX_ARGS];
    int argc;
} ParsedLine;

typedef struct {
    char id[33];
    char name[41];
    char kind[8];
    int64_t score;
    char verdict[11];
} ThreatRecord;

typedef struct {
    ThreatRecord records[MAX_RECORDS];
    int count;
    int kind_counts[3];
    int verdict_counts[4];
    int64_t alerts;
} Registry;

typedef struct {
    ThreatRecord *records;
    int count;
} Snapshot;

typedef struct {
    Snapshot *items;
    int len;
    int cap;
    int64_t mutations;
    int64_t rollbacks;
    int64_t restored;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} OperationEngine;

typedef struct {
    char lines[MAX_OUTPUT_LINES][MAX_OUTPUT_COL];
    int count;
} Output;

extern const char *const KIND_VALUES[];
extern const char *const VERDICT_VALUES[];
extern const char *const BAND_VALUES[];

const char *st_code(StatusCode status);
StatusCode lex_parse_line(const char *line, ParsedLine *out);
StatusCode lex_decode_int(const char *raw, int64_t *value);
StatusCode lex_require_keys(const ParsedLine *parsed,
                            const char *const allowed[],
                            const char *const required[]);
StatusCode lex_optional_int(const ParsedLine *parsed, const char *key,
                            int64_t fallback, int64_t *value);
StatusCode lex_enforce_arity(const char *command, const ParsedLine *parsed);

bool dom_valid_id(const char *value);
bool dom_valid_name(const char *value);
StatusCode dom_normalize_enum(const char *raw,
                              const char *const values[],
                              StatusCode bad_status,
                              char *out, size_t out_size);
const char *dom_risk_band(int64_t score);
const char *dom_action_for(const char *verdict);
bool dom_is_alert(const ThreatRecord *record);
StatusCode dom_build_record(const char *id, const char *name, const char *kind,
                            int64_t score, const char *verdict,
                            ThreatRecord *out);

void reg_init(Registry *reg);
int reg_count(const Registry *reg);
bool reg_contains(const Registry *reg, const char *id);
const ThreatRecord *reg_get(const Registry *reg, const char *id);
StatusCode reg_insert(Registry *reg, const ThreatRecord *record);
StatusCode reg_replace(Registry *reg, const ThreatRecord *record);
StatusCode reg_remove(Registry *reg, const char *id);
int reg_copy_ordered(const Registry *reg, ThreatRecord *out);
void reg_restore(Registry *reg, const ThreatRecord *records, int count);
StatusCode reg_snapshot(const Registry *reg, Snapshot *out);

void jrn_init(Journal *journal);
StatusCode jrn_capture(Journal *journal, const Registry *reg);
int jrn_depth(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t steps);
void jrn_destroy(Journal *journal);

void ops_init(OperationEngine *engine);
StatusCode ops_register(OperationEngine *engine, const ParsedLine *parsed,
                        char *message, size_t message_size);
StatusCode ops_update(OperationEngine *engine, const ParsedLine *parsed,
                      char *message, size_t message_size);
StatusCode ops_remove(OperationEngine *engine, const ParsedLine *parsed,
                      char *message, size_t message_size);
StatusCode ops_rollback(OperationEngine *engine, const ParsedLine *parsed,
                        char *message, size_t message_size);

void met_output_add(Output *out, const char *line);
StatusCode srch_filter(const Registry *reg, const ParsedLine *parsed,
                       Output *out);
StatusCode srch_leaderboard(const Registry *reg, const ParsedLine *parsed,
                            Output *out);
StatusCode met_render(const Registry *reg, Output *out);

#endif
