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

#define REG_MAX 96
#define JOURNAL_MAX 1200
#define TOKEN_MAX 16
#define TOKEN_LEN 48
#define CLI_ARG_MAX 12
#define LINE_MAX_LEN 512
#define OUTPUT_CAP 8192

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_SYNTAX, ST_DUP, ST_RANGE, ST_ROLE,
    ST_WEAPON, ST_NOT_FOUND, ST_SELF, ST_AMMO, ST_DOWN, ST_HISTORY,
    ST_METRIC, ST_CMD, ST_NOMEM, ST_INTERNAL
} StatusCode;

typedef struct {
    char ident[17];
    char name[25];
    char role[12];
    char weapon[10];
    char status[5];
    int64_t hp;
    int64_t ammo;
    int64_t acc;
    int64_t bounty;
    int64_t kills;
} Combatant;

typedef struct {
    int64_t entities;
    int64_t up;
    int64_t down;
    int64_t kills;
    int64_t bounty;
} Counters;

typedef struct {
    char key[16];
    char value[40];
} KeyValue;

typedef struct {
    bool actionable;
    char command[16];
    KeyValue args[CLI_ARG_MAX];
    int argc;
} Parsed;

typedef struct {
    int64_t turn;
    int count;
    Combatant *clones;
} Snapshot;

typedef struct {
    char action[12];
    Snapshot *image;
} JournalEntry;

typedef struct {
    JournalEntry entries[JOURNAL_MAX];
    int count;
} Journal;

typedef struct {
    Combatant items[REG_MAX];
    int count;
    int64_t turn;
} Registry;

typedef struct {
    char attacker[17];
    char target[17];
    int64_t shots;
    int64_t hits;
    int64_t damage;
    int64_t target_hp;
    char status[5];
} EngageResult;

typedef struct {
    char ident[17];
    char field[12];
    char value[20];
} UpdateResult;

typedef struct {
    int64_t count;
    int64_t up;
    int64_t mean_hp;
    int64_t median_score;
    int64_t p90_score;
} Summary;

const char *status_text(StatusCode code);
StatusCode lex_command(const char *line, Parsed *parsed);
StatusCode lex_parse_i64(const char *text, int64_t low, int64_t high, int64_t *out);
int lex_key_index(const Parsed *parsed, const char *key);
StatusCode lex_require(const Parsed *parsed, const char *const *required,
                       size_t required_count, const char *const *optional,
                       size_t optional_count);

void dom_lower(char *dst, size_t cap, const char *src);
bool dom_is_role(const char *role);
bool dom_is_weapon(const char *weapon);
int64_t dom_defense(const char *role);
int64_t dom_score(const Combatant *entity);
void dom_clone(Combatant *dst, const Combatant *src);
StatusCode dom_read_text(const Parsed *parsed, const char *key,
                         char *dst, size_t cap);
StatusCode dom_read_int(const Parsed *parsed, const char *key, int64_t low,
                        int64_t high, bool optional, int64_t fallback,
                        int64_t *out);
StatusCode dom_build(const Parsed *parsed, Combatant *out);

StatusCode reg_add(Registry *reg, const Combatant *entity);
Combatant *reg_find(Registry *reg, const char *ident);
StatusCode reg_require(Registry *reg, const char *ident, Combatant **out);
StatusCode reg_remove(Registry *reg, const char *ident, Combatant *out);
int reg_all(Registry *reg, Combatant *out, int cap);
Snapshot *reg_snapshot(const Registry *reg);
void reg_restore(Registry *reg, const Snapshot *image);
Counters reg_aggregate(const Registry *reg);

void jrn_init(Journal *journal);
StatusCode jrn_record(Journal *journal, const Registry *reg, const char *action);
int jrn_size(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, int64_t steps, Registry *reg,
                        int64_t *remaining);
void jrn_clear(Journal *journal);

int64_t ops_checksum(const char *text);
int64_t ops_hit_chance(const Combatant *attacker, const Combatant *target,
                       const char *weapon, const char *distance);
int64_t ops_shot_damage(const Combatant *attacker, const Combatant *target,
                        const char *weapon, const char *distance);
StatusCode ops_register(Registry *reg, Journal *journal, const Parsed *parsed,
                        Combatant *out);
StatusCode ops_engage(Registry *reg, Journal *journal, const Parsed *parsed,
                      EngageResult *out);
StatusCode ops_update(Registry *reg, Journal *journal, const Parsed *parsed,
                      UpdateResult *out);
StatusCode ops_remove(Registry *reg, Journal *journal, const Parsed *parsed,
                      char *out_ident, size_t cap);

StatusCode srch_filter(const Combatant *entities, int count, const Parsed *parsed,
                       Combatant *out, int cap, int *out_count);
StatusCode srch_leaderboard(const Combatant *entities, int count,
                            const char *metric, int64_t limit, Combatant *out,
                            int cap, int *out_count);
int64_t srch_metric(const Combatant *entity, const char *metric);

int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int64_t percent);
Summary met_summarize(const Combatant *entities, int count);
void met_combatant(const Combatant *entity, char *out, size_t cap);
int met_format_filter(const Combatant *entities, int count, char *out, size_t cap);
int met_format_leaderboard(const char *metric, const Combatant *entities,
                           int count, char *out, size_t cap);

int run_cli(void);

#endif
