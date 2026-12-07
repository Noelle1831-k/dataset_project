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

#define LEX_MAX_ARGS 8
#define LEX_KEY_LEN 20
#define LEX_VAL_LEN 80
#define TOKEN_LEN 16
#define NAME_LEN 32

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char key[LEX_KEY_LEN];
    char value[LEX_VAL_LEN];
} LexArg;

typedef struct {
    char command[16];
    LexArg args[LEX_MAX_ARGS];
    int argc;
    bool blank;
    const char *error;
} ParsedLine;

typedef struct {
    char athlete_id[TOKEN_LEN + 1];
    char sport[12];
    char name[NAME_LEN + 1];
    int64_t readiness;
} Athlete;

typedef struct {
    char episode_id[TOKEN_LEN + 1];
    char athlete_id[TOKEN_LEN + 1];
    char injury[TOKEN_LEN + 1];
    int64_t severity;
    int64_t days;
    int64_t progress;
} Episode;

typedef struct {
    int64_t total;
    int64_t open;
    int64_t rehab;
    int64_t cleared;
    int64_t avg_severity;
    int64_t median_days;
} Summary;

typedef struct {
    Athlete *athletes;
    size_t athlete_count;
    Episode *episodes;
    size_t episode_count;
    int64_t next_episode;
} Snapshot;

typedef struct {
    Athlete *athletes;
    size_t athlete_count;
    size_t athlete_cap;
    Episode *episodes;
    size_t episode_count;
    size_t episode_cap;
    int64_t next_episode;
} Registry;

typedef struct {
    char label[16];
    Snapshot snapshot;
} JournalEntry;

typedef struct {
    Registry *registry;
    JournalEntry *entries;
    size_t count;
    size_t cap;
} Journal;

void lex_parse(const char *line, ParsedLine *out);
const char *lex_unknown(const ParsedLine *parsed, const char **allowed, int allowed_count);
const char *lex_int(const ParsedLine *parsed, const char *key, int64_t low, int64_t high,
                    bool required, int64_t *out);
const char *lex_sport(const ParsedLine *parsed, char *out);
const char *lex_token(const ParsedLine *parsed, const char *key, char *out);

bool dom_is_token(const char *value);
const char *dom_status_for(int64_t progress);
int64_t dom_episode_penalty(const Episode *episode);
int64_t dom_prevention_score(const Athlete *athlete, const Episode *episodes, size_t count);
const char *dom_advice_for(int64_t score, int64_t active_count);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_add_athlete_from(Registry *registry, const char *athlete_id, const char *sport,
                          int64_t readiness, const char *name);
Episode *reg_add_episode(Registry *registry, const char *athlete_id, const char *injury,
                         int64_t severity, int64_t days, int64_t progress);
const Athlete *reg_athlete(const Registry *registry, const char *athlete_id);
Episode *reg_episode(Registry *registry, const char *episode_id);
Episode *reg_episodes_for(const Registry *registry, const char *athlete_id, size_t *count);
void reg_snapshot(const Registry *registry, Snapshot *out);
void reg_restore(Registry *registry, const Snapshot *snapshot);
void snap_free(Snapshot *snapshot);

void jrn_init(Journal *journal, Registry *registry);
void jrn_free(Journal *journal);
void jrn_record(Journal *journal, Snapshot snapshot, const char *label);
size_t jrn_depth(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, int64_t steps, int64_t *reverted);

bool ops_register(Registry *registry, const ParsedLine *parsed, const char *sport);
bool ops_log(Registry *registry, const ParsedLine *parsed);
bool ops_update(Registry *registry, const ParsedLine *parsed);
bool ops_plan(Registry *registry, const ParsedLine *parsed);

void met_summarize(const Episode *episodes, size_t count, Summary *out);
void met_format_episode(const Episode *episode, char *buffer, size_t capacity);
void met_format_rank(int64_t rank, const char *athlete_id, int64_t score,
                     const Summary *summary, char *buffer, size_t capacity);

bool srch_filter(const Registry *registry, const ParsedLine *parsed);
bool srch_leaderboard(const Registry *registry, const ParsedLine *parsed);

#endif
