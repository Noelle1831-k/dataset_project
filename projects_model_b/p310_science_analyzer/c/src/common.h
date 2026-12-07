#ifndef SCIENCE_COMMON_H
#define SCIENCE_COMMON_H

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
#define GROUP_LIMIT 24
#define OUT_CAP 640
#define PAIR_LIMIT 8

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_ROLLBACK,
    ST_SYNTAX,
    ST_INTERNAL
} StatusCode;

typedef struct {
    char id[ID_LIMIT + 1];
    char group[GROUP_LIMIT + 1];
    int64_t value;
    int64_t weight;
} Sample;

typedef struct {
    char key[16];
    char value[64];
} Pair;

typedef struct {
    bool blank;
    char command[16];
    int pair_count;
    Pair pairs[PAIR_LIMIT];
} ParsedLine;

typedef struct {
    Sample *items;
    size_t count;
    size_t capacity;
} Registry;

typedef enum {
    ACT_REGISTER = 0,
    ACT_UPDATE,
    ACT_REMOVE
} ActionKind;

typedef struct {
    ActionKind kind;
    Sample current;
    Sample previous;
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    size_t count;
    size_t capacity;
} JournalLog;

typedef struct {
    Sample *items;
    size_t count;
    size_t capacity;
} SampleList;

typedef struct {
    size_t n;
    int64_t sum;
    int64_t minimum;
    int64_t maximum;
    int64_t mean;
    int64_t median;
    int64_t p25;
    int64_t p75;
    int64_t iqr;
    size_t outliers;
} Stats;

const char *st_code(StatusCode code);

StatusCode lex_parse_line(char *line, ParsedLine *parsed);
bool lex_present(const ParsedLine *parsed, const char *key);
const char *lex_value(const ParsedLine *parsed, const char *key);
StatusCode lex_get_int(const ParsedLine *parsed, const char *key,
                       int64_t low, int64_t high, int64_t *out);
StatusCode lex_get_identifier(const ParsedLine *parsed, const char *key,
                              size_t maximum, char *out, size_t capacity);
StatusCode lex_ensure(const ParsedLine *parsed,
                      const char *const required[], size_t required_count,
                      const char *const optional[], size_t optional_count);
const char *lex_choice(const ParsedLine *parsed, const char *key,
                       const char *const choices[], size_t choice_count,
                       const char *fallback);

int64_t dom_score(const Sample *sample);
bool dom_valid_sample(const Sample *sample);
StatusCode dom_make_sample(const char *id, const char *group, int64_t value,
                           int64_t weight, Sample *out);
StatusCode dom_changed_sample(const Sample *source, int64_t value, int64_t weight,
                              Sample *out);
bool dom_metric_value(const Sample *sample, const char *metric, int64_t *out);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
size_t reg_size(const Registry *registry);
Sample *reg_find(Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, const Sample *sample);
StatusCode reg_replace(Registry *registry, const Sample *sample);
StatusCode reg_remove(Registry *registry, const char *id);

void jrn_init(JournalLog *journal);
void jrn_free(JournalLog *journal);
size_t jrn_length(const JournalLog *journal);
StatusCode jrn_record_register(JournalLog *journal, const Sample *sample);
StatusCode jrn_record_update(JournalLog *journal, const Sample *previous,
                              const Sample *current);
StatusCode jrn_record_remove(JournalLog *journal, const Sample *sample);
size_t jrn_undo(JournalLog *journal, Registry *registry, size_t count);

StatusCode ops_register(Registry *registry, JournalLog *journal,
                        const ParsedLine *parsed, char *out, size_t capacity);
StatusCode ops_update(Registry *registry, JournalLog *journal,
                      const ParsedLine *parsed, char *out, size_t capacity);
StatusCode ops_remove(Registry *registry, JournalLog *journal,
                      const ParsedLine *parsed, char *out, size_t capacity);
StatusCode ops_rollback(Registry *registry, JournalLog *journal,
                        const ParsedLine *parsed, char *out, size_t capacity);

void list_init(SampleList *list);
void list_free(SampleList *list);
StatusCode list_push(SampleList *list, const Sample *sample);

StatusCode srch_group(const Registry *registry, const ParsedLine *parsed,
                      SampleList *selection, char group_label[GROUP_LIMIT + 1]);
StatusCode srch_filter(const Registry *registry, const ParsedLine *parsed,
                       SampleList *selection);
StatusCode srch_leaderboard(const Registry *registry, const ParsedLine *parsed,
                            SampleList *selection);

int64_t met_trunc_div(int64_t total, int64_t count);
StatusCode met_compute_stats(const SampleList *items, Stats *stats);
void met_print_report(const SampleList *items, const char *group, FILE *out);
void met_print_filter(const SampleList *items, FILE *out);
void met_print_leaderboard(const SampleList *items, FILE *out);

#endif
