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

#define LEX_MAX_TOKEN_LEN 96
#define LEX_MAX_INT_DIGITS 12
#define DOM_MAX_FRAMES 100000
#define DOM_MAX_DURATION_MS 86400000
#define DOM_MAX_BPS 10000
#define DOM_MAX_LEADERBOARD_K 50
#define DOM_MAX_ID_LEN 32
#define REG_MAX_CLIPS 1024
#define JRN_MAX_DEPTH 128
#define OPS_MAX_TOKENS 16

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char code[24];
    char detail[96];
} Error;

typedef struct {
    char keys[OPS_MAX_TOKENS][40];
    char vals[OPS_MAX_TOKENS][128];
    int count;
} Args;

typedef struct {
    bool present;
    char verb[100];
    char keys[OPS_MAX_TOKENS][40];
    char vals[OPS_MAX_TOKENS][128];
    int count;
} Command;

typedef struct {
    int64_t frame;
    int64_t bps;
} Mark;

typedef struct {
    char id[DOM_MAX_ID_LEN + 8];
    int64_t frames;
    int64_t duration_ms;
    Mark *marks;
    int mark_count;
    int mark_cap;
    int64_t motion_sum;
} Clip;

typedef struct {
    Clip items[REG_MAX_CLIPS];
    int count;
    int64_t adds;
    int64_t marks;
    int64_t deletes;
    int64_t rollbacks;
} Registry;

typedef struct {
    char kind[8];
    char clip[DOM_MAX_ID_LEN + 8];
    int64_t frame;
    bool had_prev;
    int64_t prev;
} JournalEntry;

typedef struct {
    JournalEntry entries[JRN_MAX_DEPTH];
    int head;
    int count;
} Journal;

typedef struct {
    int64_t frame;
    int64_t bps;
} Sample;

typedef struct {
    Sample *items;
    int count;
    int cap;
} SampleList;

typedef struct {
    int64_t count;
    int64_t mean;
    int64_t peak;
    int64_t peak_bps;
    int64_t span;
} TrackStats;

typedef struct {
    int64_t marks;
    int64_t sum;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t peak;
    int64_t peak_bps;
    int64_t coverage;
} ReportStats;

typedef struct {
    char **items;
    int count;
    int cap;
} LineBuf;

typedef struct {
    Registry *registry;
    Journal *journal;
} OpsEngine;

void lex_set_error(Error *err, const char *code, const char *detail);
void lex_copy(char *dst, size_t cap, const char *src);
bool lex_parse_line(const char *line, Command *out, Error *err);
bool lex_decode_args(const Command *cmd, const char *const *required, int nreq,
                     const char *const *optional, int nopt, Args *out, Error *err);
bool lex_parse_int(const char *text, int64_t lo, int64_t hi, int64_t *out, Error *err);
bool lex_parse_id(const char *text, char *out, size_t cap, Error *err);
bool lex_arg_get(const Args *args, const char *key, const char **out);

bool dom_registration_ok(int64_t frames, int64_t duration_ms);
bool dom_clip_init(Clip *clip, const char *id, int64_t frames, int64_t duration_ms);
void dom_clip_free(Clip *clip);
bool dom_apply_mark(Clip *clip, int64_t frame, int64_t bps, bool *had_prev, int64_t *prev);
bool dom_clear_mark(Clip *clip, int64_t frame, bool *had_prev, int64_t *prev);
bool dom_consistent(const Clip *clip);
const char *dom_label(StatusCode status);

void reg_init(Registry *reg);
Clip *reg_find(Registry *reg, const char *id);
Clip *reg_add(Registry *reg, const char *id, int64_t frames, int64_t duration_ms, Error *err);
bool reg_remove(Registry *reg, const char *id);
int reg_size(const Registry *reg);
int64_t reg_total_marks(const Registry *reg);
void reg_note(Registry *reg, const char *event);

void jrn_init(Journal *journal);
void jrn_record_add(Journal *journal, const char *clip_id);
void jrn_record_mark(Journal *journal, const char *clip_id, int64_t frame,
                     bool had_prev, int64_t prev);
int jrn_depth(const Journal *journal);
bool jrn_empty(const Journal *journal);
bool jrn_replay_last(Journal *journal, Registry *reg);

void sample_list_init(SampleList *list);
void sample_list_free(SampleList *list);
bool sample_list_push(SampleList *list, int64_t frame, int64_t bps);
void srch_scan(const Clip *clip, int64_t start, int64_t end, SampleList *out);
bool srch_filter(const Clip *clip, int64_t min_bps, int64_t start, int64_t end, SampleList *out);
bool srch_leaderboard(const Clip *clip, int64_t k, SampleList *out);
TrackStats srch_track(const Clip *clip, int64_t start, int64_t end);
bool srch_rank_lines(const Clip *clip, int64_t k, LineBuf *out);

void lb_init(LineBuf *buf);
bool lb_push(LineBuf *buf, const char *text);
void lb_free(LineBuf *buf);
int64_t met_median(const int64_t *values, int n);
int64_t met_percentile(const int64_t *values, int n, int percent);
void met_peak(const Clip *clip, int64_t *peak, int64_t *peak_bps);
ReportStats met_report(const Clip *clip);
bool met_report_line(const Clip *clip, LineBuf *out);
bool met_frame_lines(const char *clip_id, const SampleList *rows, LineBuf *out);

void ops_init(OpsEngine *engine, Registry *reg, Journal *journal);
bool ops_dispatch(OpsEngine *engine, const Command *cmd, LineBuf *out, Error *err);

#endif
