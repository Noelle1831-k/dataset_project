#ifndef P359_COMMON_H
#define P359_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_PRESETS 160
#define MAX_TOKENS 8
#define MAX_TOKEN_LEN 96
#define MAX_NAME_LEN 64
#define MAX_ID_LEN 24
#define MAX_LINES 256
#define MAX_LINE_LEN 192
#define JOURNAL_LIMIT 200

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char id[MAX_ID_LEN + 1];
    char name[MAX_NAME_LEN + 1];
    char effect[16];
    int64_t brightness;
    int64_t contrast;
    int64_t saturation;
    int64_t applies;
    int64_t seq;
} Preset;

typedef struct {
    Preset items[MAX_PRESETS];
    int count;
    int64_t seq;
    int64_t effect_counts[3];
} Registry;

typedef struct {
    char keys[MAX_TOKENS][32];
    char values[MAX_TOKENS][MAX_TOKEN_LEN];
    int n;
} Fields;

typedef struct {
    char tok[MAX_TOKENS + 8][MAX_TOKEN_LEN];
    int n;
} TokenList;

typedef struct {
    char lines[MAX_LINES][MAX_LINE_LEN];
    int n_lines;
    const char *err;
    int stop;
} Outcome;

typedef struct {
    Preset *items;
    int count;
    int64_t seq;
} Snapshot;

typedef struct {
    Snapshot entries[JOURNAL_LIMIT];
    int n;
    int64_t total_captures;
} Journal;

/* lexer */
void lex_tokenize(const char *line, TokenList *list);
const char *lex_split_pairs(const TokenList *list, Fields *fields);
bool lex_decode_int(const char *raw, int64_t *out);
const char *lex_decode_bounded(const char *raw, int64_t low, int64_t high, int64_t *out);
const char *lex_decode_word(const char *raw, const char *const *allowed, int n_allowed, const char **out);
void lex_upper(char *text);
int lex_key_index(const Fields *fields, const char *key);

/* domain */
int64_t dom_idiv(int64_t value, int64_t divisor);
int64_t dom_clamp(int64_t value, int64_t low, int64_t high);
int64_t dom_score_of(const Preset *preset);
void dom_build(Preset *preset, const char *id, const char *name);
int64_t dom_transform_pixel(const Preset *preset, int64_t px);
bool dom_valid_param(const char *key);
bool dom_valid_effect(const char *effect);
bool dom_valid_id(const char *token);
int dom_effect_index(const char *effect);

/* registry */
void reg_init(Registry *reg);
StatusCode reg_add(Registry *reg, const Preset *preset);
Preset *reg_find(Registry *reg, const char *id);
bool reg_has(const Registry *reg, const char *id);
StatusCode reg_remove(Registry *reg, const char *id);
void reg_retag(Registry *reg, const char *new_effect, const char *old_effect);
int reg_count(const Registry *reg);
bool reg_is_empty(const Registry *reg);
int reg_sorted(const Registry *reg, Preset **out);
void reg_snapshot(const Registry *reg, Snapshot *snap);
void reg_restore(Registry *reg, const Snapshot *snap);

/* journal */
void jrn_init(Journal *journal);
void jrn_capture(Journal *journal, const Registry *reg);
int jrn_depth(const Journal *journal);
int64_t jrn_rollback(Journal *journal, int64_t steps, Registry *reg);
void jrn_clear(Journal *journal);

/* ops */
void ops_create(Registry *reg, Journal *journal, const Fields *fields, Outcome *out);
void ops_set_param(Registry *reg, Journal *journal, const Fields *fields, Outcome *out);
void ops_apply_pixel(Registry *reg, Journal *journal, const Fields *fields, Outcome *out);
void ops_remove(Registry *reg, Journal *journal, const Fields *fields, Outcome *out);
void ops_inspect(Registry *reg, const Fields *fields, Outcome *out);
void ops_rollback(Registry *reg, Journal *journal, const Fields *fields, Outcome *out);

/* search */
void srch_select(Registry *reg, const Fields *fields, Outcome *out);
void srch_rank(Registry *reg, const Fields *fields, Outcome *out);

/* metrics */
void met_summarise(Registry *reg, Outcome *out);
void met_format_match(const Preset *preset, char *buffer, size_t size);
void met_format_error(const char *code, char *buffer, size_t size);

/* main */
void app_out_add(Outcome *out, const char *text);
#endif
