#ifndef FMJ_COMMON_H
#define FMJ_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define FMJ_NAME_MAX 16
#define FMJ_MAX_TOKENS 10
#define FMJ_TOKEN_MAX 48
#define FMJ_KEY_MAX 20
#define FMJ_ARG_MAX 8
#define FMJ_ABS_MAX 1000000000LL

#define FMJ_TEMPO_MIN 40LL
#define FMJ_TEMPO_MAX 240LL
#define FMJ_BARS_MIN 1LL
#define FMJ_BARS_MAX 64LL
#define FMJ_LEVEL_MIN 1LL
#define FMJ_LEVEL_MAX 5LL
#define FMJ_HARMONY_LOW 60LL
#define FMJ_HARMONY_HIGH 120LL

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_NO_HISTORY,
    ST_UNKNOWN_CMD
} StatusCode;

typedef struct {
    char id[FMJ_NAME_MAX + 1];
    char member[FMJ_NAME_MAX + 1];
    char instrument[8];
    int64_t tempo;
    int64_t bars;
    int64_t level;
} Track;

typedef struct {
    char key[FMJ_KEY_MAX];
    char value[FMJ_TOKEN_MAX];
} ArgPair;

typedef struct {
    ArgPair items[FMJ_ARG_MAX];
    int count;
} Args;

typedef struct {
    char command[FMJ_NAME_MAX + 1];
    char tokens[FMJ_MAX_TOKENS][FMJ_TOKEN_MAX];
    int token_count;
    StatusCode status;
} ParsedLine;

typedef struct {
    Track *tracks;
    int count;
} Snapshot;

typedef struct {
    Track *tracks;
    int count;
    int capacity;
    int instrument_counts[5];
} Registry;

typedef struct {
    Snapshot *snapshots;
    int count;
    int capacity;
    int64_t revisions;
} JournalLog;

typedef struct {
    Registry *registry;
    JournalLog *journal;
} OpsContext;

enum { SORT_SCORE = 0, SORT_TEMPO, SORT_BARS, SORT_ID };

const char *lex_status_text(StatusCode status);
bool lex_is_name(const char *text);
bool lex_to_int(const char *raw, int64_t low, int64_t high, int64_t *out);
bool lex_split(const char *line, ParsedLine *parsed);
bool lex_known_command(const char *command);
bool lex_decode(const ParsedLine *parsed, Args *args, StatusCode *err);
const char *args_get(const Args *args, const char *key);
bool args_has(const Args *args, const char *key);
void lex_lower_copy(const char *text, char *out, size_t cap);

int dom_instrument_index(const char *name);
bool dom_valid_instrument(const char *name, char *canonical, size_t cap);
int64_t dom_track_score(const Track *track);
bool dom_in_harmony_window(const Track *track);
StatusCode dom_build_track(const char *id, const char *member, const char *instrument,
                           int64_t tempo, int64_t bars, int64_t level, Track *out);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_has(const Registry *registry, const char *id);
const Track *reg_find(const Registry *registry, const char *id);
Track *reg_find_mut(Registry *registry, const char *id);
bool reg_insert(Registry *registry, const Track *track);
bool reg_remove(Registry *registry, const char *id);
int reg_distinct_instruments(const Registry *registry);
bool reg_snapshot(const Registry *registry, Snapshot *out);
void reg_restore(Registry *registry, const Snapshot *snapshot);

void jrn_init(JournalLog *log);
void jrn_free(JournalLog *log);
bool jrn_push(JournalLog *log, Snapshot snapshot);
int jrn_depth(const JournalLog *log);
int64_t jrn_revisions(const JournalLog *log);
bool jrn_rewind(JournalLog *log, int steps, Snapshot *out);

StatusCode ops_register(OpsContext *context, const Args *args);
StatusCode ops_update(OpsContext *context, const Args *args);
StatusCode ops_remove(OpsContext *context, const Args *args);
StatusCode ops_rollback(OpsContext *context, const Args *args);

int srch_mode_from_name(const char *name);
void srch_sort(Track *items, int count, int mode);
Track *srch_filter(const Registry *registry, const char *instrument,
                   bool has_min_level, int64_t min_level,
                   bool has_max_tempo, int64_t max_tempo,
                   int mode, int *out_count);
Track *srch_top_k(const Registry *registry, int64_t limit, int *out_count);

int64_t met_mean_score(const Track *tracks, int count);
int64_t met_median_bars(const Track *tracks, int count);
int64_t met_p90_tempo(const Track *tracks, int count);
int64_t met_outlier_count(const Track *tracks, int count, int64_t mean);
int64_t met_harmony_bps(const Track *tracks, int count);
void met_print_row(const Track *track);
void met_print_track(const Track *track);
void met_print_rank(int rank, const Track *track);
void met_print_report(const Registry *registry, const JournalLog *journal);

#endif
