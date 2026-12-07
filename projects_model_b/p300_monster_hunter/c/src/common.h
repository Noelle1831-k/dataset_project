#ifndef MONSTER_COMMON_H
#define MONSTER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_HUNTERS 128
#define MAX_MONSTERS 6
#define MAX_JOURNAL 2048
#define MAX_ARGS 8
#define MAX_ID 12
#define MAX_KEY 24
#define MAX_VALUE 40
#define MAX_LINE 1024
#define MAX_OUTPUT 4096

typedef enum {
    ST_OK = 0,
    ST_EMPTY,
    ST_BAD_ARG,
    ST_UNKNOWN_CMD,
    ST_DUP_ID,
    ST_NO_HUNTER,
    ST_NO_MONSTER,
    ST_TIER,
    ST_COINS,
    ST_NO_HISTORY
} StatusCode;

typedef struct {
    char key[MAX_KEY];
    char value[MAX_VALUE];
} Arg;

typedef struct {
    Arg items[MAX_ARGS];
    int count;
} Args;

typedef struct {
    char id[MAX_ID];
    int weapon;
    int armor;
    int rank;
    int hunts;
    int64_t score;
    int64_t coins;
} Hunter;

typedef struct {
    char id[MAX_ID];
    char zone[16];
    int64_t threat;
    int64_t reward;
} Monster;

enum { JRN_CRAFT = 0, JRN_HUNT = 1 };

typedef struct {
    char hunter_id[MAX_ID];
    int kind;
    int64_t delta;
    Hunter snapshot;
} JournalEntry;

typedef struct {
    JournalEntry items[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    Hunter hunters[MAX_HUNTERS];
    int hunter_count;
    Monster monsters[MAX_MONSTERS];
    int monster_count;
} Registry;

typedef struct {
    int64_t mean;
    int64_t median;
    int64_t p90;
    int outliers;
} Stats;

const char *st_name(StatusCode status);

StatusCode lex_parse_line(char *line, char *command, size_t command_cap, Args *args);
int64_t lex_parse_int(const char *value, int64_t low, int64_t high,
                      StatusCode *status);
bool lex_id_valid(const char *value);
const char *lex_arg(const Args *args, const char *key);
bool lex_require_keys(const Args *args, const char **required, int required_count,
                      const char **optional, int optional_count, StatusCode *status);
const char *lex_literal(const char *value, const char **choices, int count,
                        StatusCode *status);

void dom_monster_catalog(Monster *out, int *count);
int dom_weapon_tier(const char *name);
int dom_armor_tier(const char *name);
int dom_tactic_bonus(const char *name);
const char *dom_weapon_name(int tier);
const char *dom_armor_name(int tier);
bool dom_zone_valid(const char *zone);
void dom_make_hunter(Hunter *hunter, const char *id, int weapon, int armor, int rank);
int64_t dom_attack(const Hunter *hunter, const char *tactic);
void dom_hunt_rewards(const Hunter *hunter, const Monster *monster,
                      const char *tactic, bool *won, int64_t *score_gain,
                      int64_t *coin_gain);
int dom_rank_after_hunt(int current_rank, int hunts);

void reg_init(Registry *reg);
bool reg_add_hunter(Registry *reg, const Hunter *hunter);
bool reg_has_hunter(const Registry *reg, const char *id);
Hunter *reg_find_hunter(Registry *reg, const char *id);
const Hunter *reg_find_hunter_const(const Registry *reg, const char *id);
const Monster *reg_find_monster(const Registry *reg, const char *id);
int reg_all_hunters(Registry *reg, Hunter **out, int cap);
int reg_hunter_count(const Registry *reg);
int64_t reg_total_score(const Registry *reg);
int64_t reg_total_hunts(const Registry *reg);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const Hunter *hunter, int kind, int64_t delta);
int jrn_count_for(const Journal *journal, const char *hunter_id);
StatusCode jrn_rollback(Journal *journal, Hunter *hunter, int steps,
                        int *actual, int *removed);
int jrn_score_gains(const Journal *journal, const char *hunter_id,
                    int64_t *out, int cap);

StatusCode ops_register(Registry *reg, const Args *args, char *out, size_t cap);
StatusCode ops_hunt(Registry *reg, Journal *journal, const Args *args,
                    char *out, size_t cap);
StatusCode ops_craft(Registry *reg, Journal *journal, const Args *args,
                     char *out, size_t cap);
StatusCode ops_rollback(Registry *reg, Journal *journal, const Args *args,
                        char *out, size_t cap);

StatusCode srch_filter(const Registry *reg, const Args *args, char *out, size_t cap);
StatusCode srch_leaderboard(Registry *reg, const Args *args, char *out, size_t cap);

void met_compute(const int64_t *values, int count, Stats *stats);
StatusCode met_report(Registry *reg, const Journal *journal, const Args *args,
                      char *out, size_t cap);

#endif
