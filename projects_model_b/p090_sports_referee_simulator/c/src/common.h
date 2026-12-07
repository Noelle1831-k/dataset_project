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

#define DOM_MAX_TEAMS 2
#define LEX_MAX_TOKENS 10
#define LEX_TOKEN_CAP 96
#define LEX_MAX_FIELDS 4
#define LEX_KEY_CAP 32
#define LEX_VALUE_CAP 96
#define NAME_CAP 24
#define MODE_CAP 16
#define JR_CAPACITY 2048

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_STATE
} StatusCode;

typedef struct {
    char ident[NAME_CAP];
    int64_t goals;
    int64_t discipline;
    int64_t cards;
    int64_t fouls;
    int64_t offsides;
    int64_t times;
} DomTeam;

typedef struct {
    char home[NAME_CAP];
    char away[NAME_CAP];
    char mode[MODE_CAP];
    int64_t tick;
    int64_t alerts;
    int64_t flags;
    int64_t fouls;
    int64_t cards;
    int64_t goals;
    DomTeam teams[DOM_MAX_TEAMS];
} DomMatch;

typedef struct {
    int64_t tick;
    int64_t alerts;
    int64_t flags;
    int64_t fouls;
    int64_t cards;
    int64_t goals;
    DomTeam teams[DOM_MAX_TEAMS];
} JrSnapshot;

typedef struct {
    char keys[LEX_MAX_FIELDS][LEX_KEY_CAP];
    char values[LEX_MAX_FIELDS][LEX_VALUE_CAP];
    int count;
} LexFields;

typedef struct {
    char word[MODE_CAP];
    int count;
    char tokens[LEX_MAX_TOKENS][LEX_TOKEN_CAP];
} LexLine;

typedef struct {
    int64_t seq;
    char kind[MODE_CAP];
    char team[NAME_CAP];
    char mode[MODE_CAP];
    int64_t tick;
    int64_t weight;
} JrEntry;

typedef struct {
    JrEntry entries[JR_CAPACITY];
    int entryCount;
    JrSnapshot frames[JR_CAPACITY];
    int frameCount;
    int64_t seq;
} JrLog;

typedef struct {
    DomTeam *slots[DOM_MAX_TEAMS];
    int count;
} RegIndex;

typedef struct {
    RegIndex *registry;
    JrLog *journal;
    DomMatch match;
    bool hasMatch;
} OpsEngine;

bool lex_split(const char *raw, LexLine *line);
const char *lex_find(const LexFields *fields, const char *key);
bool lex_pairs(const LexLine *line, const char *allowed[], int allowedCount,
               LexFields *fields, const char **code);
bool lex_int(const LexFields *fields, const char *key, int64_t low, int64_t high,
             int64_t *out, const char **code);
bool lex_team(const LexFields *fields, const char *key, char *out, size_t cap,
              const char **code);
bool lex_choice(const LexFields *fields, const char *key, const char *choices[],
                int choiceCount, char *out, size_t cap, const char **code);

void dom_clamp(DomTeam *team);
int64_t dom_mode_weight(const char *mode);
bool dom_penalty(const char *kind, const char *mode, int64_t *out);
bool dom_build(const char *home, const char *away, const char *mode, DomMatch *out);
void dom_snapshot(const DomMatch *match, JrSnapshot *snap);
void dom_restore(DomMatch *match, const JrSnapshot *snap);
DomTeam *dom_home(DomMatch *match);
DomTeam *dom_away(DomMatch *match);

void reg_bind(RegIndex *reg, DomMatch *match);
void reg_reset(RegIndex *reg);
DomTeam *reg_lookup(RegIndex *reg, const char *ident);
bool reg_has(const RegIndex *reg, const char *ident);
const char *reg_top(const RegIndex *reg);
int reg_discipline_values(const RegIndex *reg, int64_t *vals, int cap);
int64_t reg_saturated(const RegIndex *reg);

void jrn_init(JrLog *log);
void jrn_record(JrLog *log, const char *kind, const char *team,
                const DomMatch *match, int64_t weight);
bool jrn_push(JrLog *log, const JrSnapshot *snap, const char *kind);
bool jrn_pop(JrLog *log, JrSnapshot *out);
int jrn_size(const JrLog *log);

int64_t srch_count(const JrLog *log, const char *field, const char *value);
int64_t srch_range(const JrLog *log, int64_t low, int64_t high);
bool srch_matches(const char *field, const char *value, const RegIndex *reg);

int64_t met_mean(const int64_t *vals, int n);
int64_t met_median(const int64_t *vals, int n);
int64_t met_max(const int64_t *vals, int n);
int64_t met_percentile(const int64_t *vals, int n, int64_t pct);
int64_t met_spread(const int64_t *vals, int n);
void met_render_stats(const RegIndex *reg, const DomMatch *match, const JrLog *log);
void met_render_query(int64_t hits, const char *field, const char *value);

void ops_init(OpsEngine *ops, RegIndex *reg, JrLog *journal);
bool ops_init_match(OpsEngine *ops, const char *home, const char *away,
                    const char *mode, const char **code);
bool ops_step(OpsEngine *ops, int64_t count, const char **code);
bool ops_flag(OpsEngine *ops, const char *ident, const char *kind, const char **code);
bool ops_undo(OpsEngine *ops, const char **code);
bool ops_state(const OpsEngine *ops, const char **code);

#endif /* COMMON_H */
