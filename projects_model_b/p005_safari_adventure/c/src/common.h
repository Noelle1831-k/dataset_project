#ifndef SAFARI_COMMON_H
#define SAFARI_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define SAFARI_MAX_ID 9999
#define SAFARI_MAX_COUNT 50
#define SAFARI_MAX_DISTANCE 99
#define SAFARI_MAX_RESOURCE 1000000

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    int64_t id;
    char species[16];
    char zone[8];
    int64_t count;
    int64_t distance;
    int64_t photos;
    int64_t conservation;
} Sighting;

typedef struct {
    char **items;
    int count;
    int capacity;
} LineList;

void ll_init(LineList *list);
int ll_add(LineList *list, const char *text);
void ll_free(LineList *list);

typedef struct {
    char key[24];
    char value[80];
} LexArg;

typedef struct {
    char command[24];
    LexArg args[16];
    int arg_count;
    char positionals[8][24];
    int positional_count;
} LexLine;

int lex_parse(const char *raw, LexLine *line, const char **error);
const char *lex_check_keys(const LexLine *line, const char *const *allowed, int count);
bool lex_has_arg(const LexLine *line, const char *key);
const char *lex_token_arg(const LexLine *line, const char *key, bool required,
                          const char *fallback, char *out, size_t capacity);
const char *lex_int_arg(const LexLine *line, const char *key, bool required,
                        int64_t fallback, int64_t low, int64_t high, int64_t *out);

int64_t dom_species_base(const char *species, const char **error);
const char *dom_zone_code(const char *zone, const char **error);
const char *dom_create_sighting(int64_t id, const char *species, const char *zone,
                                int64_t count, int64_t distance, Sighting *out,
                                const char **error);
int64_t dom_value(const Sighting *item);
int64_t dom_max_shots(const Sighting *item);

typedef struct {
    Sighting *items;
    int count;
    int capacity;
} Registry;

StatusCode reg_init(Registry *registry);
void reg_clear(Registry *registry);
void reg_free(Registry *registry);
bool reg_has(const Registry *registry, int64_t id);
bool reg_add(Registry *registry, const Sighting *item);
Sighting *reg_get(Registry *registry, int64_t id);
int64_t reg_total_value(const Registry *registry);
int64_t reg_conserved_count(const Registry *registry);
int64_t reg_photographed_count(const Registry *registry);
void reg_restore(Registry *registry, const Sighting *items, int count);

typedef struct {
    int64_t energy;
    int64_t supplies;
    int64_t days;
    int64_t turn;
    int64_t credits;
    int64_t conservation;
    int64_t photos_total;
    Sighting *items;
    int count;
} Frame;

void frame_free(Frame *frame);

typedef struct {
    Frame *frames;
    int count;
    int capacity;
} Journal;

void jrn_init(Journal *journal);
void jrn_clear(Journal *journal);
void jrn_free(Journal *journal);
void jrn_record(Journal *journal, const Frame *frame);
StatusCode jrn_take(Journal *journal, int64_t steps, Frame *out);

typedef struct {
    bool has_species;
    char species[16];
    bool has_zone;
    char zone[8];
    int64_t min_count;
    int64_t min_value;
    char sort_key[16];
    char order[8];
    bool has_limit;
    int64_t limit;
} SearchCriteria;

int srch_select(const Sighting *items, int count, const SearchCriteria *criteria,
                Sighting *out);

typedef struct {
    int64_t count;
    int64_t total_value;
    int64_t mean_value;
    int64_t median_value;
    int64_t top_value;
    int64_t conserved;
    int64_t photographed;
} Metrics;

typedef struct OperationEngine OperationEngine;

Metrics met_calculate(const Sighting *items, int count);
void met_format_query(const Sighting *items, int count, LineList *out);
void met_render_report(const OperationEngine *engine, LineList *out);

struct OperationEngine {
    bool initialized;
    Registry registry;
    Journal journal;
    int64_t energy;
    int64_t supplies;
    int64_t days;
    int64_t turn;
    int64_t credits;
    int64_t conservation;
    int64_t photos_total;
};

void ops_engine_init(OperationEngine *engine);
void ops_engine_free(OperationEngine *engine);
const char *ops_start(OperationEngine *engine, const LexLine *line, LineList *out);
const char *ops_register(OperationEngine *engine, const LexLine *line, LineList *out);
const char *ops_act(OperationEngine *engine, const LexLine *line, LineList *out);
const char *ops_query(OperationEngine *engine, const LexLine *line, LineList *out);
const char *ops_rollback(OperationEngine *engine, const LexLine *line, LineList *out);
const char *ops_report(OperationEngine *engine, const LexLine *line, LineList *out);

#endif
