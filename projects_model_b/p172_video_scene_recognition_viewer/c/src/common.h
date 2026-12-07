#ifndef SCENE_COMMON_H
#define SCENE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_LIMIT 32
#define LABEL_LIMIT 24
#define MAX_TOKEN_COUNT 20
#define MAX_TOKEN_LENGTH 96
#define MAX_FIELDS 12

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_DUPLICATE,
    ST_NOT_FOUND,
    ST_RANGE,
    ST_EMPTY,
    ST_COMMAND
} StatusCode;

typedef enum { SORT_START = 0, SORT_SCORE, SORT_ID } SortMode;

typedef struct {
    char ident[ID_LIMIT + 1];
    int64_t start;
    int64_t end;
    int64_t score;
    char label[LABEL_LIMIT + 1];
} Scene;

typedef struct {
    char ident[ID_LIMIT + 1];
    int64_t start;
    int64_t end;
    int64_t score;
    char label[LABEL_LIMIT + 1];
} SceneRecord;

typedef struct {
    Scene *items;
    size_t count;
    size_t capacity;
} Registry;

typedef struct {
    SceneRecord *items;
    size_t count;
} RegistryState;

typedef struct {
    char items[MAX_TOKEN_COUNT][MAX_TOKEN_LENGTH];
    size_t count;
    bool overflow;
} TokenList;

typedef struct {
    char key[24];
    char value[MAX_TOKEN_LENGTH];
} Field;

typedef struct {
    Field items[MAX_FIELDS];
    int count;
    bool syntax_ok;
} FieldMap;

typedef struct {
    bool ok;
    char line[256];
} OpResult;

typedef struct {
    int64_t count;
    int64_t total_duration;
    int64_t mean_score;
    int64_t median_score;
    int64_t p90_score;
    int64_t outliers;
} ReportStats;

typedef struct {
    char action[16];
    RegistryState state;
} JournalFrame;

typedef struct {
    JournalFrame *frames;
    size_t count;
    size_t capacity;
} JournalLog;

void lex_tokenize(const char *line, TokenList *tokens);
bool lex_parse_fields(const TokenList *tokens, FieldMap *fields);
bool lex_parse_int(const char *text, int64_t *value);
bool lex_parse_bounded(const char *text, int64_t low, int64_t high, int64_t *value);
bool lex_valid_ident(const char *text, size_t limit);
const char *lex_upper(char *text);
bool fm_has(const FieldMap *fields, const char *key);
const char *fm_get(const FieldMap *fields, const char *key, const char *fallback);
bool lex_only_fields(const FieldMap *fields, const char **allowed, size_t count);
bool lex_exact_fields(const FieldMap *fields, const char **allowed, size_t count);

const char *dom_status_error(StatusCode status);
void dom_build_scene(Scene *scene, const char *ident, int64_t start, int64_t end,
                     int64_t score, const char *label);
StatusCode dom_validate_scene(const Scene *scene);
SceneRecord dom_scene_record(const Scene *scene);
Scene dom_scene_from_record(const char *ident, const SceneRecord *record);
const char *dom_score_band(int64_t score);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_add(Registry *registry, const Scene *scene);
bool reg_replace(Registry *registry, const Scene *scene);
bool reg_remove(Registry *registry, const char *ident);
Scene *reg_find(Registry *registry, const char *ident);
size_t reg_count(const Registry *registry);
int64_t reg_total_duration(const Registry *registry);
bool reg_snapshot(const Registry *registry, RegistryState *state);
void reg_restore(Registry *registry, const RegistryState *state);
void reg_state_free(RegistryState *state);

void jrn_init(JournalLog *journal);
void jrn_free(JournalLog *journal);
void jrn_record(JournalLog *journal, const char *action, const Registry *registry);
size_t jrn_depth(const JournalLog *journal);
int jrn_rewind(JournalLog *journal, Registry *registry, int64_t steps);
const char *jrn_last_action(const JournalLog *journal);

bool ops_handle(Registry *registry, JournalLog *journal, const char *command,
                const FieldMap *fields, OpResult *result);

int srch_compare(const Scene *left, const Scene *right, SortMode mode);
bool srch_filter(const Scene *items, size_t count, int64_t low, int64_t high,
                 const char *label, SortMode mode, bool descending, Scene **out,
                 size_t *out_count);
bool srch_leaderboard(const Scene *items, size_t count, size_t limit, Scene **out,
                      size_t *out_count);

void met_format_scene(char *buffer, size_t capacity, const char *prefix, const Scene *scene);
void met_print_scene(const char *prefix, const Scene *scene);
int64_t met_median(const int64_t *scores, size_t count);
int64_t met_percentile_90(const int64_t *scores, size_t count);
ReportStats met_summarize(const Scene *scenes, size_t count);
void met_print_report(const ReportStats *stats);

#endif
