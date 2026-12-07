#ifndef COMMON_H
#define COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ARGS 12
#define MAX_TOKEN 48
#define MAX_ID 17
#define MAX_NAME 21
#define MAX_KIND 12
#define KIND_COUNT 6
#define MAX_CMD 16

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char cmd[MAX_CMD];
    char args[MAX_ARGS][MAX_TOKEN];
    int argc;
} Tokens;

extern const char *const KIND_NAMES[KIND_COUNT];

bool lex_line(const char *line, Tokens *out, const char **err);
bool lex_int(const char *raw, int64_t low, int64_t high, int64_t *out, const char **err);
bool lex_id(const char *raw, char *out, const char **err);
bool lex_name(const char *raw, char *out, const char **err);
bool lex_kind(const char *raw, char *out, const char **err);
bool lex_flag(const char *raw, int64_t *out, const char **err);

typedef struct {
    char id[MAX_ID];
    char name[MAX_NAME];
    char kind[MAX_KIND];
    int64_t orbit;
    int64_t mass;
    int64_t hazard;
} Body;

bool dom_build_body(const Tokens *tok, Body *out, const char **err);
bool dom_field(const char *field, const char **err);
bool dom_field_value(const char *field, const char *raw, char *text, int64_t *num,
                     bool *is_text, const char **err);
char dom_tier(int64_t hazard);
int64_t dom_score(const Body *body);
void dom_row(const Body *body, char *buf, size_t size);
void dom_line(const Body *body, char *buf, size_t size);

typedef struct {
    Body *items;
    int count;
    int cap;
    int64_t counts[KIND_COUNT];
} Registry;

void reg_init(Registry *reg);
void reg_free(Registry *reg);
bool reg_add(Registry *reg, const Body *body);
void reg_replace(Registry *reg, const Body *body);
bool reg_remove(Registry *reg, const char *id, Body *out);
const Body *reg_find(const Registry *reg, const char *id);
int reg_kind_index(const char *kind);
int64_t reg_kind_count(const Registry *reg, int index);

enum { JRN_ADD = 0, JRN_MODIFY = 1, JRN_DELETE = 2 };

typedef struct {
    int action;
    char id[MAX_ID];
    bool has_before;
    bool has_after;
    Body before;
    Body after;
} Entry;

typedef struct {
    Entry *items;
    int count;
    int cap;
} Journal;

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_record(Journal *journal, int action, const char *body_id,
                const Body *before, const Body *after);
int jrn_revisions(const Journal *journal);
int jrn_revisions_for(const Journal *journal, const char *body_id);
bool jrn_rollback(Journal *journal, Registry *reg, int64_t steps, int64_t *remaining);

typedef struct {
    Registry reg;
    Journal jrn;
} Engine;

void ops_init(Engine *engine);
void ops_free(Engine *engine);
bool ops_handle(Engine *engine, const Tokens *tok);

bool srch_filter(const Registry *reg, const Tokens *tok);
bool srch_leaderboard(const Registry *reg, const Tokens *tok);

const char *met_grade(int64_t bp);
typedef struct {
    int64_t count;
    int64_t avg_hazard;
    int64_t median_orbit;
    int64_t p90_hazard;
} Stats;

Stats met_compute(const Body *vals, int count);
void met_report(const Registry *reg);

#endif
