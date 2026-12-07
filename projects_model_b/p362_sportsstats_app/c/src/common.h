#ifndef SPORTSSTATS_COMMON_H
#define SPORTSSTATS_COMMON_H

#include <ctype.h>
#include <inttypes.h>
#include <limits.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FIELD_MAX 12
#define REG_MAX 256
#define ID_SIZE 17
#define NAME_SIZE 25
#define TEAM_SIZE 25
#define SPORT_SIZE 17
#define ERROR_SIZE 192

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_RANGE,
    ST_DUPLICATE,
    ST_NOT_FOUND,
    ST_ROLLBACK,
    ST_EMPTY
} StatusCode;

typedef struct {
    char key[24];
    char value[64];
} Field;

typedef struct {
    char command[32];
    Field fields[FIELD_MAX];
    int field_count;
} Parsed;

typedef struct {
    char id[ID_SIZE];
    char name[NAME_SIZE];
    char sport[SPORT_SIZE];
    char team[TEAM_SIZE];
    int64_t rating;
    int64_t games;
    int64_t wins;
    int64_t draws;
    int64_t points;
    int64_t assists;
    int64_t minutes;
} Player;

typedef struct {
    Player players[REG_MAX];
    int count;
} Registry;

typedef struct {
    Registry *snapshots;
    int length;
    int capacity;
} Journal;

typedef struct {
    char id[ID_SIZE];
    int64_t points;
    int64_t assists;
    int64_t minutes;
    char result[8];
} RecordValues;

typedef struct {
    char id[ID_SIZE];
    bool has_name;
    bool has_team;
    bool has_rating;
    char name[NAME_SIZE];
    char team[TEAM_SIZE];
    int64_t rating;
} UpdateValues;

typedef struct {
    const Player *items[REG_MAX];
    int count;
} PlayerList;

typedef struct {
    char metric[16];
    int64_t top;
    bool has_sport;
    char sport[SPORT_SIZE];
    int64_t min_games;
} LeaderboardQuery;

typedef struct {
    bool player_report;
    char id[ID_SIZE];
    bool has_sport;
    char sport[SPORT_SIZE];
    int64_t min_games;
} ReportQuery;

typedef struct {
    int64_t count;
    int64_t mean_impact;
    int64_t median_points;
    int64_t p90_impact;
    const Player *leader;
} Summary;

typedef struct {
    Registry *registry;
    Journal *journal;
} Engine;

extern char g_error_detail[ERROR_SIZE];

StatusCode err_status(StatusCode code, const char *format, ...);
void error_clear(void);
const char *status_name(StatusCode code);

StatusCode lex_parse_line(const char *line, Parsed *parsed);
StatusCode lex_parse_int(const char *text, int64_t low, int64_t high,
                         const char *key, int64_t *value);
StatusCode lex_ident(const char *text, const char *key, size_t maximum, char *out);
const char *lex_get(const Parsed *parsed, const char *key);
bool lex_has(const Parsed *parsed, const char *key);
StatusCode lex_require(const Parsed *parsed, const char *names[], int count);
StatusCode lex_reject_unknown(const Parsed *parsed, const char *allowed[], int count);

bool dom_valid_sport(const char *sport);
int64_t dom_impact(const Player *player);
int64_t dom_efficiency(const Player *player);
int64_t dom_metric(const Player *player, const char *metric);
StatusCode dom_parse_register(const Parsed *parsed, Player *out);
StatusCode dom_parse_record(const Parsed *parsed, RecordValues *out);
StatusCode dom_parse_update(const Parsed *parsed, UpdateValues *out);

void reg_init(Registry *registry);
bool reg_has(const Registry *registry, const char *id);
Player *reg_find(Registry *registry, const char *id);
bool reg_add(Registry *registry, const Player *player);
bool reg_remove(Registry *registry, const char *id);

void jrn_init(Journal *journal);
int jrn_history(const Journal *journal);
bool jrn_capture(Journal *journal, const Registry *registry);
StatusCode jrn_rewind(Journal *journal, Registry *registry, int64_t steps,
                      int *remaining);
void jrn_free(Journal *journal);

void eng_init(Engine *engine, Registry *registry, Journal *journal);
StatusCode eng_register(Engine *engine, const Parsed *parsed, char *out, size_t cap);
StatusCode eng_record(Engine *engine, const Parsed *parsed, char *out, size_t cap);
StatusCode eng_update(Engine *engine, const Parsed *parsed, char *out, size_t cap);
StatusCode eng_remove(Engine *engine, const Parsed *parsed, char *out, size_t cap);
StatusCode eng_rollback(Engine *engine, const Parsed *parsed, char *out, size_t cap);

StatusCode srch_parse_leaderboard(const Parsed *parsed, LeaderboardQuery *query);
StatusCode srch_parse_report(const Parsed *parsed, ReportQuery *query);
StatusCode srch_filter(const Registry *registry, bool has_sport, const char *sport,
                       int64_t min_games, PlayerList *list);
void srch_rank(PlayerList *list, const char *metric, int64_t top);

int met_summarize(const PlayerList *list, Summary *summary);
void met_print_player(const Player *player);
void met_print_ranking(const PlayerList *list, const char *metric);
void met_print_summary(const Summary *summary);

#endif
