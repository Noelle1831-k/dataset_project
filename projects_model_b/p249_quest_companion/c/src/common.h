#ifndef QUEST_COMPANION_COMMON_H
#define QUEST_COMPANION_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define QC_MAX_ID 24
#define QC_MAX_NAME 32
#define QC_MAX_TAGS 4
#define QC_MAX_TAG 12
#define QC_MAX_FIELDS 10
#define QC_VALUE_CAP 128
#define QC_LINE_CAP 512

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    const char *code;
} ErrCode;

typedef struct {
    char id[QC_MAX_ID + 1];
    char name[QC_MAX_NAME + 1];
    char category[16];
    int64_t difficulty;
    int64_t objectives;
    int64_t done;
    char status[16];
    char tags[QC_MAX_TAGS][QC_MAX_TAG + 1];
    size_t tag_count;
} Quest;

typedef struct {
    char key[25];
    char value[QC_VALUE_CAP];
} Field;

typedef struct {
    bool blank;
    char command[17];
    Field fields[QC_MAX_FIELDS];
    size_t field_count;
} LexedLine;

typedef struct {
    Quest *items;
    size_t count;
    size_t capacity;
} Registry;

typedef struct {
    char id[QC_MAX_ID + 1];
    Quest *states;
    size_t count;
    size_t capacity;
} QuestHistory;

typedef struct {
    QuestHistory *items;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    Registry *reg;
    Journal *jrn;
} OperationEngine;

typedef struct {
    bool has_category;
    bool has_status;
    bool has_tag;
    char category[16];
    char status[16];
    char tag[QC_MAX_TAG + 1];
    int64_t low_progress;
    int64_t high_progress;
    int64_t low_difficulty;
    int64_t high_difficulty;
    char sort_key[16];
    char order[8];
    int64_t limit;
} QueryFilters;

typedef struct {
    size_t count;
    size_t active;
    size_t paused;
    size_t complete;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t top_score;
} MetStats;

typedef struct {
    char text[QC_LINE_CAP];
} Line;

StatusCode fail_with(ErrCode *err, const char *code);
const Field *lex_find_field(const LexedLine *line, const char *key);
bool lex_valid_token(const char *text, size_t limit, bool allow_dot);
StatusCode lex_decode_nonneg(const char *raw, int64_t *out, ErrCode *err);
StatusCode lex_split_tags(const char *raw, Quest *quest, ErrCode *err);
StatusCode lex_line(const char *raw, LexedLine *out, ErrCode *err);

int64_t dom_progress(const Quest *quest);
int64_t dom_score(const Quest *quest);
void dom_tag_text(const Quest *quest, char out[64]);
StatusCode dom_canonical_status(int64_t done, int64_t objectives,
                                const char *requested, const char **out, ErrCode *err);
StatusCode dom_validate(const Quest *quest, ErrCode *err);

StatusCode reg_insert(Registry *reg, const Quest *quest, ErrCode *err);
bool reg_has(const Registry *reg, const char *quest_id);
Quest *reg_get(Registry *reg, const char *quest_id);
const Quest *reg_get_const(const Registry *reg, const char *quest_id);
StatusCode reg_replace(Registry *reg, const Quest *quest, ErrCode *err);
size_t reg_count(const Registry *reg);
void reg_counts(const Registry *reg, size_t *active, size_t *paused, size_t *complete);
void reg_free(Registry *reg);

StatusCode jrn_record(Journal *journal, const Quest *quest, ErrCode *err);
size_t jrn_history_size(const Journal *journal, const char *quest_id);
StatusCode jrn_rollback(Journal *journal, const char *quest_id, int64_t steps,
                        Quest *out, ErrCode *err);
void jrn_free(Journal *journal);

StatusCode ops_register(OperationEngine *engine, const LexedLine *line,
                        Quest *out, ErrCode *err);
StatusCode ops_update(OperationEngine *engine, const LexedLine *line,
                      Quest *out, ErrCode *err);
StatusCode ops_rollback(OperationEngine *engine, const LexedLine *line,
                        Quest *out, int64_t *steps, ErrCode *err);

StatusCode srch_parse_filters(const LexedLine *line, QueryFilters *out, ErrCode *err);
StatusCode srch_filter(const Registry *reg, const LexedLine *line, Quest *out,
                       size_t capacity, size_t *out_count, ErrCode *err);
StatusCode srch_leaderboard(const Registry *reg, const LexedLine *line, Quest *out,
                            size_t capacity, size_t *out_count, char *metric,
                            size_t metric_cap, ErrCode *err);
int64_t srch_metric_value(const Quest *quest, const char *metric);

StatusCode met_compute(const Quest *quests, size_t count, MetStats *out, ErrCode *err);
void met_render_stats(const MetStats *stats, Line *out);
void met_render_quest(const Quest *quest, size_t history, Line *out);
void met_render_register(const Quest *quest, size_t history, Line *out);
void met_render_update(const Quest *quest, size_t history, Line *out);
void met_render_rollback(const Quest *quest, int64_t steps, size_t history, Line *out);
void met_render_match(const Quest *quest, Line *out);
void met_render_rank(size_t rank, const Quest *quest, const char *metric, Line *out);

#endif
