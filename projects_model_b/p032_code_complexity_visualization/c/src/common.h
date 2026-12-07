#ifndef COMPLEXITY_COMMON_H
#define COMPLEXITY_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_SNIPPETS 1024
#define MAX_JOURNAL 8192
#define MAX_PAIRS 16
#define TOKEN_CAP 96
#define ID_CAP 33

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_SYNTAX,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUP_ID,
    ST_CMD
} StatusCode;

typedef struct {
    char key[16];
    char value[TOKEN_CAP];
} Pair;

typedef struct {
    char command[16];
    Pair pairs[MAX_PAIRS];
    int pair_count;
} ParsedLine;

typedef struct {
    bool has_loc;
    bool has_cyclo;
    bool has_depth;
    bool has_dup;
    int64_t loc;
    int64_t cyclo;
    int64_t depth;
    int64_t dup;
} MetricUpdate;

typedef struct {
    char id[ID_CAP];
    char lang[5];
    char grade[9];
    int64_t loc;
    int64_t cyclo;
    int64_t depth;
    int64_t dup;
    int64_t seq;
    int64_t risk;
} Snippet;

typedef struct {
    Snippet items[MAX_SNIPPETS];
    int count;
    int64_t sequence;
    int64_t lang_counts[4];
} Registry;

typedef struct {
    char operation[12];
    char id[ID_CAP];
    bool has_before;
    Snippet before;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    bool has_lang;
    char lang[5];
    bool has_grade;
    char grade[9];
    bool has_risk_min, has_risk_max;
    bool has_cyclo_min, has_cyclo_max;
    bool has_depth_min, has_depth_max;
    bool has_dup_min, has_dup_max;
    int64_t risk_min, risk_max;
    int64_t cyclo_min, cyclo_max;
    int64_t depth_min, depth_max;
    int64_t dup_min, dup_max;
    char sort_key[10];
    char order[5];
    int64_t limit;
} FilterSpec;

typedef struct {
    char metric[10];
    int64_t top;
    char order[5];
} LeaderSpec;

typedef struct {
    Registry registry;
    Journal journal;
} Engine;

StatusCode lex_parse_line(const char *line, ParsedLine *out);
const char *lex_find(const ParsedLine *line, const char *key);
StatusCode lex_parse_uint(const char *value, int64_t low, int64_t high,
                          int64_t *out);
StatusCode lex_parse_choice(const char *value, const char *const *choices,
                            int choice_count, char *out, size_t cap);
StatusCode lex_ensure_keys(const ParsedLine *line, const char *const *allowed,
                           int allowed_count, const char *const *required,
                           int required_count);
StatusCode lex_parse_metrics(const ParsedLine *line, MetricUpdate *out,
                             bool need_any);

bool dom_valid_id(const char *id);
int64_t dom_compute_risk(int64_t loc, int64_t cyclo, int64_t depth, int64_t dup);
const char *dom_grade_for(int64_t risk);
StatusCode dom_build(const char *id, const char *lang, int64_t loc, int64_t cyclo,
                     int64_t depth, int64_t dup, int64_t seq, Snippet *out);
StatusCode dom_revised(const Snippet *current, const MetricUpdate *changes,
                       Snippet *out);

void reg_init(Registry *registry);
int64_t reg_next_seq(Registry *registry);
bool reg_contains(const Registry *registry, const char *id);
Snippet *reg_find(Registry *registry, const char *id);
StatusCode reg_put(Registry *registry, const Snippet *snippet);
bool reg_remove(Registry *registry, const char *id, Snippet *removed);
int reg_count(const Registry *registry);
int64_t reg_lang_count(const Registry *registry, const char *lang);
int reg_all(const Registry *registry, Snippet *out, int cap);
int64_t reg_total_loc(const Registry *registry);
int64_t reg_total_cyclo(const Registry *registry);

void jrn_init(Journal *journal);
StatusCode jrn_record(Journal *journal, const char *operation, const char *id,
                      const Snippet *before);
int jrn_depth(const Journal *journal);
int jrn_rollback(Journal *journal, Registry *registry, int steps);

StatusCode srch_build_filter(const ParsedLine *line, FilterSpec *out);
StatusCode srch_build_leader(const ParsedLine *line, LeaderSpec *out);
int srch_filter(const Snippet *items, int count, const FilterSpec *spec,
                Snippet *out, int cap);
int srch_rank(const Snippet *items, int count, const LeaderSpec *spec,
              Snippet *out, int cap);

void met_emit_filter(const Snippet *items, int count);
void met_emit_leaderboard(const Snippet *items, int count,
                          const LeaderSpec *spec);
void met_emit_report(const Snippet *items, int count);
int64_t met_median(int64_t *values, int count);
int64_t met_p90(int64_t *values, int count);

StatusCode ops_execute(Engine *engine, const ParsedLine *line);

#endif
