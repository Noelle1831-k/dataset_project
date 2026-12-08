#ifndef PHOTO_COMMON_H
#define PHOTO_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_SIDE 20000
#define MAX_PHOTOS 200
#define MAX_STEPS 100
#define MAX_ID 24
#define MAX_PAIRS 12
#define MAX_LINE 1024
#define MAX_RESULT_LINES 3
#define RESULT_LINE_CAP 512

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_RANGE,
    ST_DUP_ID,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_VERSION
} StatusCode;

typedef struct {
    char photo_id[MAX_ID + 1];
    int64_t width;
    int64_t height;
    int64_t subject_px;
    char bg_style[10];
    char state[8];
    int64_t score;
    int64_t mask_px;
    int64_t radius;
    int64_t tolerance;
    int64_t version;
} Photo;

typedef struct {
    char key[32];
    char value[48];
} Pair;

typedef struct {
    char command[32];
    Pair pairs[MAX_PAIRS];
    int pair_count;
} ParsedLine;

typedef struct {
    Photo photos[MAX_PHOTOS];
    int count;
} Registry;

typedef struct {
    Photo *snapshots;
    size_t count;
    size_t capacity;
    char photo_id[MAX_ID + 1];
} History;

typedef struct {
    History entries[MAX_PHOTOS];
    int count;
} Journal;

typedef struct {
    StatusCode status;
    char lines[MAX_RESULT_LINES][RESULT_LINE_CAP];
    int line_count;
} OperationResult;

typedef struct {
    int64_t color;
    int64_t blur;
    int64_t gradient;
} StyleCounts;

extern const char * const BG_STYLES[3];
extern const char * const STATES[2];

StatusCode lex_tokenize(const char *line, ParsedLine *parsed);
StatusCode lex_decode_int(const char *text, int64_t low, int64_t high,
                          int64_t *value);
StatusCode lex_decode_enum(const char *text, const char * const *allowed,
                           int count, char *out, size_t cap);
StatusCode lex_check_keys(const ParsedLine *parsed, const char * const *allowed,
                          int count);
StatusCode lex_require_keys(const ParsedLine *parsed,
                            const char * const *required, int count);
const char *lex_get(const ParsedLine *parsed, const char *key);
bool lex_identifier(const char *text);
bool lex_blank(const char *line);

int64_t dom_bounded(int64_t value, int64_t low, int64_t high);
int64_t dom_total_px(const Photo *photo);
int64_t dom_coverage_bp(int64_t pixels, int64_t total_px);
void dom_make_photo(Photo *photo, const char *photo_id, int64_t width,
                    int64_t height, int64_t subject_px, const char *bg_style);
int64_t dom_score_for_mask(int64_t mask_px, int64_t subject_px);
int64_t dom_score_after_refine(int64_t score, int64_t radius,
                               int64_t tolerance);

int reg_count(const Registry *registry);
Photo *reg_get(Registry *registry, const char *photo_id);
const Photo *reg_get_const(const Registry *registry, const char *photo_id);
bool reg_add(Registry *registry, const Photo *photo);
bool reg_replace(Registry *registry, const Photo *photo);
int reg_all(const Registry *registry, Photo *out, int cap);
StyleCounts reg_style_counts(const Registry *registry);

bool jrn_record(Journal *journal, const Photo *photo);
bool jrn_rewind(Journal *journal, const char *photo_id, int64_t steps,
                Photo *snapshot);
size_t jrn_depth(const Journal *journal, const char *photo_id);
void jrn_free(Journal *journal);

StatusCode ops_register(Registry *registry, Journal *journal,
                        const ParsedLine *parsed, OperationResult *result);
StatusCode ops_mask(Registry *registry, Journal *journal,
                    const ParsedLine *parsed, OperationResult *result);
StatusCode ops_replace(Registry *registry, Journal *journal,
                       const ParsedLine *parsed, OperationResult *result);
StatusCode ops_refine(Registry *registry, Journal *journal,
                      const ParsedLine *parsed, OperationResult *result);
StatusCode ops_rollback(Registry *registry, Journal *journal,
                        const ParsedLine *parsed, OperationResult *result);

StatusCode srch_filter(const Registry *registry, const ParsedLine *parsed,
                       int64_t *match_count, Photo *rows, int cap,
                       int *row_count);
void srch_row_line(const Photo *photo, char *out, size_t cap);

void met_summary_line(const Registry *registry, char *out, size_t cap);
void met_report_line(const Photo *photo, char *out, size_t cap);

#endif
