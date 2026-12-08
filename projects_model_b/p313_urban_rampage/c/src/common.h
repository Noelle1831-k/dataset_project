#ifndef URBAN_RAMPAGE_COMMON_H
#define URBAN_RAMPAGE_COMMON_H

#include <ctype.h>
#include <inttypes.h>
#include <limits.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VID_MAX 32
#define KEY_MAX 24
#define VAL_MAX 48
#define CODE_MAX 64
#define CMD_MAX 16
#define TOKEN_MAX 128
#define MAX_ARGS 8
#define MAX_ENTITIES 256
#define MAX_DEPTH 64
#define MAX_LINES 40
#define MAX_LINE_LEN 192

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char vid[VID_MAX + 1];
    int64_t skill;
    int64_t stealth;
    int64_t weapon;
    int64_t score;
    int64_t captures;
    int64_t deployments;
    int64_t heat;
} Vigilante;

typedef struct {
    int64_t districts;
    int64_t budget;
    int64_t turn;
    bool initialized;
} Campaign;

typedef struct {
    char key[KEY_MAX + 1];
    char value[VAL_MAX + 1];
} Arg;

typedef struct {
    bool ok;
    char command[CMD_MAX + 1];
    Arg args[MAX_ARGS];
    int argc;
    char code[CODE_MAX];
} ParsedLine;

typedef struct {
    bool ok;
    int64_t value;
    char code[CODE_MAX];
} IntResult;

typedef struct {
    bool ok;
    char value[VID_MAX + 1];
    char code[CODE_MAX];
} IdResult;

typedef struct {
    bool ok;
    char value[VAL_MAX + 1];
    char code[CODE_MAX];
} TrackResult;

typedef struct {
    char lines[MAX_LINES][MAX_LINE_LEN];
    int count;
} LineBuf;

typedef struct {
    Campaign campaign;
    bool has_campaign;
    Vigilante items[MAX_ENTITIES];
    int count;
} Registry;

typedef struct {
    int depth;
    int count;
    int start;
    Registry entries[MAX_DEPTH];
} JournalLog;

typedef struct {
    Registry *registry;
    JournalLog *journal;
} Engine;

extern const char *const DOM_TRACKS[3];

static inline void lb_reset(LineBuf *buf) {
    buf->count = 0;
}

static inline void lb_add(LineBuf *buf, const char *fmt, ...) {
    va_list ap;
    if (buf->count >= MAX_LINES) {
        return;
    }
    va_start(ap, fmt);
    vsnprintf(buf->lines[buf->count], MAX_LINE_LEN, fmt, ap);
    va_end(ap);
    buf->count += 1;
}

bool lex_is_scalar(const char *text);
ParsedLine lex_parse(const char *raw);
bool lex_has_arg(const ParsedLine *line, const char *key);
const char *lex_find_arg(const ParsedLine *line, const char *key);
IntResult lex_require_int(const ParsedLine *line, const char *key, int64_t low, int64_t high);
IdResult lex_require_id(const ParsedLine *line, const char *key);
TrackResult lex_require_track(const ParsedLine *line, const char *const *allowed, int nallowed);
bool lex_reject_unknown(const ParsedLine *line, const char *const *allowed,
                        int nallowed, char *stray);

int64_t dom_effective(const Vigilante *vig);
const char *dom_status(const Vigilante *vig);
const char *dom_alert(const Vigilante *vig);
void dom_add_heat(Vigilante *vig, int64_t amount);
void dom_add_score(Vigilante *vig, int64_t amount);
int64_t dom_track_value(const Vigilante *vig, const char *track);
void dom_set_track(Vigilante *vig, const char *track, int64_t value);
Vigilante dom_build_vigilante(const char *vid, int64_t skill, int64_t stealth);
Campaign dom_build_campaign(int64_t districts, int64_t budget);
int64_t dom_track_cap(const char *track);
int64_t dom_upgrade_cost(const char *track);

void reg_init(Registry *reg);
void reg_bind(Registry *reg, Campaign campaign);
bool reg_ready(const Registry *reg);
bool reg_add(Registry *reg, const Vigilante *vig);
bool reg_has(const Registry *reg, const char *vid);
Vigilante *reg_get(Registry *reg, const char *vid);
const Vigilante *reg_get_const(const Registry *reg, const char *vid);
int reg_count(const Registry *reg);
int reg_all(const Registry *reg, Vigilante *out, int cap);
int64_t reg_total_score(const Registry *reg);
int64_t reg_total_captures(const Registry *reg);
int64_t reg_total_heat(const Registry *reg);
void reg_snapshot(const Registry *reg, Registry *out);
void reg_restore(Registry *reg, const Registry *snap);

void jrn_init(JournalLog *jrn, int depth);
void jrn_capture(JournalLog *jrn, const Registry *reg);
int jrn_size(const JournalLog *jrn);
int64_t jrn_peek_turn(const JournalLog *jrn);
StatusCode jrn_replay(JournalLog *jrn, Registry *reg, int steps, int64_t *turn, char *code);

void ops_init(Engine *eng);
void ops_handle_init(Engine *eng, const ParsedLine *line, LineBuf *out);
void ops_handle_recruit(Engine *eng, const ParsedLine *line, LineBuf *out);
void ops_handle_deploy(Engine *eng, const ParsedLine *line, LineBuf *out);
void ops_handle_upgrade(Engine *eng, const ParsedLine *line, LineBuf *out);
void ops_handle_rollback(Engine *eng, const ParsedLine *line, LineBuf *out);

bool srch_passes(const Vigilante *vig, int64_t min_score, int64_t max_heat);
int srch_filter(const Vigilante *roster, int count, int64_t min_score,
                int64_t max_heat, Vigilante *out, int cap);
void srch_order(Vigilante *roster, int count);
int srch_top_k(const Vigilante *roster, int count, int64_t k, int64_t min_score,
               int64_t max_heat, Vigilante *out, int cap);
void srch_render_ranked(const Registry *reg, int64_t k, int64_t min_score,
                        int64_t max_heat, LineBuf *out);

void met_score_list(const Registry *reg, int64_t *values, int *count);
int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int numerator, int denominator);
int64_t met_outliers(const int64_t *values, int count);
void met_render_rollup(const Registry *reg, LineBuf *out);
void met_render_individual(const Vigilante *vig, LineBuf *out);

#endif
