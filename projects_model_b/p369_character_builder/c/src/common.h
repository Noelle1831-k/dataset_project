#ifndef CHARACTER_COMMON_H
#define CHARACTER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define WORK_MAX 4096
#define MAX_ARGS 24
#define ARG_KEY 32
#define ARG_VALUE 80
#define MAX_CHARS 512
#define MAX_FRAMES 256
#define MAX_OUT_LINES 600
#define OUT_LINE 512
#define ID_MAX 24
#define CHARACTER_NAME_MAX 24

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_EXISTS,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_POLICY,
    ST_UNKNOWN,
    ST_INTERNAL
} StatusCode;

typedef struct {
    char key[ARG_KEY];
    char value[ARG_VALUE];
} ArgPair;

typedef struct {
    int count;
    ArgPair pairs[MAX_ARGS];
} Args;

typedef struct {
    char id[32];
    char name[32];
    int race;
    int klass;
    int64_t level;
    int64_t xp;
    int64_t points;
    int64_t stats[4];
    int equipment[3];
} Character;

typedef struct {
    int count;
    Character *items;
} Snapshot;

typedef struct {
    Character items[MAX_CHARS];
    int count;
    int64_t created_total;
    int64_t removed_total;
} Registry;

typedef struct {
    Registry *registry;
    Snapshot *frames[MAX_FRAMES];
    int count;
    int64_t applied_total;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
    char detail[128];
} Engine;

typedef struct {
    int count;
    char lines[MAX_OUT_LINES][OUT_LINE];
} Output;

extern const char *const RACE_NAMES[4];
extern const char *const CLASS_NAMES[4];
extern const char *const STAT_NAMES[4];
extern const char *const SLOT_NAMES[3];

const char *status_name(StatusCode status);

StatusCode lex_parse(const char *line, char *command, size_t command_size, Args *args);
bool lex_has(const Args *args, const char *key);
const char *lex_get(const Args *args, const char *key);
StatusCode lex_require(const Args *args, const char *const *required, int required_count,
                       const char *const *optional, int optional_count);
StatusCode lex_int(const Args *args, const char *key, int64_t low, int64_t high,
                  int64_t *value);
StatusCode lex_enum(const Args *args, const char *key, const char *const *choices,
                    int choice_count, int *selected);
StatusCode lex_identifier(const Args *args, const char *key, size_t max_len, char *value,
                          size_t value_size);

int dom_race_index(const char *token);
int dom_class_index(const char *token);
int dom_stat_index(const char *token);
int dom_slot_index(const char *token);
int dom_item_find(const char *name);
const char *dom_item_name(int item);
int dom_item_slot(int item);
int dom_item_stat(int item);
int64_t dom_item_bonus(int item);
Character dom_build(const char *id, const char *name, int race, int klass);
int64_t dom_score(const Character *character);
int64_t dom_apply_experience(Character *character, int64_t gain);

void reg_init(Registry *registry);
bool reg_add(Registry *registry, const Character *character);
Character *reg_get(Registry *registry, const char *id);
bool reg_remove(Registry *registry, const char *id);
int reg_count(const Registry *registry);
int reg_all(const Registry *registry, Character *out, int capacity);
Snapshot *snapshot_create(const Registry *registry);
void snapshot_free(Snapshot *snapshot);
void reg_restore(Registry *registry, const Snapshot *snapshot);

void jrn_init(Journal *journal, Registry *registry);
int jrn_record(Journal *journal, const char *label);
int jrn_available(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, int64_t steps, int *remaining);
void jrn_free(Journal *journal);

StatusCode ops_create(Engine *engine, const Args *args, Output *out);
StatusCode ops_train(Engine *engine, const Args *args, Output *out);
StatusCode ops_equip(Engine *engine, const Args *args, Output *out);
StatusCode ops_remove(Engine *engine, const Args *args, Output *out);
StatusCode ops_rollback(Engine *engine, const Args *args, Output *out);
StatusCode ops_inspect(Engine *engine, const Args *args, Output *out);

StatusCode srch_report(Registry *registry, const Args *args, Output *out);

void met_add(Output *out, const char *format, ...);
void met_report_header(Output *out, int count, const int64_t *scores, int score_count);
void met_rank_line(Output *out, int rank, const Character *character);
int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int percent);
int64_t met_maximum(const int64_t *values, int count);
int64_t met_minimum(const int64_t *values, int count);

#endif
