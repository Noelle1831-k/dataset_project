#ifndef SPORTGAME_COMMON_H
#define SPORTGAME_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_TOKENS 5
#define ID_CAP 24
#define SPORT_CAP 16
#define TOKEN_CAP 64
#define MAX_ATHLETES 64
#define MAX_RECORDS 96
#define MAX_JOURNAL 1024
#define MAX_OUT_LINES 24
#define LINE_CAP 640
#define MAX_RANK_ROWS 64

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_EXISTS,
    ST_BAD_SPORT,
    ST_BAD_ID,
    ST_UNKNOWN
} StatusCode;

typedef enum {
    JRN_REGISTER = 0,
    JRN_LOG,
    JRN_UPDATE,
    JRN_REMOVE
} JournalKind;

typedef struct {
    char game[ID_CAP];
    int64_t score;
    int64_t minutes;
    int64_t seq;
} Performance;

typedef struct {
    char athlete_id[ID_CAP];
    char sport[SPORT_CAP];
    Performance records[MAX_RECORDS];
    int record_count;
} Athlete;

typedef struct {
    Athlete athletes[MAX_ATHLETES];
    int athlete_count;
    int64_t next_seq;
} Registry;

typedef struct {
    JournalKind kind;
    char athlete_id[ID_CAP];
    char game[ID_CAP];
    int64_t score;
    int64_t minutes;
    int64_t seq;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

typedef struct {
    char command[ID_CAP];
    int count;
    char keys[LEX_MAX_TOKENS][ID_CAP];
    char values[LEX_MAX_TOKENS][TOKEN_CAP];
} LexLine;

typedef struct {
    bool ok;
    bool stop;
    char error[32];
    int line_count;
    char lines[MAX_OUT_LINES][LINE_CAP];
} Response;

typedef struct {
    int64_t games;
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t best;
    int64_t worst;
    int64_t spread;
    int64_t consistency;
    int64_t minutes;
    int64_t delta;
    int64_t outliers;
} ReportStats;

typedef struct {
    char athlete[ID_CAP];
    int64_t best;
    int64_t total;
    int games;
} RankRow;

typedef struct {
    int total;
    RankRow rows[MAX_RANK_ROWS];
    int row_count;
} Ranking;

StatusCode lex_parse_line(const char *line, LexLine *out);
StatusCode lex_read_id(const char *text, char *dest, size_t cap);
StatusCode lex_read_bounded(const char *text, int64_t low, int64_t high, int64_t *out);
const char *lex_value(const LexLine *line, const char *key);
bool lex_require_exact(const LexLine *line, const char *const *keys, int key_count);
bool lex_require_optional(const LexLine *line, const char *const *required, int required_count,
                          const char *const *optional, int optional_count);
const char *st_text(StatusCode status);

bool dom_valid_sport(const char *sport);
StatusCode dom_make_athlete(Athlete *athlete, const char *athlete_id, const char *sport);
StatusCode dom_make_performance(Performance *record, const char *game,
                                int64_t score, int64_t minutes, int64_t seq);

void reg_init(Registry *registry);
Athlete *reg_find(Registry *registry, const char *athlete_id);
Athlete *reg_lookup(Registry *registry, const char *athlete_id, StatusCode *status);
StatusCode reg_register(Registry *registry, const char *athlete_id, const char *sport);
StatusCode reg_log(Registry *registry, const char *athlete_id, const char *game,
                   int64_t score, int64_t minutes, Performance *out);
StatusCode reg_update(Registry *registry, const char *athlete_id, const char *game,
                      int64_t score, int64_t minutes, Performance *out,
                      int64_t *old_score, int64_t *old_minutes);
StatusCode reg_remove(Registry *registry, const char *athlete_id, const char *game,
                      Performance *out);
void reg_drop_athlete(Registry *registry, const char *athlete_id);
void reg_drop_game(Registry *registry, const char *athlete_id, const char *game);
StatusCode reg_restore_game(Registry *registry, const char *athlete_id, const Performance *record);
StatusCode reg_restore_values(Registry *registry, const char *athlete_id, const char *game,
                              int64_t score, int64_t minutes, int64_t seq);

void jrn_init(Journal *journal);
StatusCode jrn_record(Journal *journal, const JournalEntry *entry);
bool jrn_pop(Journal *journal, JournalEntry *out);
int jrn_depth(const Journal *journal);

void resp_init(Response *response);
bool resp_add(Response *response, const char *line);
void resp_fail(Response *response, StatusCode status);

StatusCode ops_register(OperationEngine *engine, const char *athlete_id,
                        const char *sport, Response *response);
StatusCode ops_log(OperationEngine *engine, const char *athlete_id, const char *game,
                   int64_t score, int64_t minutes, Response *response);
StatusCode ops_update(OperationEngine *engine, const char *athlete_id, const char *game,
                      int64_t score, int64_t minutes, Response *response);
StatusCode ops_remove(OperationEngine *engine, const char *athlete_id, const char *game,
                      Response *response);
StatusCode ops_rollback(OperationEngine *engine, int64_t steps, Response *response);

StatusCode srch_leaderboard(const Registry *registry, const char *sport,
                            int64_t limit, Ranking *ranking);

StatusCode met_calculate(const Athlete *athlete, ReportStats *stats);
void met_format_report(const Athlete *athlete, const ReportStats *stats, Response *response);
void met_format_rank(const char *sport, const Ranking *ranking, Response *response);

#endif
