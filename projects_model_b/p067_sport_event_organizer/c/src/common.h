#ifndef ENGINE_COMMON_H
#define ENGINE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define DOM_ID_MAX 16
#define DOM_ID_BUF 24
#define DOM_SPORT_BUF 8
#define DOM_STATUS_BUF 16

#define MAX_EVENTS 32
#define MAX_TEAMS_PER_EVENT 32
#define MAX_REFS_PER_EVENT 4
#define MAX_FIXTURES_PER_EVENT 64
#define MAX_JOURNAL 64
#define MAX_SCORE 99
#define MAX_SLOT 99
#define MAX_SEED 32

#define MAX_TOTAL_TEAMS (MAX_EVENTS * MAX_TEAMS_PER_EVENT)
#define MAX_TOTAL_REFS (MAX_EVENTS * MAX_REFS_PER_EVENT)
#define MAX_TOTAL_FIXTURES (MAX_EVENTS * MAX_FIXTURES_PER_EVENT)

#define LEX_MAX_TOKENS 8
#define LEX_CMD_BUF 16
#define LEX_KEY_BUF 16
#define LEX_VAL_BUF 24
#define LEX_LINE_BUF 512
#define OPS_MAX_LINES 64
#define OPS_LINE_BUF 512

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_DUP,
    ST_LIMIT,
    ST_STATE
} StatusCode;

typedef struct {
    char eid[DOM_ID_BUF];
    char sport[DOM_SPORT_BUF];
    int64_t capacity;
    int64_t fee;
} DomEvent;

typedef struct {
    char event[DOM_ID_BUF];
    char tid[DOM_ID_BUF];
    int64_t seed;
    int64_t points;
    int64_t played;
    int64_t wins;
    int64_t draws;
    int64_t losses;
    int64_t goals_for;
    int64_t goals_against;
} DomTeam;

typedef struct {
    char event[DOM_ID_BUF];
    char rid[DOM_ID_BUF];
    int64_t grade;
} DomReferee;

typedef struct {
    char event[DOM_ID_BUF];
    char fid[DOM_ID_BUF];
    char home[DOM_ID_BUF];
    char away[DOM_ID_BUF];
    char ref[DOM_ID_BUF];
    int64_t slot;
    char status[DOM_STATUS_BUF];
    int64_t home_score;
    int64_t away_score;
} DomFixture;

typedef struct {
    char command[LEX_CMD_BUF];
    char keys[LEX_MAX_TOKENS][LEX_KEY_BUF];
    char vals[LEX_MAX_TOKENS][LEX_VAL_BUF];
    size_t count;
} LexLine;

typedef struct {
    StatusCode status;
    char lines[OPS_MAX_LINES][OPS_LINE_BUF];
    size_t n_lines;
} OpsOut;

typedef struct {
    DomEvent events[MAX_EVENTS];
    size_t n_events;
    DomTeam teams[MAX_TOTAL_TEAMS];
    size_t n_teams;
    DomReferee refs[MAX_TOTAL_REFS];
    size_t n_refs;
    DomFixture fixtures[MAX_TOTAL_FIXTURES];
    size_t n_fixtures;
} Registry;

typedef struct {
    Registry *items[MAX_JOURNAL];
    size_t count;
} Journal;

typedef struct {
    Registry *reg;
    Journal *journal;
} Ops;

typedef struct {
    const DomTeam *items[MAX_TEAMS_PER_EVENT];
    size_t count;
} TeamList;

typedef struct {
    const DomEvent *event;
    char status[DOM_STATUS_BUF];
} EventHit;

typedef struct {
    EventHit items[MAX_EVENTS];
    size_t count;
} EventList;

typedef struct {
    size_t actual;
    Registry *snapshot;
} JrnResult;

extern const char *const DOM_SPORTS[4];
extern const char *const DOM_STATUSES[3];
extern const char *const DOM_FIX_STATES[2];
extern const char *const DOM_RESULTS[3];

const char *dom_status_code(StatusCode status);
bool dom_event_status(int64_t teams, int64_t capacity, int64_t finals, char out[DOM_STATUS_BUF]);
bool dom_score_result(int64_t home_score, int64_t away_score, char out[DOM_STATUS_BUF]);
bool dom_seed_allowed(int64_t seed, int64_t capacity);
void dom_init_event(DomEvent *ev, const char *eid, const char *sport, int64_t capacity, int64_t fee);
void dom_init_team(DomTeam *tm, const char *event, const char *tid, int64_t seed);
void dom_init_ref(DomReferee *rf, const char *event, const char *rid, int64_t grade);
void dom_init_fixture(DomFixture *fx, const char *event, const char *fid, const char *home,
                      const char *away, const char *ref, int64_t slot);

int lex_parse(const char *line, LexLine *out);
const char *lex_get(const LexLine *line, const char *key);
bool lex_keys_ok(const LexLine *line, const char *const *allowed, size_t allowed_count,
                 const char *const *required, size_t required_count);
bool lex_decode_id(const char *raw, size_t limit, char out[LEX_VAL_BUF]);
bool lex_decode_int(const char *raw, int64_t low, int64_t high, int64_t *out);
bool lex_decode_enum(const char *raw, const char *const *allowed, size_t allowed_count,
                     char out[DOM_SPORT_BUF]);

void reg_init(Registry *reg);
DomEvent *reg_event(Registry *reg, const char *eid);
DomTeam *reg_team(Registry *reg, const char *eid, const char *tid);
DomReferee *reg_ref(Registry *reg, const char *eid, const char *rid);
DomFixture *reg_fixture(Registry *reg, const char *fid);
size_t reg_teams_of(const Registry *reg, const char *eid, DomTeam *out, size_t cap);
size_t reg_refs_of(const Registry *reg, const char *eid, DomReferee *out, size_t cap);
size_t reg_fixtures_of(const Registry *reg, const char *eid, DomFixture *out, size_t cap);
int64_t reg_final_count(const Registry *reg, const char *eid);
int64_t reg_goals_of(const Registry *reg, const char *eid);
Registry *reg_snapshot(const Registry *reg);
void reg_restore(Registry *reg, const Registry *snap);

void jrn_init(Journal *journal);
bool jrn_push_owned(Journal *journal, Registry *snapshot);
JrnResult jrn_rollback(Journal *journal, size_t count);
size_t jrn_depth(const Journal *journal);
void jrn_free(Journal *journal);

void ops_init(Ops *ops, Registry *reg, Journal *journal);
void ops_execute(Ops *ops, const LexLine *line, OpsOut *out);

void srch_standings(const Registry *reg, const char *eid, TeamList *out);
void srch_top(const Registry *reg, const char *eid, int64_t k, TeamList *out);
void srch_filter(const Registry *reg, const char *sport, const char *status, EventList *out);

int64_t met_mean_bp(int64_t total, int64_t count);
int64_t met_lower_median(const int64_t *values, size_t count);
void met_event_line(const Registry *reg, const DomEvent *ev, char out[OPS_LINE_BUF]);
void met_stats_line(const Registry *reg, char out[OPS_LINE_BUF]);
size_t met_table_lines(const Registry *reg, const DomEvent *ev, char out[][OPS_LINE_BUF], size_t cap);
size_t met_filter_lines(const Registry *reg, const char *sport, const char *status,
                        char out[][OPS_LINE_BUF], size_t cap);
size_t met_top_lines(const Registry *reg, const DomEvent *ev, int64_t k,
                     char out[][OPS_LINE_BUF], size_t cap);

#endif
