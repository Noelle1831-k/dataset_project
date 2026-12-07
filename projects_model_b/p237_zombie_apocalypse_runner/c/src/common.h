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

#define MAX_RUNNERS 128
#define ID_CAP 20
#define LINE_CAP 512
#define OUT_CAP 16384
#define JOURNAL_LIMIT 32
#define SAFE_DISTANCE 240
#define HEALTH_CAP 100
#define STAMINA_CAP 64
#define SUPPLY_CAP 999

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_NOT_ACTIVE,
    ST_NO_SUPPLIES,
    ST_ROLLBACK_RANGE,
    ST_SYNTAX,
    ST_UNKNOWN_COMMAND,
    ST_UNKNOWN_KEY,
    ST_MISSING_ARG
} StatusCode;

const char *lex_status_name(StatusCode code);

typedef struct {
    char runner[ID_CAP];
    char archetype[12];
    char status[12];
    int64_t pace;
    int64_t health;
    int64_t n;
    int64_t units;
    int64_t zombies;
    int64_t steps;
    int64_t min_dist;
    int64_t min_score;
    int64_t top;
    bool has_class;
    bool has_status;
    bool has_min_dist;
    bool has_min_score;
    bool has_top;
} Args;

typedef struct {
    bool ok;
    char command[16];
    Args args;
    StatusCode code;
} Decoded;

bool lex_identifier(const char *text);
StatusCode lex_decode(const char *line, Decoded *out);

typedef struct {
    int64_t pace;
    int64_t evade;
    int64_t weapon;
    int64_t supply;
} ClassProfile;

bool dom_class_known(const char *archetype);
const ClassProfile *dom_profile(const char *archetype);

typedef struct {
    char rid[ID_CAP];
    char archetype[12];
    int64_t pace;
    int64_t health;
    int64_t stamina;
    int64_t supplies;
    int64_t distance;
    int64_t kills;
    char status[12];
    int64_t score;
} Runner;

int64_t dom_score(const Runner *runner);
void dom_refresh(Runner *runner);
Runner dom_build(const char *rid, const char *archetype, int64_t pace, int64_t health);

typedef struct {
    int64_t tick;
    Runner runners[MAX_RUNNERS];
    int count;
} Snapshot;

typedef struct {
    int active;
    int downed;
    int extracted;
} StatusCounts;

typedef struct {
    Runner items[MAX_RUNNERS];
    int count;
    int64_t tick;
} Registry;

void reg_init(Registry *reg);
Runner *reg_get(Registry *reg, const char *rid);
StatusCode reg_add(Registry *reg, const Runner *runner);
StatusCounts reg_counts(const Registry *reg);
Snapshot reg_snapshot(const Registry *reg);
void reg_restore(Registry *reg, const Snapshot *snap);

typedef struct {
    char label[24];
    Snapshot snapshot;
} JournalEntry;

typedef struct {
    JournalEntry entries[JOURNAL_LIMIT];
    int count;
} Journal;

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const char *label, const Snapshot *snapshot);
bool jrn_can_rollback(const Journal *journal, int64_t steps);
bool jrn_rollback(Journal *journal, int64_t steps, Snapshot *state);

typedef struct {
    Registry *registry;
    Journal *journal;
} OpsContext;

StatusCode ops_deploy(OpsContext *ctx, const char *rid, const char *archetype, int64_t pace,
                      int64_t health, char *out, size_t cap);
StatusCode ops_tick(OpsContext *ctx, int64_t n, char *out, size_t cap);
StatusCode ops_restock(OpsContext *ctx, const char *rid, int64_t units, char *out, size_t cap);
StatusCode ops_engage(OpsContext *ctx, const char *rid, int64_t zombies, char *out, size_t cap);
StatusCode ops_rollback(OpsContext *ctx, int64_t steps, char *out, size_t cap);

typedef struct {
    const Runner *hits[MAX_RUNNERS];
    int count;
} HitList;

bool srch_matches(const Runner *runner, const Args *args);
void srch_filter(const Registry *reg, const Args *args, HitList *out);
void srch_leaderboard(const Registry *reg, int64_t top, HitList *out);

typedef struct {
    int64_t total;
    int64_t active;
    int64_t downed;
    int64_t extracted;
    int64_t distance_total;
    int64_t distance_avg;
    int64_t distance_median;
    int64_t distance_p90;
    int64_t kills_total;
    int64_t supplies_total;
    int64_t score_total;
    int64_t best_score;
} Summary;

int64_t met_median(const int64_t *values, int n);
int64_t met_percentile(const int64_t *values, int n, int pct);
Summary met_summarize(const Registry *reg);
void met_render_report(const Summary *summary, const HitList *board, char *out, size_t cap);
void met_render_filter(const HitList *hits, char *out, size_t cap);
void met_render_inspect(const Runner *runner, char *out, size_t cap);

#endif
