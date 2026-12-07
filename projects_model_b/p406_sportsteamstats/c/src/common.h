#ifndef SPORTSTEAMSTATS_COMMON_H
#define SPORTSTEAMSTATS_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define TEAM_ID_SIZE 17
#define TEAM_NAME_SIZE 25
#define COMMAND_SIZE 32
#define KEY_SIZE 24
#define VALUE_SIZE 128
#define MAX_PAIRS 16

#define GOALS_MAX 99
#define ASSISTS_MAX 99
#define SHOTS_MAX 999
#define POSSESSION_MAX 100
#define SCORE_CAP 10000

typedef enum {
  ST_OK = 0,
  ST_SYNTAX,
  ST_BAD_TYPE,
  ST_BAD_ARG,
  ST_RANGE,
  ST_DUP,
  ST_NOT_FOUND,
  ST_CONFLICT,
  ST_EMPTY,
  ST_UNKNOWN,
  ST_INTERNAL
} StatusCode;

typedef struct {
  int64_t gid;
  int64_t goals;
  int64_t assists;
  int64_t shots;
  int64_t possession;
} Game;

typedef struct {
  char id[TEAM_ID_SIZE];
  char name[TEAM_NAME_SIZE];
  int64_t next_gid;
  Game *games;
  size_t game_count;
  size_t game_cap;
} Team;

typedef struct {
  int64_t goals;
  int64_t assists;
  int64_t shots;
  int64_t possession;
} Totals;

typedef struct {
  Team *teams;
  size_t team_count;
  size_t team_cap;
  int64_t games_total;
} Registry;

typedef struct {
  Registry *snapshots;
  size_t snapshot_count;
  size_t snapshot_cap;
} Journal;

typedef struct {
  Registry registry;
  Journal journal;
} Engine;

typedef struct {
  bool empty;
  char command[COMMAND_SIZE];
  char keys[MAX_PAIRS][KEY_SIZE];
  char values[MAX_PAIRS][VALUE_SIZE];
  size_t count;
} ParsedLine;

typedef struct {
  char id[TEAM_ID_SIZE];
  char name[TEAM_NAME_SIZE];
  const char *grade;
  const char *trend;
  const char *insight;
  int64_t games;
  int64_t goals;
  int64_t assists;
  int64_t shots;
  int64_t possession_avg;
  int64_t goals_avg;
  int64_t assists_avg;
  int64_t shots_avg;
  int64_t accuracy;
  int64_t score;
  int64_t value;
} TeamStats;

const char *lex_status_name(StatusCode code);
StatusCode lex_split(const char *raw, ParsedLine *line);
StatusCode lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
const char *lex_get(const ParsedLine *line, const char *key);
StatusCode lex_validate(const ParsedLine *line, const char *const *required,
                       size_t required_count, const char *const *optional,
                       size_t optional_count);
bool lex_valid_id(const char *value);
bool lex_valid_name(const char *value);

void dom_team_init(Team *team, const char *id, const char *name);
void dom_team_free(Team *team);
bool dom_team_clone(const Team *source, Team *target);
bool dom_team_add_game(Team *team, int64_t gid, int64_t goals, int64_t assists,
                       int64_t shots, int64_t possession);
Game *dom_find_game(Team *team, int64_t gid);
bool dom_remove_game(Team *team, Game *game);
int64_t dom_accuracy(int64_t goals, int64_t shots);
int64_t dom_score_values(int64_t goals, int64_t assists, int64_t shots,
                         int64_t possession);
int64_t dom_score_totals(const Team *team, const Totals *totals);
const char *dom_grade(int64_t score);
Totals dom_totals(const Team *team);
const char *dom_insight(const Team *team, int64_t accuracy, int64_t possession_avg,
                        int64_t goals_avg);
const char *dom_trend(const Team *team);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
void reg_clear(Registry *registry);
bool reg_add(Registry *registry, const Team *team);
Team *reg_find(Registry *registry, const char *id);
const Team *reg_find_const(const Registry *registry, const char *id);
bool reg_copy(Registry *target, const Registry *source);
int64_t reg_recount(Registry *registry);
size_t reg_count(const Registry *registry);
int64_t reg_total_games(const Registry *registry);
bool reg_snapshot(const Registry *registry, Registry *target);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_capture(Journal *journal, const Registry *registry);
bool jrn_can_rollback(const Journal *journal, int64_t steps);
bool jrn_unwind(Journal *journal, int64_t steps, Registry *out);

void eng_init(Engine *engine);
void eng_free(Engine *engine);
StatusCode ops_register(Engine *engine, const ParsedLine *line, char *out, size_t cap);
StatusCode ops_record(Engine *engine, const ParsedLine *line, char *out, size_t cap);
StatusCode ops_update(Engine *engine, const ParsedLine *line, char *out, size_t cap);
StatusCode ops_remove(Engine *engine, const ParsedLine *line, char *out, size_t cap);
StatusCode ops_rollback(Engine *engine, const ParsedLine *line, char *out, size_t cap);

void met_aggregate(const Team *team, TeamStats *stats);
void met_print_team(const TeamStats *stats);
void met_print_all(const Registry *registry);
void met_print_rank(const char *metric, const TeamStats *rows, size_t count);
size_t srch_rank(const Registry *registry, const char *metric, int64_t top,
                 int64_t min_games, int64_t min_possession, TeamStats *rows,
                 size_t capacity);

#endif
