#ifndef P052_COMMON_H
#define P052_COMMON_H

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

#define OPT_MAX 8
#define OPT_KEY_MAX 16
#define OPT_VALUE_MAX 24
#define OUT_MAX_LINES 10
#define OUT_LINE_MAX 192

typedef int64_t i64;

typedef enum {
    ST_OK = 0, ST_SYNTAX, ST_BAD_ARG, ST_DUP, ST_NOT_FOUND,
    ST_FUEL, ST_CREDITS, ST_HULL, ST_ROLLBACK, ST_STATE
} StatusCode;

typedef struct {
    char key[OPT_KEY_MAX];
    char value[OPT_VALUE_MAX];
} Option;

typedef struct {
    char command[16];
    Option options[OPT_MAX];
    int count;
} Parsed;

typedef struct {
    char lines[OUT_MAX_LINES][OUT_LINE_MAX];
    int count;
} Output;

typedef struct {
    const char *name;
    i64 dist;
    i64 base;
} Body;

typedef struct {
    char mid[9];
    char at[12];
    i64 fuel;
    i64 fuel_max;
    i64 hull;
    i64 hull_max;
    i64 credits;
    i64 lab;
    i64 science;
    i64 scans;
    i64 alerts;
} Mission;

typedef struct {
    Mission *items;
    size_t count;
    size_t capacity;
} Registry;

typedef struct {
    Mission *rows;
    size_t count;
} Frame;

typedef struct {
    Frame *frames;
    size_t depth;
    size_t capacity;
} Journal;

typedef struct {
    Registry *reg;
    Journal *jrn;
} Engine;

typedef enum {
    SORT_SCIENCE = 0, SORT_FUEL, SORT_HULL, SORT_ID
} SortKey;

typedef struct {
    i64 count;
    i64 total;
    i64 mean;
    i64 median;
    i64 maximum;
} Summary;

extern const Body BODIES[];
extern const size_t BODY_COUNT;
extern const char *const BODY_NAMES[];
extern const char *const MODE_NAMES[];
extern const size_t MODE_COUNT;
extern const char *const UPGRADE_NAMES[];
extern const size_t UPGRADE_COUNT;
extern const i64 UPGRADE_COSTS[];

const Option *lex_option(const Parsed *parsed, const char *key);
StatusCode lex_tokenize(const char *line, Parsed *parsed);
StatusCode lex_allow_only(const Parsed *parsed, const char *const *allowed, size_t count);
StatusCode lex_int(const Parsed *parsed, const char *key, i64 low, i64 high,
                   i64 fallback, bool has_fallback, i64 *out);
StatusCode lex_text(const Parsed *parsed, const char *key, size_t maximum, const char **out);
StatusCode lex_enum(const Parsed *parsed, const char *key, const char *const *allowed,
                    size_t count, size_t maximum, const char **out);
StatusCode lex_mission_id(const Parsed *parsed, char out[9]);

const Body *dom_body(const char *name);
i64 dom_route_cost(const char *origin, const char *target);
i64 dom_scan_gain(const char *body, const char *mode, i64 lab);
i64 dom_deep_damage(const char *body);
void dom_init_mission(Mission *mission, const char *mid, const char *at,
                      i64 fuel, i64 hull, i64 credits);

void reg_init(Registry *registry);
bool reg_add(Registry *registry, const Mission *mission);
Mission *reg_find(Registry *registry, const char *mid);
const Mission *reg_find_const(const Registry *registry, const char *mid);
size_t reg_count(const Registry *registry);
Mission *reg_snapshot(const Registry *registry, size_t *count);
bool reg_restore(Registry *registry, const Mission *rows, size_t count);
void reg_free(Registry *registry);

void jrn_init(Journal *journal);
bool jrn_record(Journal *journal, Mission *rows, size_t count);
size_t jrn_depth(const Journal *journal);
bool jrn_can_rollback(const Journal *journal, size_t steps);
bool jrn_rollback(Journal *journal, Registry *registry, size_t steps);
void jrn_free(Journal *journal);

StatusCode ops_init(Engine *engine, const Parsed *parsed, Output *output);
StatusCode ops_move(Engine *engine, const Parsed *parsed, Output *output);
StatusCode ops_scan(Engine *engine, const Parsed *parsed, Output *output);
StatusCode ops_upgrade(Engine *engine, const Parsed *parsed, Output *output);
StatusCode ops_rollback(Engine *engine, const Parsed *parsed, Output *output);

size_t srch_filter(const Mission *source, size_t count, const char *body,
                   Mission *out, size_t capacity);
size_t srch_rank(const Mission *source, size_t count, SortKey key, bool descending,
                 size_t top, Mission *out, size_t capacity);

void met_summarize(const Mission *missions, size_t count, Summary *summary);
void met_add_summary(Output *output, const Summary *summary);
void met_add_mission(Output *output, const Mission *mission);
void met_add_rank(Output *output, size_t place, const Mission *mission);
void out_add(Output *output, const char *format, ...);
void out_print(const Output *output);
const char *status_code(StatusCode status);

#endif
