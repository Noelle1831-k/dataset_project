#ifndef ARENA_COMMON_H
#define ARENA_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ARENA_MAX_TOKENS 10
#define ARENA_MAX_LINE 240
#define ARENA_MAX_PLAYERS 48
#define ARENA_MAX_ATK 60
#define ARENA_MAX_ARMOR 40
#define ARENA_QUERY_LINES 64

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_TYPE,
    ST_RANGE,
    ST_EXISTS,
    ST_STATE,
    ST_FULL,
    ST_FUNDS,
    ST_LIMIT,
    ST_TARGET,
    ST_MEMORY
} StatusCode;

typedef struct {
    char key[16];
    char value[ARENA_MAX_LINE + 1];
} Option;

typedef struct {
    bool blank;
    char command[16];
    int nopts;
    Option opts[ARENA_MAX_TOKENS];
} ParsedLine;

typedef struct {
    int64_t id;
    char name[17];
    char team[8];
    char weapon[10];
    int max_hp;
    int hp;
    int atk;
    int armor;
    char status[8];
    int64_t score;
    int64_t kills;
    int64_t credits;
} Player;

typedef struct {
    Player players[ARENA_MAX_PLAYERS];
    int count;
} Registry;

typedef struct {
    Player roster[ARENA_MAX_PLAYERS];
    int nplayers;
    int64_t tick;
    char label[16];
} JournalFrame;

typedef struct {
    JournalFrame *frames;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    bool ok;
    char code[16];
    char line[256];
} OpsResult;

typedef struct {
    bool ok;
    char code[16];
    char lines[ARENA_QUERY_LINES][256];
    int nlines;
} QueryResult;

typedef struct {
    Registry *registry;
    Journal *journal;
    int64_t tick;
} OperationEngine;

typedef struct {
    int64_t players;
    int64_t alive;
    int64_t down;
    int64_t red;
    int64_t blue;
    int64_t total_score;
    int64_t avg_score;
    int64_t median;
    int64_t p25;
    int64_t p75;
    int64_t max_score;
    int64_t min_score;
    int64_t outliers;
} MetricsData;

int lex_parse_line(const char *line, ParsedLine *out);
int lex_parse_int(const char *raw, int64_t *value, char err[16]);
bool lex_find_option(const ParsedLine *parsed, const char *key, const char **value);
bool lex_ensure_options(const ParsedLine *parsed,
                        const char *const *allowed, int nallowed,
                        const char *const *required, int nrequired,
                        char err[16]);
bool lex_read_int(const ParsedLine *parsed, const char *key,
                  int64_t low, int64_t high, int64_t *value, char err[16]);
bool lex_read_choice(const ParsedLine *parsed, const char *key,
                     const char *const *choices, int nchoices, bool required,
                     char *out, size_t out_size, char err[16]);

void dom_build_player(int64_t id, const char *name, const char *team,
                      const char *weapon, Player *out);
bool dom_is_alive(const Player *player);
void dom_mark_downed(Player *player);

void reg_init(Registry *registry);
bool reg_contains_id(const Registry *registry, int64_t id);
bool reg_contains_name(const Registry *registry, const char *name);
Player *reg_get(Registry *registry, int64_t id);
bool reg_add(Registry *registry, const Player *player);
int reg_count(const Registry *registry);
int reg_alive_count(const Registry *registry);
int reg_down_count(const Registry *registry);
int reg_team_count(const Registry *registry, const char *team);
int64_t reg_total_score(const Registry *registry);
void reg_snapshot(const Registry *registry, Player out[ARENA_MAX_PLAYERS], int *count);
void reg_restore(Registry *registry, const Player *roster, int count);

void jrn_init(Journal *journal);
bool jrn_push(Journal *journal, const Player *roster, int count,
              int64_t tick, const char *label);
size_t jrn_size(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, int steps, JournalFrame **frame);
void jrn_free(Journal *journal);

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal);
bool ops_register(OperationEngine *engine, const ParsedLine *parsed, OpsResult *result);
bool ops_act(OperationEngine *engine, const ParsedLine *parsed, OpsResult *result);
bool ops_upgrade(OperationEngine *engine, const ParsedLine *parsed, OpsResult *result);
bool ops_rollback(OperationEngine *engine, const ParsedLine *parsed, OpsResult *result);

void srch_filter(const Registry *registry, const ParsedLine *parsed, QueryResult *result);
void srch_leaderboard(const Registry *registry, const ParsedLine *parsed, QueryResult *result);

void met_compute(const Registry *registry, MetricsData *data);
void met_report(const Registry *registry, int64_t tick, char *out, size_t out_size);

#endif
