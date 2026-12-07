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

#define LEX_MAX_TOKENS 24
#define LEX_TOKEN_LEN 80
#define LEX_MAX_FIELDS 16
#define LEX_KEY_LEN 24
#define LEX_VALUE_LEN 80
#define DOM_MAX_PITCHES 64
#define REG_MAX_SCALES 256
#define JRN_MAX_HISTORIES 256

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_BAD_VALUE,
    ST_BAD_COMMAND
} StatusCode;

typedef struct {
    char key[LEX_KEY_LEN];
    char value[LEX_VALUE_LEN];
} LexField;

typedef struct {
    LexField items[LEX_MAX_FIELDS];
    int count;
} LexFields;

typedef struct {
    int pitch;
    char label[9];
} DomPitch;

typedef struct {
    char id[17];
    char name[25];
    int root;
    int octaves;
    int version;
    DomPitch pitches[DOM_MAX_PITCHES];
    int count;
} DomScale;

typedef struct {
    DomScale scales[REG_MAX_SCALES];
    int count;
    int insertions;
} Registry;

typedef struct {
    DomPitch items[DOM_MAX_PITCHES];
    int count;
} DomSnapshot;

typedef struct {
    char sid[17];
    DomSnapshot *frames;
    int depth;
    int capacity;
} JrnHistory;

typedef struct {
    JrnHistory items[JRN_MAX_HISTORIES];
    int count;
    int records;
    int replays;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OpsEngine;

typedef struct {
    int count;
    int distinct;
    int min_pitch;
    int max_pitch;
    int span;
    int mean;
    int median_x2;
    int p25;
    int p75;
    int outliers;
} MetSummary;

int lex_tokenize(const char *line, char tokens[][LEX_TOKEN_LEN], int max_tokens);
int lex_split_fields(char tokens[][LEX_TOKEN_LEN], int ntokens, LexFields *fields);
int lex_parse_i64(const char *text, int64_t *value);
int lex_bounded(const char *text, int64_t low, int64_t high, int64_t *value);
int lex_require_keys(const LexFields *fields, const char *const *required, int nreq,
                     const char *const *optional, int nopt);
int lex_valid_token(const char *text, size_t limit, const char *extra);
const char *lex_field(const LexFields *fields, const char *key);

const char *dom_note_label(int pitch);
StatusCode dom_make_scale(const char *sid, const char *name, int root, int octaves,
                          DomScale *out);
int dom_find_pitch(const DomScale *scale, int pitch);
int dom_scale_span(const DomScale *scale);
int dom_can_add(const DomScale *scale, int pitch);
int dom_insert_pitch(DomScale *scale, int pitch, const char *label);
int dom_remove_pitch(DomScale *scale, int pitch);
void dom_snapshot(const DomScale *scale, DomSnapshot *snapshot);
void dom_restore(DomScale *scale, const DomSnapshot *snapshot);

void reg_init(Registry *reg);
int reg_add(Registry *reg, const DomScale *scale);
DomScale *reg_get(Registry *reg, const char *sid);
int reg_has(const Registry *reg, const char *sid);
int reg_values(Registry *reg, DomScale **out, int max);
int reg_count(const Registry *reg);
int reg_pitch_total(const Registry *reg);

void jrn_init(Journal *journal);
int jrn_record(Journal *journal, const char *sid, const DomSnapshot *snapshot);
int jrn_rollback(Journal *journal, DomScale *scale);
int jrn_depth(const Journal *journal, const char *sid);
void jrn_free(Journal *journal);

void ops_init(OpsEngine *ops, Registry *registry, Journal *journal);
void ops_define(OpsEngine *ops, const LexFields *fields, char *out, size_t cap);
void ops_add(OpsEngine *ops, const LexFields *fields, char *out, size_t cap);
void ops_remove(OpsEngine *ops, const LexFields *fields, char *out, size_t cap);
void ops_rollback(OpsEngine *ops, const LexFields *fields, char *out, size_t cap);

int srch_filter(const DomScale *scale, int low, int high, int *out, int max);
void srch_format(const int *pitches, int count, char *out, size_t cap);
void srch_leaderboard(DomScale **scales, int count, int limit, char *out, size_t cap);

int met_percentile(const int *values, int count, int percent);
MetSummary met_summarize(const DomScale *scale);
void met_report(const DomScale *scale, char *out, size_t cap);
void met_inspect(const DomScale *scale, char *out, size_t cap);
#endif
