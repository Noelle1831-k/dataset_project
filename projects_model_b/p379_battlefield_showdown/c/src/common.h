#ifndef BATTLEFIELD_COMMON_H
#define BATTLEFIELD_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_UNITS 128
#define MAX_ARGS 12
#define JOURNAL_CAP 64
#define LINE_CAP 256
#define LINE_MAX_COUNT (MAX_UNITS + 8)

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_INACTIVE,
    ST_SELF_TARGET,
    ST_SAME_TEAM,
    ST_ROLLBACK
} StatusCode;

typedef enum { TEAM_NONE = 0, TEAM_ALPHA, TEAM_BETA } Team;
typedef enum {
    WEAPON_NONE = 0, WEAPON_RIFLE, WEAPON_SMG, WEAPON_SNIPER, WEAPON_SHOTGUN
} Weapon;
typedef enum {
    TACTIC_NONE = 0, TACTIC_ASSAULT, TACTIC_COVER, TACTIC_FLANK
} Tactic;
typedef enum { UNIT_ACTIVE = 0, UNIT_DOWN } UnitStatus;

typedef struct {
    char callsign[17];
    Team team;
    Weapon weapon;
    int64_t hp;
    int64_t max_hp;
    int64_t armor;
    int64_t damage;
    int64_t kills;
    UnitStatus status;
    char last_zone[17];
} Unit;

typedef struct {
    int64_t pressure;
    char holder[17];
} Zone;

typedef struct {
    int64_t tick;
    int unit_count;
    Unit units[MAX_UNITS];
    Zone zones[3];
} Snapshot;

typedef struct {
    char key[16];
    char value[40];
} LexArg;

typedef struct {
    bool ok;
    char verb[16];
    int arg_count;
    LexArg args[MAX_ARGS];
    char code[24];
} LexResult;

typedef struct {
    int line_count;
    char lines[LINE_MAX_COUNT][LINE_CAP];
} LineList;

typedef struct {
    char label[16];
    Snapshot snapshot;
} JournalEntry;

typedef struct {
    int start;
    int count;
    JournalEntry entries[JOURNAL_CAP];
} JournalLog;

typedef struct {
    int count;
    Unit units[MAX_UNITS];
    Zone zones[3];
    int64_t tick;
} Registry;

typedef struct {
    StatusCode status;
    int line_count;
    char lines[2][LINE_CAP];
} OpResult;

typedef struct {
    Registry *registry;
    JournalLog *journal;
} OperationEngine;

typedef struct {
    bool use_team;
    Team team;
    bool use_status;
    UnitStatus status;
    bool use_weapon;
    Weapon weapon;
    bool use_min_hp;
    int64_t min_hp;
} UnitFilter;

const char *status_text(StatusCode status);
void ll_add(LineList *list, const char *line);

bool lex_parse(const char *line, LexResult *result);
const char *lex_ensure_keys(const LexResult *result, const char *const *keys,
                            int key_count);
bool lex_has(const LexResult *result, const char *key);
bool lex_read_int(const LexResult *result, const char *key, int64_t low,
                  int64_t high, bool required, int64_t fallback,
                  int64_t *value, const char **error);
bool lex_read_enum(const LexResult *result, const char *key,
                   const char *const *choices, int choice_count,
                   bool required, const char *fallback, char *value,
                   size_t capacity, const char **error);
bool lex_read_callsign(const LexResult *result, const char *key,
                       char *value, size_t capacity, const char **error);

const char *dom_team_name(Team team);
const char *dom_weapon_name(Weapon weapon);
const char *dom_tactic_name(Tactic tactic);
const char *dom_status_name(UnitStatus status);
bool dom_team_from(const char *text, Team *team);
bool dom_weapon_from(const char *text, Weapon *weapon);
bool dom_tactic_from(const char *text, Tactic *tactic);
bool dom_status_from(const char *text, UnitStatus *status);
int64_t dom_weapon_base(Weapon weapon);
int64_t dom_weapon_rate(Weapon weapon);
int64_t dom_tactic_bps(Tactic tactic);
Unit dom_create_unit(const char *callsign, Team team, Weapon weapon,
                     int64_t hp, int64_t armor);
int64_t dom_unit_score(const Unit *unit);
Zone dom_zone_initial(void);
const char *dom_zone_holder(int64_t pressure);

void reg_init(Registry *registry);
bool reg_add(Registry *registry, const Unit *unit);
Unit *reg_get(Registry *registry, const char *callsign);
int reg_size(const Registry *registry);
int reg_active_count(const Registry *registry);
int reg_all_units(const Registry *registry, Unit *out, int capacity);
int reg_team_units(const Registry *registry, Team team, Unit *out,
                   int capacity);
void reg_export(const Registry *registry, Snapshot *snapshot);
void reg_restore(Registry *registry, const Snapshot *snapshot);
Zone *reg_zone(Registry *registry, const char *name);
void reg_bump_tick(Registry *registry);

void jrn_init(JournalLog *journal);
void jrn_capture(JournalLog *journal, const Registry *registry,
                 const char *label);
int jrn_count(const JournalLog *journal);
bool jrn_replay(JournalLog *journal, int64_t steps, Snapshot *snapshot);

void ops_bind(OperationEngine *engine, Registry *registry,
              JournalLog *journal);
void ops_initialize(OperationEngine *engine, const char *callsign, Team team,
                    Weapon weapon, int64_t hp, int64_t armor,
                    OpResult *result);
void ops_engage(OperationEngine *engine, const char *attacker_id,
                const char *target_id, Tactic tactic, OpResult *result);
void ops_secure(OperationEngine *engine, const char *callsign,
                const char *zone_name, OpResult *result);
void ops_rollback(OperationEngine *engine, int64_t steps, OpResult *result);
void ops_status(const OperationEngine *engine, char *buffer, size_t capacity);

bool srch_is_sort_key(const char *key);
bool srch_matches(const Unit *unit, const UnitFilter *filter);
int srch_filter(const Unit *units, int count, const UnitFilter *filter,
                Unit *out, int capacity);
void srch_sort(Unit *units, int count, const char *key, bool descending);
int srch_rank(const Unit *units, int count, const char *metric, int64_t limit,
              Unit *out, int capacity);
int64_t srch_metric_value(const Unit *unit, const char *metric);

int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int64_t pct);
int64_t met_outliers(const int64_t *values, int count);
int64_t met_holder_count(const Registry *registry, Team team);
int64_t met_team_score(const Registry *registry, Team team);
void met_format_unit(const Unit *unit, char *buffer, size_t capacity);
void met_format_team(const Registry *registry, Team team, char *buffer,
                     size_t capacity);
void met_summary(const Registry *registry, char *buffer, size_t capacity);
void met_report(const Registry *registry, const char *metric, int64_t limit,
                LineList *out);

#endif
