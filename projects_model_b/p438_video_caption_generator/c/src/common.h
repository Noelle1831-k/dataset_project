#ifndef CAPTION_COMMON_H
#define CAPTION_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    int64_t start_ms;
    int64_t dur_ms;
    char text[48];
} Cue;

typedef struct {
    char vid[32];
    int64_t dur_ms;
    char lang[16];
    Cue *cues;
    int cue_count;
    int cue_cap;
} Video;

typedef struct {
    char key[16];
    char value[72];
} KeyValue;

typedef struct {
    char cmd[20];
    KeyValue pairs[8];
    int pair_count;
    char error[8];
} ParsedLine;

typedef struct {
    Video *videos;
    int count;
    int cap;
    int64_t mutations;
} Registry;

typedef enum { JRN_REG = 0, JRN_CAP, JRN_REV, JRN_REM } JournalKind;

typedef struct {
    JournalKind kind;
    char vid[32];
    int64_t start_ms;
    char old_text[48];
    Cue cue;
} JournalEntry;

typedef struct {
    JournalEntry *items;
    int count;
    int cap;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OpsEngine;

typedef struct {
    int ok;
    char line[256];
    char error[16];
    const Video *data;
} OpsResult;

typedef struct {
    const Video **items;
    int count;
} Selection;

typedef struct {
    int64_t count;
    int64_t mean_cov_bp;
    int64_t median_cov_bp;
} MetSummary;

typedef const char *(*InverseFn)(void *ctx, const JournalEntry *entry);

int lex_parse_line(const char *line, ParsedLine *out);
int lex_parse_int(const char *text, int64_t lo, int64_t hi, int64_t *out, char *error);
int lex_valid_tag(const char *text, size_t limit);
const char *lex_pair(const ParsedLine *line, const char *key);
const char *lex_require(const ParsedLine *line, const char *const *keys, int count);
const char *lex_only(const ParsedLine *line, const char *const *keys, int count);

void dom_init_video(Video *video, const char *vid, int64_t dur_ms, const char *lang);
void dom_free_video(Video *video);
Cue dom_make_cue(int64_t start_ms, int64_t dur_ms, const char *text);
int dom_fits(const Video *video, const Cue *cue);
const char *dom_install_cue(Video *video, const Cue *cue);
int dom_remove_cue(Video *video, int64_t start_ms, Cue *removed);
Cue *dom_cue_at(Video *video, int64_t start_ms);
int64_t dom_coverage_bp(const Video *video);
int64_t dom_chars(const Video *video);
int64_t dom_gaps(const Video *video);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
const char *reg_add(Registry *reg, const char *vid, int64_t dur_ms, const char *lang);
Video *reg_get(Registry *reg, const char *vid);
int reg_remove(Registry *reg, const char *vid);
int64_t reg_cue_count(const Registry *reg);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
const char *jrn_record(Journal *journal, const JournalEntry *entry);
int jrn_depth(const Journal *journal);
const JournalEntry *jrn_peek(const Journal *journal);
int jrn_rollback(Journal *journal, int64_t steps, InverseFn inverse, void *ctx,
                 int64_t *applied, char *error);

void ops_init(OpsEngine *engine, Registry *registry, Journal *journal);
void ops_register(OpsEngine *engine, const ParsedLine *line, OpsResult *result);
void ops_caption(OpsEngine *engine, const ParsedLine *line, OpsResult *result);
void ops_revise(OpsEngine *engine, const ParsedLine *line, OpsResult *result);
void ops_remove(OpsEngine *engine, const ParsedLine *line, OpsResult *result);
void ops_rollback(OpsEngine *engine, const ParsedLine *line, OpsResult *result);
void ops_report(OpsEngine *engine, const ParsedLine *line, OpsResult *result);

int64_t srch_metric_value(const Video *video, const char *metric);
int srch_decode(const ParsedLine *line, const Registry *registry,
                Selection *selection, char *metric, char *error);
void srch_free(Selection *selection);

int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int64_t percent);
void met_summary(const Video *const *videos, int count, MetSummary *summary);
void met_report_line(const Video *video, char *buffer, size_t size);
void met_rank_line(int64_t position, const Video *video, char *buffer, size_t size);
void met_error_line(const char *code, char *buffer, size_t size);

#endif
