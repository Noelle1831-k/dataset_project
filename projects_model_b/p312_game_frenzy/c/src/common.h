#ifndef GAME_FRENZY_COMMON_H
#define GAME_FRENZY_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ID 16
#define MAX_TOKEN 96
#define MAX_TOKENS 32
#define MAX_ARGS 16
#define MAX_KEY 24
#define MAX_VALUE 96
#define MAX_PLAYERS 128
#define MAX_RESULT_LINES 32
#define MAX_TEXT 384
#define MAX_LINE 4096

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char key[MAX_KEY];
    char value[MAX_VALUE];
} Arg;

typedef struct {
    Arg items[MAX_ARGS];
    int count;
} ArgList;

typedef struct {
    char pid[MAX_ID + 1];
    char role[12];
    char item[8];
    int64_t base_hp;
    int64_t max_hp;
    int64_t hp;
    int64_t atk;
    int64_t defense;
    int64_t score;
    int64_t wins;
    int64_t losses;
    int64_t kos;
} Player;

typedef struct {
    int64_t tick;
    int count;
    Player players[MAX_PLAYERS];
} Snapshot;

typedef struct {
    int count;
    int64_t tick;
    Player players[MAX_PLAYERS];
} Registry;

typedef struct {
    Snapshot *frames;
    int depth;
    int capacity;
} Journal;

typedef struct {
    StatusCode status;
    int count;
    const char *error;
    char lines[MAX_RESULT_LINES][MAX_TEXT];
} Result;

typedef struct {
    bool has_role;
    const char *role;
    const char *status;
    bool has_min_score;
    int64_t min_score;
    bool has_min_hp;
    int64_t min_hp;
    bool has_max_hp;
    int64_t max_hp;
} FilterSpec;

typedef struct {
    int64_t mean_score;
    int64_t median_score;
    int64_t p90_score;
    int64_t top_score;
} MetricSet;

int lex_tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
bool lex_normalize_command(const char *token, char *output);
bool lex_valid_id(const char *value);
bool lex_parse_kv(char tokens[][MAX_TOKEN], int count, ArgList *args,
                  const char **error);
bool lex_parse_i64(const char *text, int64_t low, int64_t high,
                   int64_t *value, const char **error);
bool lex_has(const ArgList *args, const char *key);
const char *lex_get(const ArgList *args, const char *key);
bool lex_check_keys(const ArgList *args, const char *const *required,
                    int required_count, const char *const *allowed,
                    int allowed_count, const char **error);
bool lex_only_keys(const ArgList *args, const char *const *allowed,
                   int allowed_count);
void lex_upper_copy(const char *input, char *output, size_t capacity);
void lex_lower_copy(const char *input, char *output, size_t capacity);

void res_ok(Result *result, const char *line);
void res_line(Result *result, const char *line);
void res_error(Result *result, const char *error);

bool dom_role_exists(const char *role);
bool dom_gear_exists(const char *item);
bool dom_build_player(const char *pid, const char *role, Player *player,
                      const char **error);
bool dom_apply_gear(Player *player, const char *item, const char **error);
bool dom_alive(const Player *player);
int64_t dom_strike_damage(const Player *attacker, const Player *target);

void reg_init(Registry *registry);
int reg_add(Registry *registry, const Player *player);
Player *reg_find(Registry *registry, const char *pid);
const Player *reg_find_const(const Registry *registry, const char *pid);
int reg_count(const Registry *registry);
int reg_alive_count(const Registry *registry);
int64_t reg_total_kos(const Registry *registry);
void reg_snapshot(const Registry *registry, Snapshot *snapshot);
void reg_restore(Registry *registry, const Snapshot *snapshot);
int64_t reg_tick(const Registry *registry);
void reg_advance(Registry *registry, int64_t amount);

void jrn_init(Journal *journal);
void jrn_clear(Journal *journal);
bool jrn_push(Journal *journal, const Snapshot *snapshot);
const Snapshot *jrn_undo(Journal *journal, int64_t amount,
                         const char **error);
int jrn_depth(const Journal *journal);
void jrn_free(Journal *journal);

void ops_init(Registry *registry, Journal *journal, const ArgList *args,
              Result *result);
void ops_register(Registry *registry, Journal *journal, const ArgList *args,
                  Result *result);
void ops_equip(Registry *registry, Journal *journal, const ArgList *args,
               Result *result);
void ops_strike(Registry *registry, Journal *journal, const ArgList *args,
                Result *result);
void ops_step(Registry *registry, Journal *journal, const ArgList *args,
              Result *result);
void ops_rollback(Registry *registry, Journal *journal, const ArgList *args,
                  Result *result);

int srch_filter(const Registry *registry, const FilterSpec *spec,
                Player *selected);
void srch_sort(Player *players, int count, const char *mode);
int srch_top(Player *players, int count, const char *mode, int64_t limit,
             Player *selected);
int srch_leaderboard(const Registry *registry, int64_t limit,
                     Player *selected);

MetricSet met_evaluate(const Player *players, int count);
void met_render_player(const Player *player, char *output, size_t capacity);
void met_render_row(int index, const Player *player, char *output,
                    size_t capacity);
void met_render_rank(int index, const Player *player, char *output,
                     size_t capacity);

void rpt_build(Registry *registry, const ArgList *args, Result *result);
void cli_route(Registry *registry, Journal *journal, const char *command,
               const ArgList *args, Result *result);
int cli_run(void);

#endif
