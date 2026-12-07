#ifndef MEDICAL_COMMON_H
#define MEDICAL_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ID_LEN 32
#define MAX_TOKEN_LEN 96
#define MAX_TOKENS 32
#define MAX_FIELDS 12
#define MAX_KEY_LEN 32
#define MAX_VALUE_LEN 48
#define MAX_STUDIES 256
#define MAX_LESIONS 24
#define MAX_SNAPSHOTS 64
#define MAX_LINE_COUNT 600
#define MAX_LINE_LEN 256

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_DUPLICATE,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_RANGE,
    ST_LIMIT,
    ST_STATE
} StatusCode;

typedef struct {
    char text[MAX_TOKEN_LEN];
} Token;

typedef struct {
    Token tokens[MAX_TOKENS];
    int count;
} TokenList;

typedef struct {
    char keys[MAX_FIELDS][MAX_KEY_LEN];
    char values[MAX_FIELDS][MAX_VALUE_LEN];
    int count;
} Fields;

typedef struct {
    char kind[12];
    int64_t size;
    int64_t confidence;
} Lesion;

typedef struct {
    char ident[MAX_ID_LEN + 1];
    char modality[8];
    char region[12];
    int64_t quality;
    Lesion lesions[MAX_LESIONS];
    int lesion_count;
    bool analyzed;
} Study;

typedef struct {
    Study items[MAX_STUDIES];
    int count;
} Registry;

typedef struct {
    Registry *frames;
    size_t head;
    size_t depth;
    size_t limit;
} Journal;

typedef struct {
    char items[MAX_LINE_COUNT][MAX_LINE_LEN];
    int count;
} LineBuffer;

extern const char *const DOM_MODALITIES[4];
extern const char *const DOM_REGIONS[5];
extern const char *const DOM_TYPES[5];

int lex_tokenize(const char *line, TokenList *out);
int lex_parse_fields(const TokenList *tokens, int start, Fields *out);
int lex_decode_id(const char *text, char *out);
int lex_decode_uint(const char *text, int64_t *out);
const char *lex_value(const Fields *fields, const char *key);
int lex_fields_only(const Fields *fields, const char *const *required,
                    int required_count, const char *const *optional,
                    int optional_count);
int dom_in_list(const char *value, const char *const *items, int count);
Study dom_make_study(const char *ident, const char *modality,
                     const char *region, int64_t quality);
int64_t dom_lesion_points(const Lesion *lesion);
int64_t dom_score(const Study *study);
const char *dom_grade(int64_t score);
const char *dom_status(const Study *study);
void dom_alerts(const Study *study, char *out, size_t capacity);

void reg_init(Registry *registry);
bool reg_has(const Registry *registry, const char *ident);
Study *reg_get(Registry *registry, const char *ident);
bool reg_add(Registry *registry, const Study *study);
bool reg_remove(Registry *registry, const char *ident);
size_t reg_count(const Registry *registry);
int reg_studies(const Registry *registry, Study *out, int capacity);
void reg_modality_counts(const Registry *registry, int64_t out[4]);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, const Registry *registry);
bool jrn_rollback(Journal *journal, Registry *registry, int64_t steps,
                  int64_t *actual, int64_t *remaining);

StatusCode ops_register(const Fields *fields, Registry *registry,
                        Journal *journal, char *line, size_t capacity);
StatusCode ops_find(const Fields *fields, Registry *registry, Journal *journal,
                    char *line, size_t capacity);
StatusCode ops_analyze(const Fields *fields, Registry *registry,
                       Journal *journal, char *line, size_t capacity);
StatusCode ops_remove(const Fields *fields, Registry *registry,
                      Journal *journal, char *line, size_t capacity);

StatusCode srch_filter(const Registry *registry, const Fields *fields,
                       LineBuffer *out);
StatusCode srch_leaderboard(const Registry *registry, int64_t top,
                            const Fields *fields, LineBuffer *out);

void met_reset(LineBuffer *buffer);
bool met_add(LineBuffer *buffer, const char *line);
void met_inspect(const Study *study, LineBuffer *out);
void met_report(const Study *study, LineBuffer *out);
const char *status_line(StatusCode status);

#endif
