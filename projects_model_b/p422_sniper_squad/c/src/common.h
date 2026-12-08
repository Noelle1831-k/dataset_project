#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ID 17
#define MAX_TOKEN 64
#define MAX_TOKENS 16
#define MAX_KV 16
#define MAX_KEY 32
#define MAX_ENTITIES 96
#define MAX_JOURNAL 1024
#define MAX_LINE_OUT 512
#define MAX_RESULT_LINES 3

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_RANGE,
    ST_NO_INIT, ST_DUP, ST_BUDGET, ST_CONFLICT, ST_STATE, ST_ROLLBACK, ST_UNKNOWN
} StatusCode;
typedef enum { SNIPER_READY = 0, SNIPER_ASSIGNED = 1 } SniperStatus;
typedef enum { MISSION_OPEN = 0, MISSION_ASSIGNED, MISSION_CLEARED, MISSION_FAILED } MissionStatus;
typedef enum { WEAPON_LIGHT = 0, WEAPON_HEAVY = 1 } Weapon;

typedef struct {
    char id[MAX_ID];
    int skill;
    int stealth;
    Weapon weapon;
    SniperStatus status;
    int cleared;
} Sniper;

typedef struct {
    char id[MAX_ID];
    int threat;
    int difficulty;
    int reward;
    MissionStatus status;
    char sniper_id[MAX_ID];
    bool paired;
} Mission;

typedef struct {
    bool initialized;
    int64_t budget;
    Sniper snipers[MAX_ENTITIES];
    int sniper_count;
    Mission missions[MAX_ENTITIES];
    int mission_count;
} Registry;

typedef struct {
    Registry *frames;
    int count;
    int capacity;
} JournalLog;

typedef struct {
    char keys[MAX_KV][MAX_KEY];
    char values[MAX_KV][MAX_TOKEN];
    int count;
} KeyMap;

typedef struct {
    StatusCode code;
    int line_count;
    char lines[MAX_RESULT_LINES][MAX_LINE_OUT];
} OpResult;

typedef struct {
    Sniper items[MAX_ENTITIES];
    int total;
    int count;
} Selection;

StatusCode lex_tokenize(const char *line, char tokens[MAX_TOKENS][MAX_TOKEN], int *count);
StatusCode lex_parse_kv(char tokens[MAX_TOKENS][MAX_TOKEN], int count, KeyMap *out);
StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_id(const char *text, char out[MAX_ID]);
const char *lex_get(const KeyMap *pairs, const char *key);
bool lex_keys(const KeyMap *pairs, const char *required, const char *optional);

int64_t dom_sniper_cost(int skill, int stealth, Weapon weapon);
int dom_shot_power(int skill, int stealth, Weapon weapon);
int dom_mission_target(int threat, int difficulty);
StatusCode dom_build_sniper(const char *id, int skill, int stealth,
                            const char *weapon, Sniper *out);
StatusCode dom_build_mission(const char *id, int threat, int difficulty,
                             int reward, Mission *out);
int dom_power(const Sniper *sniper);
int dom_target(const Mission *mission);
const char *dom_sniper_status(SniperStatus status);
const char *dom_mission_status(MissionStatus status);

void reg_reset(Registry *registry, int64_t budget);
void reg_clear(Registry *registry);
void reg_add_sniper(Registry *registry, const Sniper *sniper);
void reg_add_mission(Registry *registry, const Mission *mission);
Sniper *reg_find_sniper(Registry *registry, const char *id);
Mission *reg_find_mission(Registry *registry, const char *id);
int reg_sniper_count(const Registry *registry);
int reg_mission_count(const Registry *registry);
void reg_tally(const Registry *registry, int *cleared, int *failed);
void reg_restore(Registry *registry, const Registry *snapshot);

bool jrn_init(JournalLog *journal);
void jrn_free(JournalLog *journal);
StatusCode jrn_reset(JournalLog *journal, const Registry *state);
StatusCode jrn_commit(JournalLog *journal, const Registry *state);
int jrn_depth(const JournalLog *journal);
StatusCode jrn_rollback(JournalLog *journal, int64_t steps, Registry *out, int *remaining);

OpResult ops_init(Registry *registry, JournalLog *journal, const KeyMap *pairs);
OpResult ops_recruit(Registry *registry, JournalLog *journal, const KeyMap *pairs);
OpResult ops_mission(Registry *registry, JournalLog *journal, const KeyMap *pairs);
OpResult ops_assign(Registry *registry, JournalLog *journal, const KeyMap *pairs);
OpResult ops_fire(Registry *registry, JournalLog *journal, const KeyMap *pairs);

StatusCode srch_field_value(const Sniper *sniper, const char *field, int *out);
StatusCode srch_select(const Registry *registry, const char *field, int low, int high,
                       bool descending, int limit, Selection *out);
StatusCode srch_leaderboard(const Registry *registry, const char *field, int limit,
                            Selection *out);

int64_t met_mean(const Sniper *snipers, int count);
int met_median(const Sniper *snipers, int count);
int met_percentile(const Sniper *snipers, int count, int numerator, int denominator);
void met_summary(const Registry *registry, char out[MAX_LINE_OUT]);
void met_render_sniper(const Sniper *sniper, char out[MAX_LINE_OUT]);
void met_render_mission(const Mission *mission, char out[MAX_LINE_OUT]);
