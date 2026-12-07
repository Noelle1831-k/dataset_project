#ifndef VIDEO_EDITOR_COMMON_H
#define VIDEO_EDITOR_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_CLIPS 512
#define MAX_PAIRS 8
#define MAX_JOURNAL 64
#define MAX_LINES 101
#define LINE_CAP 200
#define ACTION_CAP 16
#define ID_CAP 25

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_DUP_ID, ST_RANGE
} StatusCode;

typedef struct {
    char id[ID_CAP];
    int64_t dur;
    int64_t quality;
    int64_t motion;
    int64_t tilt;
    int64_t score;
    char action[ACTION_CAP];
} Clip;

typedef struct {
    char key[16];
    char value[32];
} Pair;

typedef struct {
    char command[16];
    Pair pairs[MAX_PAIRS];
    int npairs;
} ParsedLine;

typedef struct {
    Clip items[MAX_CLIPS];
    int n;
} Snapshot;

typedef struct {
    Clip items[MAX_CLIPS];
    int n;
    int64_t add_count;
    int64_t update_count;
    int64_t remove_count;
} Registry;

typedef struct {
    Snapshot history[MAX_JOURNAL];
    int depth;
} Journal;

typedef struct {
    Registry *reg;
    Journal journal;
} OpsContext;

typedef struct {
    int64_t qmin;
    int64_t qmax;
    int64_t dmax;
    char action[ACTION_CAP];
    char sort_key[16];
    bool descending;
    int64_t limit;
} FilterOptions;

const char *st_text(StatusCode status);
StatusCode lex_line(const char *line, ParsedLine *out);
StatusCode lex_int(const ParsedLine *line, const char *key, bool required,
                   int64_t fallback, int64_t *out);
StatusCode lex_id(const ParsedLine *line, char *out);
StatusCode lex_enum(const ParsedLine *line, const char *key,
                    const char *const *allowed, int nallowed, bool required,
                    const char *fallback, char *out);
StatusCode require_range(int64_t value, int64_t low, int64_t high, int64_t *out);
StatusCode reject_keys(const ParsedLine *line, const char *const *allowed, int nallowed);

int64_t dom_score(int64_t quality, int64_t motion, int64_t tilt);
const char *dom_action(int64_t duration, int64_t quality, int64_t motion,
                       int64_t tilt, int64_t score);
StatusCode dom_make_clip(const char *cid, int64_t duration, int64_t quality,
                         int64_t motion, int64_t tilt, Clip *out);
StatusCode dom_update_clip(const Clip *src, bool has_quality, int64_t quality,
                           bool has_motion, int64_t motion, bool has_tilt,
                           int64_t tilt, Clip *out);

void reg_init(Registry *reg);
bool reg_has(const Registry *reg, const char *cid);
StatusCode reg_add(Registry *reg, const Clip *clip);
Clip *reg_get(Registry *reg, const char *cid);
StatusCode reg_replace(Registry *reg, const Clip *clip);
bool reg_drop(Registry *reg, const char *cid);
void reg_snapshot(const Registry *reg, Snapshot *out);
void reg_restore(Registry *reg, const Snapshot *snapshot);
int reg_size(const Registry *reg);

void jrn_init(Journal *journal);
StatusCode jrn_record(Journal *journal, const Snapshot *snapshot);
StatusCode jrn_undo(Journal *journal, int64_t steps, Snapshot *out);

void ops_init(OpsContext *ctx, Registry *reg);
StatusCode ops_register(OpsContext *ctx, const char *cid, int64_t dur,
                        int64_t quality, int64_t motion, int64_t tilt,
                        char *line, size_t cap);
StatusCode ops_update(OpsContext *ctx, const char *cid, bool has_quality,
                      int64_t quality, bool has_motion, int64_t motion,
                      bool has_tilt, int64_t tilt, char *line, size_t cap);
StatusCode ops_remove(OpsContext *ctx, const char *cid, char *line, size_t cap);
StatusCode ops_rollback(OpsContext *ctx, int64_t steps, char *line, size_t cap);

void srch_row(const Clip *clip, char *out, size_t cap);
int srch_filter(const Registry *reg, const FilterOptions *options,
                char (*lines)[LINE_CAP], int cap);
int srch_leaderboard(const Registry *reg, int64_t limit, const char *metric,
                     bool descending, char (*lines)[LINE_CAP], int cap);

int64_t met_median(const int64_t *values, int n);
int64_t met_p90(const int64_t *values, int n);
const char *met_modal(const Registry *reg);
int met_report(const Registry *reg, char (*lines)[LINE_CAP], int cap);

int cli_run(FILE *input);

#endif
