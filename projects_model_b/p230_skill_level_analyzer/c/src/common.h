#ifndef SKILL_ANALYZER_COMMON_H
#define SKILL_ANALYZER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_SKILLS 256
#define MAX_JOURNAL 100
#define MAX_TOKENS 10
#define MAX_KEY 24
#define MAX_VALUE 64
#define MAX_ID 25
#define MAX_COMMAND 16
#define MAX_TOKEN 128
#define OUT_MAX 128
#define OUT_WIDTH 512

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_CONFLICT,
    ST_NO_HISTORY,
    ST_SYNTAX,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char id[MAX_ID];
    int64_t attr;
    int64_t complexity;
    int64_t progression;
} Skill;

typedef struct {
    Skill items[MAX_SKILLS];
    int count;
} Registry;

typedef struct {
    Skill items[MAX_SKILLS];
    int count;
} Snapshot;

typedef struct {
    char label[16];
    Snapshot state;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
    int limit;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

typedef struct {
    char id[MAX_ID];
    bool has_attr;
    bool has_complexity;
    bool has_progression;
    int64_t attr;
    int64_t complexity;
    int64_t progression;
} DecodedSkill;

typedef struct {
    char command[MAX_COMMAND];
    char keys[MAX_TOKENS][MAX_KEY];
    char values[MAX_TOKENS][MAX_VALUE];
    int count;
    StatusCode status;
} LexedLine;

typedef struct {
    int ready;
    int training;
    int blocked;
} Bands;

typedef struct {
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t maximum;
    int64_t minimum;
    int64_t outliers;
} Stats;

typedef struct {
    char lines[OUT_MAX][OUT_WIDTH];
    int count;
} Output;

bool lex_parse(const char *line, LexedLine *out);
bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
bool lex_parse_slug(const char *text, char *out, size_t capacity);
const char *lex_value(const LexedLine *line, const char *key);
bool lex_only_keys(const LexedLine *line, const char *const allowed[], int allowed_count);
bool lex_decode_skill(const LexedLine *line, bool require_all, DecodedSkill *out);

int64_t dom_score(int64_t attr, int64_t complexity, int64_t progression);
int64_t dom_score_skill(const Skill *skill);
const char *dom_band(int64_t score);
bool dom_build(const char *id, int64_t attr, int64_t complexity,
               int64_t progression, Skill *out);
void dom_apply(const Skill *current, const DecodedSkill *fields, Skill *out);
void dom_render(const Skill *skill, char *line, size_t capacity);

void reg_init(Registry *registry);
int reg_count(const Registry *registry);
bool reg_exists(const Registry *registry, const char *id);
const Skill *reg_find(const Registry *registry, const char *id);
bool reg_add(Registry *registry, const Skill *skill);
bool reg_put(Registry *registry, const Skill *skill);
bool reg_remove(Registry *registry, const char *id);
void reg_snapshot(const Registry *registry, Snapshot *out);
void reg_restore(Registry *registry, const Snapshot *state);
Bands reg_bands(const Registry *registry);

void jrn_init(Journal *journal);
int jrn_depth(const Journal *journal);
void jrn_record(Journal *journal, const Registry *registry, const char *label);
bool jrn_rollback(Journal *journal, Registry *registry, int64_t steps);

StatusCode ops_register(OperationEngine *engine, const LexedLine *line,
                        char *message, size_t capacity);
StatusCode ops_update(OperationEngine *engine, const LexedLine *line,
                      char *message, size_t capacity);
StatusCode ops_remove(OperationEngine *engine, const LexedLine *line,
                      char *message, size_t capacity);
StatusCode ops_rollback(OperationEngine *engine, const LexedLine *line,
                        char *message, size_t capacity);

StatusCode srch_query(const Registry *registry, const LexedLine *line, Output *out);
StatusCode srch_leaderboard(const Registry *registry, const LexedLine *line,
                            Output *out);

Stats met_calculate(const int64_t *values, int count);
StatusCode met_report(const Registry *registry, Output *out);
void met_out_init(Output *out);
void met_out_add(Output *out, const char *line);

#endif
