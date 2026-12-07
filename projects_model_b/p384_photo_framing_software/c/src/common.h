#ifndef FRAMING_COMMON_H
#define FRAMING_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define REG_CAP 256
#define LEX_MAX_TOKENS 24
#define LEX_TOKEN_MAX 64
#define OUT_BUF 32768
#define JOURNAL_CAP 1024

typedef int64_t i64;

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef enum { STYLE_CLASSIC = 0, STYLE_MODERN = 1, STYLE_ARTISTIC = 2 } StyleId;
typedef enum { EFFECT_NONE = 0, EFFECT_SHADOW = 1, EFFECT_VIGNETTE = 2 } EffectId;

typedef struct {
    StatusCode status;
    char code[24];
} CliError;

typedef struct {
    char id[33];
    StyleId style;
    int width;
    int border;
    EffectId effect;
} Frame;

typedef struct {
    char key[24];
    char value[64];
} Change;

typedef struct {
    Frame frames[REG_CAP];
    int count;
    i64 additions;
    i64 removals;
} Registry;

typedef struct {
    Frame frames[REG_CAP];
    int count;
} Snapshot;

typedef struct {
    Snapshot *items;
    int len;
    int cap;
    i64 revision;
    i64 replayed;
} Journal;

typedef struct {
    bool has_style;
    bool has_effect;
    bool has_min_width;
    bool has_max_width;
    bool has_min_score;
    bool has_max_score;
    bool has_limit;
    StyleId style;
    EffectId effect;
    int min_width;
    int max_width;
    i64 min_score;
    i64 max_score;
    int limit;
    char sort_key[16];
} FilterClauses;

void cli_set_error(CliError *err, StatusCode status, const char *code);

int lex_tokenize(const char *line, char tokens[LEX_MAX_TOKENS][LEX_TOKEN_MAX]);
bool lex_parse_id(const char *token, char out[33], CliError *err);
bool lex_parse_int(const char *token, i64 low, i64 high, i64 *out, CliError *err);
bool lex_lower_choice(const char *token, const char *const names[], int count,
                      int *index, CliError *err);
int lex_parse_pairs(char tokens[LEX_MAX_TOKENS][LEX_TOKEN_MAX], int count,
                    Change changes[4], CliError *err);

extern const char *const DOM_STYLES[3];
extern const char *const DOM_EFFECTS[3];
bool dom_parse_frame(const char *id, int style_index, i64 width, i64 border,
                     int effect_index, Frame *out, CliError *err);
bool dom_with_field(const Frame *source, const char *key, const char *value,
                    Frame *out, CliError *err);
i64 dom_score(const Frame *frame);
void dom_row(const Frame *frame, char *out, size_t cap);

void reg_init(Registry *reg);
Frame *reg_get(Registry *reg, const char *id);
bool reg_add(Registry *reg, const Frame *frame, CliError *err);
bool reg_replace(Registry *reg, const Frame *frame, CliError *err);
bool reg_remove(Registry *reg, const char *id, CliError *err);
int reg_view(Registry *reg, Frame *out);
void reg_copy_frames(Registry *reg, Frame *out);
bool reg_restore(Registry *reg, const Frame *items, int count);

bool jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, Registry *reg, CliError *err);
Snapshot *jrn_rewind(Journal *journal, int steps);
i64 jrn_bump(Journal *journal);
i64 jrn_revision(const Journal *journal);
int jrn_depth(const Journal *journal);

bool ops_register(Registry *reg, Journal *journal, const Frame *frame,
                  char *out, size_t cap, CliError *err);
bool ops_update(Registry *reg, Journal *journal, const char *id,
                Change *changes, int count, char *out, size_t cap, CliError *err);
bool ops_remove(Registry *reg, Journal *journal, const char *id,
                char *out, size_t cap, CliError *err);
bool ops_rollback(Registry *reg, Journal *journal, int steps,
                  char *out, size_t cap, CliError *err);

bool srch_parse_clauses(char tokens[LEX_MAX_TOKENS][LEX_TOKEN_MAX], int count,
                        FilterClauses *clauses, CliError *err);
bool srch_filter(Registry *reg, const FilterClauses *clauses,
                 char *out, size_t cap, CliError *err);
bool srch_leaderboard(Registry *reg, int limit, char *out, size_t cap, CliError *err);

bool met_summary(Registry *reg, char *out, size_t cap);
void met_detail(const Frame *frame, i64 revision, char *out, size_t cap);

#endif
