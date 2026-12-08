#ifndef QUEST_COMMON_H
#define QUEST_COMMON_H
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

#define LEX_MAX_FIELDS 8
#define LEX_MAX_KEY 24
#define LEX_MAX_VALUE 128
#define LEX_MAX_ID 16

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_DUPLICATE,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char key[LEX_MAX_KEY];
    char value[LEX_MAX_VALUE];
} Field;

typedef struct {
    char command[24];
    Field fields[LEX_MAX_FIELDS];
    int count;
} ParsedLine;

typedef struct {
    char id[LEX_MAX_ID + 1];
    int64_t power;
    int64_t skill;
    int64_t time;
    int64_t tier;
    int64_t score;
    char grade[8];
} Quest;

typedef struct {
    Quest *items;
    size_t count;
    size_t capacity;
} Registry;

typedef enum { JRN_ADD, JRN_DELETE, JRN_MODIFY } JournalKind;

typedef struct {
    JournalKind kind;
    char id[LEX_MAX_ID + 1];
    Quest prior;
} JournalEntry;

typedef struct {
    JournalEntry *items;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} Engine;

typedef struct {
    int64_t count;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t min;
    int64_t max;
} MetStats;

const char *lex_status_name(StatusCode status);
StatusCode lex_parse_line(const char *line, ParsedLine *out);
const char *lex_field_find(const ParsedLine *line, const char *key);
StatusCode lex_parse_i64(const char *raw, int64_t low, int64_t high, int64_t *out);
StatusCode lex_parse_id(const char *raw, char *out);
StatusCode lex_read_int(const ParsedLine *line, const char *key, int64_t low, int64_t high,
                        int64_t fallback, bool *present, int64_t *out);
StatusCode lex_require_keys(const ParsedLine *line, const char *const *allowed, int count);

int64_t dom_compute_score(int64_t power, int64_t skill, int64_t time_limit, int64_t tier);
const char *dom_grade_for(int64_t score);
StatusCode dom_build_quest(const char *qid, int64_t power, int64_t skill, int64_t time_limit,
                           int64_t tier, Quest *out);
StatusCode dom_revise_quest(const Quest *prior, bool has_power, int64_t power, bool has_skill,
                            int64_t skill, bool has_time, int64_t time, bool has_tier,
                            int64_t tier, Quest *out);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
size_t reg_count(const Registry *reg);
int reg_find(const Registry *reg, const char *id);
StatusCode reg_add(Registry *reg, const Quest *quest);
StatusCode reg_replace(Registry *reg, const Quest *quest);
StatusCode reg_remove(Registry *reg, const char *id, Quest *removed);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
size_t jrn_revision(const Journal *journal);
StatusCode jrn_record_add(Journal *journal, const char *id);
StatusCode jrn_record_delete(Journal *journal, const Quest *quest);
StatusCode jrn_record_modify(Journal *journal, const Quest *quest);
size_t jrn_rollback(Journal *journal, Registry *registry, size_t steps);

void ops_init(Engine *engine);
void ops_free(Engine *engine);
StatusCode ops_register(Engine *engine, const ParsedLine *line);
StatusCode ops_update(Engine *engine, const ParsedLine *line);
StatusCode ops_remove(Engine *engine, const ParsedLine *line);
StatusCode ops_rollback(Engine *engine, const ParsedLine *line);

StatusCode srch_filter(const Registry *registry, const ParsedLine *line);
void met_report(const Registry *registry, const ParsedLine *line, StatusCode *status);
#endif
