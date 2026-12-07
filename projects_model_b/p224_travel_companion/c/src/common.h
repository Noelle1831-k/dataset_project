#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#ifndef TRAVEL_COMMON_H
#define TRAVEL_COMMON_H

#define TRIP_TEXT_CAP 64
#define STATUS_CAP 16
#define LEX_MAX_FIELDS 12
#define LEX_KEY_CAP 24
#define LEX_VAL_CAP 256
#define LINE_CAP 1024
#define ERR_CAP 64
#define OUT_CAP 1024
#define MAX_TRIPS 2048
#define MAX_JOURNAL 2048

#define MAX_BPS 10000LL
#define MAX_DIST 1000000000LL
#define MAX_MINS 1000000000LL
#define MAX_BUDGET 1000000000000LL

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    int64_t id;
    char name[TRIP_TEXT_CAP];
    char route[TRIP_TEXT_CAP];
    int64_t dist;
    int64_t mins;
    int64_t budget;
    int64_t score;
    char status[STATUS_CAP];
} Trip;

typedef struct {
    char verb[24];
    char keys[LEX_MAX_FIELDS][LEX_KEY_CAP];
    char vals[LEX_MAX_FIELDS][LEX_VAL_CAP];
    int count;
    bool blank;
} Request;

typedef struct {
    bool has_dist;
    bool has_mins;
    bool has_budget;
    bool has_route;
    bool has_status;
    int64_t dist;
    int64_t mins;
    int64_t budget;
    char route[TRIP_TEXT_CAP];
    char status[STATUS_CAP];
} TripPatch;

typedef struct {
    Trip trips[MAX_TRIPS];
    int count;
    int64_t dist_total;
    int64_t mins_total;
    int64_t budget_total;
} Registry;

typedef struct {
    char kind[8];
    int64_t id;
    bool has_before;
    bool has_after;
    Trip before;
    Trip after;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} JournalLog;

typedef struct {
    Registry *reg;
    JournalLog *jrn;
} Engine;

typedef struct {
    int64_t count;
    int64_t dist_total;
    int64_t mins_total;
    int64_t budget_total;
    int64_t burned;
    int64_t score_mean;
    int64_t score_median;
    int64_t score_p90;
    int64_t score_min;
    int64_t score_max;
} ReportStats;

/* lexer.c */
void lex_copy(char *dst, size_t cap, const char *src);
bool lex_valid_word(const char *text);
bool lex_has(const Request *req, const char *key);
StatusCode lex_split(const char *line, Request *req, char *err);
StatusCode lex_req_int(const Request *req, const char *key, int64_t *out, char *err);
StatusCode lex_opt_int(const Request *req, const char *key, int64_t fallback, int64_t *out, char *err);
StatusCode lex_req_word(const Request *req, const char *key, char *out, size_t cap, char *err);
StatusCode lex_opt_word(const Request *req, const char *key, char *out, size_t cap, char *err);
StatusCode lex_req_enum(const Request *req, const char *key, const char *const *allowed, int count,
                        char *out, size_t cap, char *err);
StatusCode lex_opt_enum(const Request *req, const char *key, const char *const *allowed, int count,
                        const char *fallback, char *out, size_t cap, char *err);

/* domain.c */
int64_t dom_speed_bps(int64_t dist, int64_t mins);
int64_t dom_value_bps(int64_t dist, int64_t budget);
int64_t dom_score(int64_t dist, int64_t mins, int64_t budget);
StatusCode dom_check(int64_t dist, int64_t mins, int64_t budget, char *err);
StatusCode dom_build(int64_t id, const char *name, const char *route, int64_t dist, int64_t mins,
                     int64_t budget, const char *status, Trip *out, char *err);
StatusCode dom_transition(const char *current, const char *target, char *out, size_t cap, char *err);
bool dom_open(const Trip *trip);
const char *const *dom_statuses(int *out_count);
bool dom_status_ok(const char *status);

/* registry.c */
void reg_init(Registry *reg);
int reg_find(const Registry *reg, int64_t id);
const Trip *reg_get(const Registry *reg, int64_t id);
int reg_size(const Registry *reg);
StatusCode reg_add(Registry *reg, const Trip *trip);
StatusCode reg_replace(Registry *reg, const Trip *trip);
bool reg_drop(Registry *reg, int64_t id, Trip *evicted);
int reg_ordered(const Registry *reg, bool descending, const Trip **out, int cap);
int64_t reg_closed_budget(const Registry *reg);

/* journal.c */
void jrn_init(JournalLog *log);
int jrn_depth(const JournalLog *log);
StatusCode jrn_record_add(JournalLog *log, const Trip *trip);
StatusCode jrn_record_patch(JournalLog *log, const Trip *before, const Trip *after);
StatusCode jrn_record_del(JournalLog *log, const Trip *trip);
bool jrn_pop(JournalLog *log, JournalEntry *out);
void jrn_clear(JournalLog *log);

/* ops.c */
void ops_attach(Engine *engine, Registry *reg, JournalLog *log);
StatusCode ops_register(Engine *engine, int64_t id, const char *name, const char *route, int64_t dist,
                        int64_t mins, int64_t budget, Trip *out, char *err);
StatusCode ops_update(Engine *engine, int64_t id, const TripPatch *patch, Trip *out, char *err);
StatusCode ops_remove(Engine *engine, int64_t id, Trip *out, char *err);
int ops_rollback(Engine *engine, int64_t steps);
StatusCode ops_touch_score(Engine *engine, int64_t id, Trip *out, char *err);

/* search.c */
bool srch_rank_less(const Trip *left, const Trip *right);
int srch_filter(const Registry *reg, bool has_route, const char *route, bool has_min, int64_t low,
                bool has_max, int64_t high, bool has_status, const char *status, bool descending,
                const Trip **out, int cap);
int srch_topk(const Registry *reg, int64_t k, bool has_route, const char *route, bool has_status,
              const char *status, const Trip **out, int cap);

/* metrics.c */
int64_t met_mean(const int64_t *scores, int count);
int64_t met_median(const int64_t *scores, int count);
int64_t met_percentile(const int64_t *scores, int count, int64_t pct);
void met_compute(const Registry *reg, ReportStats *stats);
void met_render_report(const ReportStats *stats, char *out, size_t cap);
void met_render_trip(const Trip *trip, char *out, size_t cap);
void met_render_rank(int64_t rank, const Trip *trip, char *out, size_t cap);
void met_render_inspect(const Trip *trip, int depth, char *out, size_t cap);

/* main.c */
typedef struct {
    Registry reg;
    JournalLog jrn;
    Engine engine;
} Router;

void router_init(Router *router);
void router_handle(Router *router, const Request *req, bool *stop);
int run_stream(FILE *in);

#endif
