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

#define LEX_MAX_TOKENS 16
#define ID_CAP 25
#define FIELD_CAP 16
#define REG_CAP 512
#define JOURNAL_CAP 128
#define LINE_CAP 1024
#define FILTER_SHOWN_CAP 50

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_SYNTAX, ST_BAD_FIELD, ST_BAD_TIER, ST_RANGE,
    ST_BAD_STATE, ST_DUP, ST_NOT_FOUND, ST_STATE, ST_LIMIT, ST_NOOP,
    ST_EMPTY, ST_CMD
} StatusCode;

typedef enum { DOM_OPEN = 0, DOM_ACTIVE, DOM_VERIFIED, DOM_REMOVED } DomState;

typedef struct {
    char id[ID_CAP];
    char field[FIELD_CAP];
    int tier;
    int state;
    int64_t score;
    int64_t samples;
    int64_t runs;
    int revision;
    int active;
} Entity;

typedef struct {
    Entity items[REG_CAP];
    int count;
} Registry;

typedef struct {
    Entity stack[REG_CAP][JOURNAL_CAP];
    int depth[REG_CAP];
} Journal;

typedef struct {
    Registry reg;
    Journal journal;
} Engine;

typedef struct {
    bool has_field;
    bool has_state;
    char field[FIELD_CAP];
    char state[FIELD_CAP];
    int64_t min_score;
    int sort_mode;
    int limit;
} Query;

typedef struct {
    int total;
    int shown;
    Entity rows[FILTER_SHOWN_CAP];
} FilterResult;

typedef struct {
    int visible;
    int states[4];
    int64_t sum;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t max_score;
    int64_t min_score;
    int outliers;
} MetricReport;

int lex_tokenize(char *line, char *tokens[], int max_tokens);
bool lex_valid_id(const char *token);
bool lex_parse_int(const char *token, int64_t low, int64_t high, int64_t *out);
bool lex_known_command(const char *command);
const char *lex_error_name(StatusCode code);

bool dom_valid_field(const char *field);
int dom_field_weight(const char *field);
void dom_make(Entity *entity, const char *id, const char *field, int tier);
const char *dom_state_name(int state);
int dom_state_from_name(const char *name);
int dom_state_for_score(int64_t score);
int64_t dom_apply_run(Entity *entity, int64_t amount);

void reg_init(Registry *registry);
bool reg_add(Registry *registry, const Entity *entity);
Entity *reg_find(Registry *registry, const char *id);
int reg_index(const Registry *registry, const char *id);
void reg_put(Registry *registry, const Entity *entity);
int reg_visible_count(const Registry *registry);

void jrn_init(Journal *journal);
bool jrn_record(Journal *journal, Registry *registry, const Entity *entity);
bool jrn_restore(Journal *journal, Registry *registry, const char *id, Entity *out);
int jrn_depth(const Journal *journal, const Registry *registry, const char *id);

StatusCode ops_register(Registry *registry, const char *id, const char *field, int tier,
                         char *line, size_t cap);
StatusCode ops_run(Registry *registry, Journal *journal, const char *id, int64_t samples,
                   char *line, size_t cap);
StatusCode ops_update(Registry *registry, Journal *journal, const char *id, int tier,
                      char *line, size_t cap);
StatusCode ops_remove(Registry *registry, Journal *journal, const char *id,
                      char *line, size_t cap);
StatusCode ops_rollback(Registry *registry, Journal *journal, const char *id,
                        char *line, size_t cap);

StatusCode srch_build_query(const char *tokens[], int n, Query *query);
int srch_filter(Registry *registry, const Query *query, FilterResult *result);
int srch_format_row(const Entity *entity, char *line, size_t cap);

void met_calculate(Registry *registry, MetricReport *report);
void met_render(const MetricReport *report, char *text, size_t cap);
#endif
