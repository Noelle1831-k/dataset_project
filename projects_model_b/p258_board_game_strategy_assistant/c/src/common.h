#ifndef P258_COMMON_H
#define P258_COMMON_H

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

#define MAX_FIELDS 12
#define KEY_LEN 24
#define VALUE_LEN 80
#define ID_LEN 17
#define NAME_LEN 33
#define MAX_UNITS 64
#define MAX_HISTORY 512
#define OUT_CAP 8192

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef enum {
    US_ACTIVE = 0,
    US_ROUTED = 1
} UnitStatus;

typedef struct {
    char key[KEY_LEN];
    char value[VALUE_LEN];
} LexField;

typedef struct {
    char command[KEY_LEN];
    LexField fields[MAX_FIELDS];
    int count;
} LexLine;

typedef struct {
    char id[ID_LEN];
    char faction;
    int64_t x;
    int64_t y;
    int64_t power;
    int64_t supply;
    UnitStatus status;
} Unit;

typedef struct {
    char theater[NAME_LEN];
    int64_t target;
    bool initialized;
    int64_t mutations;
    Unit units[MAX_UNITS];
    int count;
} Snapshot;

typedef struct {
    Snapshot current;
} Registry;

typedef struct {
    Snapshot entries[MAX_HISTORY];
    int depth;
} JournalLog;

typedef struct {
    int64_t units;
    int64_t active;
    int64_t routed;
    int64_t total_power;
    int64_t mean_power;
    int64_t median_power;
    int64_t p90_power;
    int64_t control;
} Aggregate;

/* lexer.c */
bool lex_blank(const char *raw);
StatusCode lex_parse_line(const char *raw, LexLine *line, char *err);
const char *lex_get(const LexLine *line, const char *key);
const char *lex_require(const LexLine *line, const char *key, char *err);
StatusCode lex_required_int(const LexLine *line, const char *key,
                            int64_t low, int64_t high, int64_t *out, char *err);
StatusCode lex_optional_int(const LexLine *line, const char *key,
                            int64_t fallback, int64_t low, int64_t high,
                            int64_t *out, char *err);
StatusCode lex_required_id(const LexLine *line, const char *key,
                           char *dest, size_t cap, char *err);
StatusCode lex_required_token(const LexLine *line, const char *key,
                              char *dest, size_t cap, char *err);
bool lex_token_ok(const char *text);
bool lex_faction_ok(const char *text);
void lex_fail(char *err, const char *code);

/* domain.c */
Unit dom_make_unit(const char *id, char faction, int64_t x, int64_t y,
                   int64_t power, int64_t supply);
bool dom_can_act(const Unit *unit);
UnitStatus dom_status_for_power(int64_t power);
const char *dom_status_name(UnitStatus status);
int out_append(char *buf, size_t cap, const char *text);
void dom_unit_line(const Unit *unit, char *buf, size_t cap);

/* registry.c */
void reg_init(Registry *reg);
StatusCode reg_reset(Registry *reg, const char *theater, int64_t target);
StatusCode reg_add(Registry *reg, const Unit *unit);
Unit *reg_find(Registry *reg, const char *id);
const Unit *reg_find_const(const Registry *reg, const char *id);
bool reg_exists(const Registry *reg, const char *id);
int reg_count(const Registry *reg);
const Unit *reg_units(const Registry *reg);
void reg_snapshot(const Registry *reg, Snapshot *out);
void reg_restore(Registry *reg, const Snapshot *image);

/* journal.c */
void jrn_init(JournalLog *journal);
void jrn_clear(JournalLog *journal);
void jrn_record(JournalLog *journal, const char *label, const Snapshot *state);
int jrn_depth(const JournalLog *journal);
bool jrn_rewind(JournalLog *journal, int steps, Snapshot *out);

/* ops.c */
StatusCode ops_init(Registry *reg, JournalLog *journal, const LexLine *line,
                    char *out, size_t cap, char *err);
StatusCode ops_deploy(Registry *reg, JournalLog *journal, const LexLine *line,
                      char *out, size_t cap, char *err);
StatusCode ops_move(Registry *reg, JournalLog *journal, const LexLine *line,
                    char *out, size_t cap, char *err);
StatusCode ops_engage(Registry *reg, JournalLog *journal, const LexLine *line,
                      char *out, size_t cap, char *err);
StatusCode ops_rollback(Registry *reg, JournalLog *journal, const LexLine *line,
                        char *out, size_t cap, char *err);

/* search.c */
int srch_compare(const Unit *left, const Unit *right, const char *mode);
StatusCode srch_filter(const Registry *reg, const LexLine *line,
                       char *out, size_t cap, char *err);

/* metrics.c */
int64_t met_median(int64_t *values, int count);
int64_t met_percentile90(int64_t *values, int count);
void met_analyze(const Unit *units, int count, Aggregate *result);
StatusCode met_report(const Registry *reg, const LexLine *line,
                      char *out, size_t cap, char *err);

#endif
