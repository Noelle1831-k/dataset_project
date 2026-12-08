#ifndef STAT_TRACKER_COMMON_H
#define STAT_TRACKER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_PLAYERS 256
#define MAX_JOURNAL 768
#define MAX_ARGS 16
#define MAX_KEY 32
#define MAX_VALUE 64
#define ID_CAP 17
#define NAME_CAP 25
#define SPORT_CAP 12
#define ROLE_CAP 12

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_DUPLICATE,
    ST_OVERFLOW,
    ST_RANGE,
    ST_BAD_RANGE,
    ST_UNKNOWN_CMD,
    ST_EMPTY
} StatusCode;

typedef struct {
    char pid[ID_CAP];
    char name[NAME_CAP];
    char sport[SPORT_CAP];
    char role[ROLE_CAP];
    int64_t goals;
    int64_t assists;
    int64_t saves;
} Player;

typedef struct {
    char key[MAX_KEY];
    char value[MAX_VALUE];
} Argument;

typedef struct {
    char command[16];
    Argument args[MAX_ARGS];
    int arg_count;
} ParsedLine;

typedef struct {
    Player items[MAX_PLAYERS];
    int count;
} Snapshot;

typedef struct {
    Player items[MAX_PLAYERS];
    int count;
} Registry;

typedef struct {
    int seq;
    char command[16];
    Snapshot before;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    int64_t count;
    int64_t goals;
    int64_t assists;
    int64_t saves;
    int64_t mean_score;
    int64_t median_score;
    int64_t p90_score;
    int64_t outliers;
} Summary;

typedef Player *PlayerPtr;

typedef struct {
    PlayerPtr shown[MAX_PLAYERS];
    PlayerPtr matched[MAX_PLAYERS];
    int shown_count;
    int matched_count;
} FilterResult;

typedef struct {
    PlayerPtr shown[MAX_PLAYERS];
    PlayerPtr pool[MAX_PLAYERS];
    int shown_count;
    int pool_count;
    char metric[16];
} LeaderResult;

StatusCode lex_parse(const char *line, ParsedLine *parsed);
bool lex_has(const ParsedLine *parsed, const char *key);
const char *lex_get(const ParsedLine *parsed, const char *key);
StatusCode lex_uint(const char *raw, int64_t limit, int64_t *value);
StatusCode lex_validate_id(const char *raw, char *out);
StatusCode lex_validate_name(const char *raw, char *out);
StatusCode lex_validate_sport(const char *raw, char *out);
StatusCode lex_validate_role(const char *raw, char *out);
StatusCode lex_check_keys(const ParsedLine *parsed, const char **allowed,
                          int count);

bool dom_valid_sport(const char *sport);
bool dom_valid_role(const char *role);
int64_t dom_score(const Player *player);
int64_t dom_metric(const Player *player, const char *metric);
void dom_make_player(Player *player, const char *pid, const char *name,
                     const char *sport, const char *role);

void reg_init(Registry *reg);
Player *reg_find(Registry *reg, const char *pid);
bool reg_add(Registry *reg, const Player *player);
bool reg_remove(Registry *reg, const char *pid);
int reg_count(const Registry *reg);
void reg_snapshot(const Registry *reg, Snapshot *snapshot);
void reg_restore(Registry *reg, const Snapshot *snapshot);

void jrn_init(Journal *journal);
int jrn_record(Journal *journal, const char *command, const Registry *reg);
int jrn_size(const Journal *journal);
bool jrn_rollback(Journal *journal, int steps, Registry *reg,
                  int *seq, int *players);

StatusCode ops_register(Registry *reg, Journal *journal,
                        const ParsedLine *parsed);
StatusCode ops_update(Registry *reg, Journal *journal,
                      const ParsedLine *parsed);
StatusCode ops_record(Registry *reg, Journal *journal,
                      const ParsedLine *parsed);
StatusCode ops_remove(Registry *reg, Journal *journal,
                      const ParsedLine *parsed);
StatusCode ops_rollback(Registry *reg, Journal *journal,
                        const ParsedLine *parsed);

StatusCode search_filter(Registry *reg, const ParsedLine *parsed,
                          FilterResult *result);
StatusCode search_leaderboard(Registry *reg, const ParsedLine *parsed,
                              LeaderResult *result);

int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_p90(const int64_t *values, int count);
Summary met_summarize(PlayerPtr *players, int count);
void met_format_player(const Player *player, char *buffer, size_t capacity);
void met_format_rank(int rank, const Player *player, const char *metric,
                     char *buffer, size_t capacity);
void met_format_summary(const Summary *summary, char *buffer, size_t capacity);

#endif
