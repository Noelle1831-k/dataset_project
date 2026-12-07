#ifndef QUICKLEARN_COMMON_H
#define QUICKLEARN_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define QL_MAX_ID 24
#define QL_MAX_TITLE 40
#define QL_MAX_CATEGORY 20
#define QL_MAX_FORMAT 12
#define QL_MAX_KEY 24
#define QL_MAX_VALUE 96
#define QL_MAX_FIELDS 8
#define QL_MAX_LINES 160
#define QL_LINE 256
#define QL_INPUT 4096
#define QL_IDS_TEXT 4096

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_CONFLICT,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char key[QL_MAX_KEY];
    char value[QL_MAX_VALUE];
} Field;

typedef struct {
    char name[16];
    Field fields[QL_MAX_FIELDS];
    int field_count;
} Command;

typedef struct {
    char id[QL_MAX_ID + 1];
    char title[QL_MAX_TITLE + 1];
    char category[QL_MAX_CATEGORY + 1];
    int level;
    int minutes;
    int rating;
    char format[QL_MAX_FORMAT];
} Entity;

typedef struct {
    Entity before;
    Entity after;
    bool has_before;
    bool has_after;
} JournalRecord;

typedef struct {
    JournalRecord *records;
    size_t len;
    size_t cap;
} Journal;

typedef struct {
    Entity *items;
    size_t len;
    size_t cap;
} Registry;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

typedef struct {
    char lines[QL_MAX_LINES][QL_LINE];
    int count;
    bool stop;
} Outcome;

const char *lex_status_code(StatusCode status);
StatusCode lex_tokenize(const char *line, Command *out);
bool lex_has(const Command *command, const char *key);
const char *lex_value(const Command *command, const char *key);
StatusCode lex_name(const Command *command, const char *key, size_t limit,
                    bool required, char *out);
StatusCode lex_int(const Command *command, const char *key, int low, int high,
                   bool required, int fallback, int *out);

StatusCode dom_parse_format(const Command *command, bool required, char *out);
StatusCode dom_build(const Command *command, Entity *out);
StatusCode dom_merge(const Entity *entry, const Command *command, Entity *out);
int64_t dom_score(const Entity *entry);
int dom_compare(const Entity *left, const Entity *right);
void dom_render_item(const Entity *entry, char *buffer, size_t size);
void out_init(Outcome *outcome);
bool out_push(Outcome *outcome, const char *line);

bool reg_init(Registry *registry);
void reg_free(Registry *registry);
StatusCode reg_add(Registry *registry, const Entity *entry);
bool reg_replace(Registry *registry, const Entity *entry);
Entity *reg_find(Registry *registry, const char *id);
bool reg_remove(Registry *registry, const char *id, Entity *out);
size_t reg_size(const Registry *registry);
size_t reg_category_count(const Registry *registry);

bool jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, const Entity *before, const Entity *after);
bool jrn_empty(const Journal *journal);
size_t jrn_depth(const Journal *journal);
int jrn_undo(Journal *journal, Registry *registry, int steps,
             char *ids_text, size_t text_size);

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal);
StatusCode ops_register(OperationEngine *engine, const Command *command, Outcome *out);
StatusCode ops_update(OperationEngine *engine, const Command *command, Outcome *out);
StatusCode ops_remove(OperationEngine *engine, const Command *command, Outcome *out);
StatusCode ops_rollback(OperationEngine *engine, const Command *command, Outcome *out);

StatusCode srch_filter(const Registry *registry, const Command *command, Outcome *out);
StatusCode srch_leaderboard(const Registry *registry, const Command *command, Outcome *out);

int64_t met_mean(const int64_t *values, size_t count);
int64_t met_median(const int64_t *sorted_values, size_t count);
int64_t met_percentile90(const int64_t *sorted_values, size_t count);
StatusCode met_report(const Registry *registry, Outcome *out);

#endif
