#ifndef BREACHALERT_COMMON_H
#define BREACHALERT_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TOKEN 32
#define MAX_TOKENS 16
#define MAX_LINE 8192

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char id[17];
    char asset[17];
    char category[16];
    char status[16];
    long long severity;
    long long confidence;
    long long score;
    long long alert;
    long long seq;
} Finding;

typedef struct {
    Finding *items;
    int count;
    int capacity;
    long long next_seq;
    long long alert_count;
} Registry;

typedef struct {
    Finding *items;
    int count;
    long long next_seq;
    long long alert_count;
} RegistryState;

typedef struct {
    RegistryState *entries;
    int count;
    int capacity;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} Operations;

typedef struct {
    bool ok;
    const char *command;
    char error[32];
    Finding finding;
    long long steps;
} OpResult;

typedef struct {
    char key[16];
    char op[4];
    char text[32];
    long long numeric;
    bool is_string;
} FilterPredicate;

int lex_split(const char *line, char tokens[][MAX_TOKEN], int limit);
long long lex_parse_int(const char *text, int *ok);
bool lex_is_alnum(const char *text, size_t maximum);
bool lex_parse_assignment(const char *token, char *key, char *value);
bool lex_parse_filter(const char *token, char *key, char *op, char *value);

long long dom_score(long long severity, long long confidence);
long long dom_alert(long long severity, long long confidence);
bool dom_valid_category(const char *category);
bool dom_valid_status(const char *status);
bool dom_valid_transition(const char *old_status, const char *new_status);
Finding dom_build(const char *id, const char *asset, const char *category,
                  long long severity, long long confidence);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
Finding *reg_get(Registry *reg, const char *id);
bool reg_add(Registry *reg, Finding finding);
void reg_replace(Registry *reg, const Finding *finding, long long old_alert);
bool reg_remove(Registry *reg, const char *id);
void reg_sorted(const Registry *reg, Finding *output);
void reg_counts(const Registry *reg, int counts[4]);
void reg_snapshot(const Registry *reg, RegistryState *state);
void reg_restore(Registry *reg, const RegistryState *state);
void reg_all_scores(const Registry *reg, long long *scores);
int reg_size(const Registry *reg);
long long reg_alerts(const Registry *reg);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, const Registry *reg);
int jrn_size(const Journal *journal);
bool jrn_rollback(Journal *journal, Registry *reg, long long steps);

void ops_init(Operations *ops);
void ops_free(Operations *ops);
OpResult ops_reg(Operations *ops, char tokens[][MAX_TOKEN], int count);
OpResult ops_update(Operations *ops, char tokens[][MAX_TOKEN], int count);
OpResult ops_remove(Operations *ops, char tokens[][MAX_TOKEN], int count);
OpResult ops_rollback(Operations *ops, char tokens[][MAX_TOKEN], int count);

bool srch_parse_filters(char tokens[][MAX_TOKEN], int count,
                        FilterPredicate *predicates, int *predicate_count,
                        char *error);
bool srch_matches(const Finding *finding, const FilterPredicate *predicates,
                  int count);
int srch_filter(const Registry *reg, const FilterPredicate *predicates,
                int count, Finding **rows);
int srch_leaderboard(const Registry *reg, long long top, Finding **rows);

long long met_mean(const long long *values, int count);
long long met_median(const long long *values, int count);
long long met_percentile90(const long long *values, int count);
void met_report(const Registry *reg, char *header, char *score_line);
void met_row(const Finding *finding, char *line);

#endif
