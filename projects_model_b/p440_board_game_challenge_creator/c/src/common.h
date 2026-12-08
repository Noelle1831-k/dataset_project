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

#define MAX_MISSIONS 8
#define REG_INIT_CAP 16
#define JRN_DEPTH 200
#define LINES_MAX 64
#define LINE_TEXT 256

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_LIMIT,
    ST_RANGE,
    ST_SYNTAX,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char name[16];
    char kind[16];
    int64_t target;
} Mission;

typedef struct {
    char cid[17];
    char board[8];
    int64_t players;
    int64_t difficulty;
    int64_t resources;
    Mission missions[MAX_MISSIONS];
    int mission_count;
} Challenge;

typedef struct {
    char cmd[24];
    char keys[12][16];
    char vals[12][64];
    int count;
    bool ok;
    StatusCode code;
} Line;

typedef struct {
    char rows[LINES_MAX][LINE_TEXT];
    int count;
} LineBuf;

typedef struct {
    Challenge *items;
    int count;
    int64_t rev;
} Snapshot;

typedef struct {
    Challenge *items;
    int count;
    int cap;
    int64_t rev;
} Registry;

typedef struct {
    Snapshot snaps[JRN_DEPTH];
    int count;
} Journal;

typedef struct {
    Registry reg;
    Journal jrn;
} Engine;

const char *status_text(StatusCode code);
void lb_push(LineBuf *buf, const char *text);
void lb_printf(LineBuf *buf, const char *fmt, ...);

void lex_tokenize(const char *raw, Line *line);
const char *lex_value(const Line *line, const char *key);
bool lex_int_field(const Line *line, const char *key, int64_t low, int64_t high,
                   int64_t *out, StatusCode *code, bool required);
bool lex_word_field(const Line *line, const char *key, const char *const *allowed,
                    int allowed_count, char *out, size_t cap, StatusCode *code,
                    bool required);
bool lex_no_extra(const Line *line, const char *const *allowed, int allowed_count);
bool lex_pattern_id(const char *text, size_t max_len);

extern const char *const BOARDS[];
extern const int BOARD_COUNT;
extern const char *const KINDS[];
extern const int KIND_COUNT;

int64_t dom_targets(const Challenge *challenge);
int dom_mission_count(const Challenge *challenge);
StatusCode dom_set_config(Challenge *challenge, const char *key, int64_t number,
                          const char *text);
StatusCode dom_attach(Challenge *challenge, const char *name, const char *kind,
                      int64_t target);
bool dom_valid(const Challenge *challenge);

bool reg_init(Registry *registry);
void reg_free(Registry *registry);
StatusCode reg_add(Registry *registry, const Challenge *challenge);
Challenge *reg_find(Registry *registry, const char *cid);
bool reg_has(Registry *registry, const char *cid);
Snapshot reg_snapshot(Registry *registry);
void reg_restore(Registry *registry, const Snapshot *snapshot);
int64_t reg_bump(Registry *registry);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_record(Journal *journal, Snapshot snapshot);
StatusCode jrn_undo(Journal *journal, int steps, Snapshot *out);
void jrn_release(Snapshot *snapshot);

void ops_init(Engine *engine);
void ops_free(Engine *engine);
void ops_create(Engine *engine, const Line *line, LineBuf *out);
void ops_config(Engine *engine, const Line *line, LineBuf *out);
void ops_mission(Engine *engine, const Line *line, LineBuf *out);
void ops_score(Engine *engine, const Line *line, LineBuf *out);
void ops_rollback(Engine *engine, const Line *line, LineBuf *out);

int64_t met_score(const Challenge *challenge);
const char *met_tier(int64_t score);
void met_alerts(const Challenge *challenge, char *out, size_t cap);
int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int percent);
void met_render_row(const Challenge *challenge, int64_t score, char *out, size_t cap);
void met_render_summary(const int64_t *values, int count, char *out, size_t cap);

void srch_filter(Registry *registry, const Line *line, LineBuf *out);
void srch_leaderboard(Registry *registry, const Line *line, LineBuf *out);

#endif
