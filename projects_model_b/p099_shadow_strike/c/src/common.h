#ifndef SHADOW_STRIKE_COMMON_H
#define SHADOW_STRIKE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_LINE 512
#define MAX_TOKENS 18
#define MAX_ARGS 17
#define MAX_ID 16
#define MAX_KEY 16
#define MAX_VALUE 64
#define MAX_TOKEN 128
#define MAX_AGENTS 128
#define MAX_TARGETS 128
#define JOURNAL_CAP 2048

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef enum { MISSION_ACTIVE = 0, MISSION_FAILED, MISSION_COMPLETED } MissionStatus;

typedef struct {
    char key[MAX_KEY];
    char value[MAX_VALUE];
} LexArg;

typedef struct {
    char command[16];
    int argc;
    LexArg args[MAX_ARGS];
} Parsed;

typedef struct {
    char mission_id[MAX_ID + 1];
    int64_t security;
    int64_t alert_limit;
    int64_t turn_limit;
    int64_t alert;
    int64_t turn;
    int64_t silent_hits;
    MissionStatus status;
} Mission;

typedef struct {
    char agent_id[MAX_ID + 1];
    int64_t stealth;
    int64_t skill;
    int64_t strikes;
    int64_t detections;
    int64_t score;
} Agent;

typedef struct {
    char target_id[MAX_ID + 1];
    int64_t guard;
    int64_t value;
    bool active;
} Target;

typedef struct {
    Agent agents[MAX_AGENTS];
    int agent_count;
    Target targets[MAX_TARGETS];
    int target_count;
} Registry;

typedef struct {
    char kind[12];
    char first_id[MAX_ID + 1];
    char second_id[MAX_ID + 1];
    int64_t score;
    int64_t strikes;
    int64_t detections;
    bool target_active;
    int64_t alert;
    int64_t turn;
    MissionStatus status;
    int64_t silent_hits;
} JournalEntry;

typedef struct {
    JournalEntry entries[JOURNAL_CAP];
    int count;
} Journal;

typedef struct {
    bool initialized;
    Mission mission;
    Registry registry;
    Journal journal;
} Engine;

typedef struct {
    bool is_agent;
    Agent agent;
    Target target;
} DeployResult;

typedef struct {
    char agent_id[MAX_ID + 1];
    char target_id[MAX_ID + 1];
    bool hit;
    bool silent;
    int64_t points;
    int64_t alert;
    int64_t turn;
    MissionStatus status;
} StrikeResult;

typedef struct {
    int reverted;
    Mission mission;
} RollbackResult;

typedef struct {
    int64_t agents;
    int64_t targets;
    int64_t active_targets;
    int64_t eliminated;
    int64_t silent_hits;
    int64_t completion_bp;
    int64_t average_score;
    int64_t median_score;
    int64_t max_score;
    int64_t efficiency_bp;
} Metrics;

const char *lex_tokenize(const char *line, Parsed *parsed);
bool lex_has(const Parsed *parsed, const char *key);
const char *lex_ensure_keys(const Parsed *parsed, const char *allowed[], int count);
const char *lex_require_int(const Parsed *parsed, const char *key,
                            int64_t low, int64_t high, int64_t *out);
const char *lex_optional_int(const Parsed *parsed, const char *key,
                             int64_t low, int64_t high, int64_t fallback,
                             int64_t *out);
const char *lex_require_id(const Parsed *parsed, const char *key, char out[MAX_ID + 1]);

Mission dom_make_mission(const char *id, int64_t security, int64_t alert_limit,
                         int64_t turn_limit);
Agent dom_make_agent(const char *id, int64_t stealth, int64_t skill);
Target dom_make_target(const char *id, int64_t guard, int64_t value);
int64_t dom_attack(const Agent *agent);
int64_t dom_defense(const Target *target, const Mission *mission);
bool dom_success(const Agent *agent, const Target *target, const Mission *mission);
bool dom_silent(const Agent *agent, const Target *target, const Mission *mission);
int64_t dom_exposure(const Agent *agent, const Target *target, const Mission *mission);
int64_t dom_points(const Target *target, bool silent);
MissionStatus dom_status(const Mission *mission, int64_t active_targets);
const char *dom_status_name(MissionStatus status);

void reg_init(Registry *registry);
const char *reg_add_agent(Registry *registry, const Agent *agent);
const char *reg_add_target(Registry *registry, const Target *target);
int reg_find_agent(const Registry *registry, const char *id);
int reg_find_target(const Registry *registry, const char *id);
Agent *reg_agent_mut(Registry *registry, const char *id);
Target *reg_target_mut(Registry *registry, const char *id);
bool reg_remove_agent(Registry *registry, const char *id);
bool reg_remove_target(Registry *registry, const char *id);
int64_t reg_agent_count(const Registry *registry);
int64_t reg_target_count(const Registry *registry);
int64_t reg_active_targets(const Registry *registry);
int64_t reg_eliminated_targets(const Registry *registry);
int64_t reg_total_score(const Registry *registry);

void jrn_init(Journal *journal);
int jrn_depth(const Journal *journal);
void jrn_record_deploy(Journal *journal, const char *kind, const char *id);
void jrn_record_strike(Journal *journal, const Agent *agent,
                       const Target *target, const Mission *mission);
const char *jrn_rollback(Journal *journal, int steps, Registry *registry,
                         Mission *mission, int *reverted);

void ops_init(Engine *engine);
const char *ops_initialize(Engine *engine, const Parsed *parsed);
const char *ops_deploy(Engine *engine, const Parsed *parsed, DeployResult *result);
const char *ops_strike(Engine *engine, const Parsed *parsed, StrikeResult *result);
const char *ops_rollback(Engine *engine, int steps, RollbackResult *result);

int srch_filter_agents(const Registry *registry, const char *status,
                       const char *sort_key, int64_t limit, Agent rows[]);
int srch_filter_targets(const Registry *registry, const char *status,
                        const char *sort_key, int64_t limit, Target rows[]);
int srch_leaderboard(const Registry *registry, int64_t limit, Agent rows[]);

int64_t met_median(const int64_t values[], int count);
Metrics met_evaluate(const Registry *registry, const Mission *mission);
void met_format_state(const Registry *registry, const Mission *mission,
                      char out[], size_t size);
void met_format_metrics(const Registry *registry, const Mission *mission,
                        char out[], size_t size);
int met_format_leaderboard(const Agent rows[], int count, char out[][256],
                           size_t size);

#endif
