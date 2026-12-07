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
#include <stdarg.h>

#define MAX_FEEDS 64
#define MAX_AGGS 16
#define MAX_JOURNAL 8192
#define MAX_ID 20
#define MAX_LABEL 20
#define MAX_FIELDS 12
#define MAX_LINE 1024
#define MAX_LINES 8
#define MAX_LINE_TEXT 320

#define CONF_MAX 10000
#define COUNT_MAX 1000
#define DWELL_MAX 600000
#define MOTION_MAX 1000
#define FPS_MIN 1
#define FPS_MAX 120
#define COUNT_SPIKE 8
#define DWELL_LONG 120000

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_DUP,
    ST_RANGE,
    ST_SYNTAX,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    StatusCode code;
    char detail[96];
} Err;

typedef struct {
    char text[MAX_LINES][MAX_LINE_TEXT];
    int count;
} Lines;

typedef struct {
    char cls[MAX_LABEL];
    int64_t count;
    int64_t dwell;
    int64_t motion;
} Agg;

typedef struct {
    char id[MAX_ID];
    char zone[MAX_LABEL];
    int64_t fps;
    int64_t conf;
    int64_t windows;
    int64_t rejected;
    int64_t alerts;
    int64_t count;
    int64_t dwell;
    int64_t motion;
    Agg aggs[MAX_AGGS];
    int nagg;
} Feed;

typedef struct {
    Feed items[MAX_FEEDS];
    int n;
} Registry;

typedef enum {
    JOP_REGISTER = 0,
    JOP_UPDATE,
    JOP_REMOVE,
    JOP_INGEST
} Jop;

typedef struct {
    Jop op;
    char cam[MAX_ID];
    char zone[MAX_LABEL];
    char cls[MAX_LABEL];
    int64_t fps;
    int64_t conf;
    int64_t obs;
    int64_t count;
    int64_t dwell;
    int64_t motion;
} Entry;

typedef struct {
    Entry items[MAX_JOURNAL];
    int n;
} Journal;

typedef struct {
    char key[24];
    char value[256];
} Field;

typedef struct {
    char cmd[24];
    Field fields[MAX_FIELDS];
    int nfields;
} Lexed;

typedef struct {
    char cls[MAX_LABEL];
    int64_t conf;
    int64_t count;
    int64_t dwell;
    int64_t motion;
} Window;

typedef struct {
    int64_t samples;
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t min;
    int64_t max;
    int64_t p90;
    int64_t outliers;
} MetStats;

typedef struct {
    char cam[MAX_ID];
    int64_t value;
} RankRow;

typedef struct {
    const Feed *feed;
    int64_t count;
    int64_t dwell;
    int64_t motion;
} FilterRow;

void err_clear(Err *err);
void err_set(Err *err, StatusCode code, const char *detail);
void lines_reset(Lines *lines);
void lines_addf(Lines *lines, const char *fmt, ...);

bool lex_split(const char *line, Lexed *out, Err *err);
bool lex_int(const char *raw, int64_t low, int64_t high, const char *field,
             int64_t *value, Err *err);
bool lex_label(const char *raw, const char *field, char *dst, size_t cap, Err *err);
const char *lex_find(const Lexed *lexed, const char *key);
bool lex_take(const Lexed *lexed, const char *key, const char **value, Err *err);
bool lex_check_keys(const Lexed *lexed, const char *const *allowed, int nallowed, Err *err);
void lex_render(const Err *err, char *dst, size_t cap);

bool dom_build_feed(const char *cam_raw, const char *zone_raw, const char *fps_raw,
                    const char *conf_raw, Feed *out, Err *err);
bool dom_window(const char *cls_raw, const char *conf_raw, const char *count_raw,
                const char *dwell_raw, const char *motion_raw, Window *out, Err *err);
Agg *dom_aggregate(Feed *feed, const char *cls);
void dom_totals(const Feed *feed, const char *cls, int64_t values[3]);
bool dom_accepts(const Feed *feed, int64_t obs);

void reg_reset(Registry *registry);
Feed *reg_find(Registry *registry, const char *cam);
bool reg_insert(Registry *registry, const Feed *feed);
bool reg_drop(Registry *registry, const char *cam);
int reg_size(const Registry *registry);
int reg_ordered(const Registry *registry, const Feed **rows, int cap);

void jrn_init(Journal *journal);
bool jrn_record(Journal *journal, const Entry *entry);
int64_t jrn_available(const Journal *journal);
bool jrn_drop_last(Journal *journal, int64_t n);
int64_t jrn_replay(Journal *journal, Registry *registry);

void ops_apply(Registry *registry, const Entry *entry);
bool ops_register(Registry *registry, Journal *journal, const Lexed *lexed,
                  Lines *out, Err *err);
bool ops_update(Registry *registry, Journal *journal, const Lexed *lexed,
                Lines *out, Err *err);
bool ops_ingest(Registry *registry, Journal *journal, const Lexed *lexed,
                Lines *out, Err *err);
bool ops_remove(Registry *registry, Journal *journal, const Lexed *lexed,
                Lines *out, Err *err);
bool ops_rollback(Registry *registry, Journal *journal, const Lexed *lexed,
                  Lines *out, Err *err);

int64_t srch_value(const Feed *feed, const char *metric, const char *cls);
int srch_filter(const Registry *registry, const char *zone, const char *cls,
                const int64_t *min_dwell, const int64_t *max_conf,
                FilterRow *rows, int cap);
int srch_leaderboard(const Registry *registry, const char *metric, int64_t k,
                     const char *zone, const char *cls, RankRow *rows, int cap);
int srch_outliers(const Registry *registry, const char *metric, const char *cls,
                  int64_t mean, RankRow *rows, int cap);

void met_rollup(const int64_t *values, int n, MetStats *stats);
void met_report(const Registry *registry, const char *metric, const char *cls,
                MetStats *stats, RankRow *outliers, int *nout, int cap);
void met_filter_header(int64_t matched, char *dst, size_t cap);
void met_feed_row(const Feed *feed, int64_t count, int64_t dwell, int64_t motion,
                  char *dst, size_t cap);
void met_leaderboard_header(const char *metric, int64_t ranked, char *dst, size_t cap);
void met_rank(int64_t position, const RankRow *row, char *dst, size_t cap);
void met_report_line(const char *metric, const MetStats *stats, char *dst, size_t cap);
void met_outlier(const RankRow *row, char *dst, size_t cap);

#endif
