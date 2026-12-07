#ifndef DATA_CORRELATOR_COMMON_H
#define DATA_CORRELATOR_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define DC_MAX_SERIES 64
#define DC_MAX_SAMPLES 64
#define DC_MAX_ARGS 8
#define DC_MAX_FRAMES 128
#define DC_ID_MAX 24
#define DC_NAME_MAX 24

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char code[24];
} Error;

static inline void err_set(Error *error, const char *code) {
    snprintf(error->code, sizeof(error->code), "%s", code);
}

typedef struct {
    char key[16];
    char value[64];
} LexArg;

typedef struct {
    char verb[32];
    int argc;
    LexArg args[DC_MAX_ARGS];
} LexCommand;

typedef struct {
    char ident[DC_ID_MAX + 1];
    char name[DC_NAME_MAX + 1];
    char group;
    int sample_count;
    int64_t samples[DC_MAX_SAMPLES];
} Series;

typedef struct {
    int64_t revision;
    int count;
    Series items[DC_MAX_SERIES];
} RegSnapshot;

typedef struct {
    int64_t revision;
    int count;
    Series items[DC_MAX_SERIES];
} Registry;

typedef struct {
    RegSnapshot *frames;
    int capacity;
    int count;
    int start;
} Journal;

typedef struct {
    char ident[DC_ID_MAX + 1];
    int64_t coeff;
} RankRow;

typedef struct {
    int64_t n;
    int64_t sum;
    int64_t min_value;
    int64_t max_value;
    int64_t mean_bp;
    int64_t median_bp;
    int64_t p25_bp;
    int64_t p75_bp;
} SampleStats;

bool lex_parse(const char *line, LexCommand *command, Error *error);
const char *lex_get(const LexCommand *command, const char *key);
bool lex_required(const LexCommand *command, const char *key,
                  const char **value, Error *error);
bool lex_decode_int(const char *text, int64_t low, int64_t high,
                    int64_t *value, Error *error);
bool lex_optional_int(const LexCommand *command, const char *key,
                      int64_t fallback, int64_t low, int64_t high,
                      int64_t *value, Error *error);
bool lex_id(const char *text, char out[DC_ID_MAX + 1], Error *error);
bool lex_name(const char *text, char out[DC_NAME_MAX + 1], Error *error);
bool lex_group(const char *text, char *out, Error *error);
bool lex_method(const char *text, char out[16], Error *error);
bool lex_reject_unknown(const LexCommand *command,
                        const char *const allowed[], size_t allowed_count,
                        Error *error);

bool dom_build_series(const char *ident, const char *name, const char *group,
                      Series *series, Error *error);
bool dom_eligible(const Series *left, const Series *right);
const char *dom_strength(int64_t basis_points);
const char *dom_direction(int64_t basis_points);

void reg_init(Registry *registry);
bool reg_contains(const Registry *registry, const char *ident);
Series *reg_find(Registry *registry, const char *ident);
const Series *reg_find_const(const Registry *registry, const char *ident);
bool reg_add(Registry *registry, const Series *series, Error *error);
bool reg_remove(Registry *registry, const char *ident, Error *error);
void reg_commit(Registry *registry);
int64_t reg_revision(const Registry *registry);
void reg_snapshot(const Registry *registry, RegSnapshot *snapshot);
void reg_restore(Registry *registry, const RegSnapshot *snapshot);

Journal *jrn_create(int capacity);
void jrn_destroy(Journal *journal);
bool jrn_record(Journal *journal, const RegSnapshot *snapshot);
int jrn_depth(const Journal *journal);
int64_t jrn_undo(Journal *journal, Registry *registry, int64_t limit);

bool ops_register(Registry *registry, Journal *journal,
                  const char *ident, const char *name, const char *group,
                  char *out, size_t cap, Error *error);
bool ops_append(Registry *registry, Journal *journal,
                const char *ident, int64_t value,
                char *out, size_t cap, Error *error);
bool ops_update(Registry *registry, Journal *journal,
                const char *ident, int64_t index, int64_t value,
                char *out, size_t cap, Error *error);
bool ops_remove(Registry *registry, Journal *journal, const char *ident,
                char *out, size_t cap, Error *error);
bool ops_rollback(Registry *registry, Journal *journal, int64_t requested,
                  char *out, size_t cap, Error *error);

int64_t met_round_div(int64_t numerator, int64_t denominator);
bool met_pearson(const int64_t *left, int left_count,
                 const int64_t *right, int right_count,
                 int64_t *coeff, Error *error);
bool met_spearman(const int64_t *left, int left_count,
                  const int64_t *right, int right_count,
                  int64_t *coeff, Error *error);
bool met_correlate(const Series *left, const Series *right,
                   const char *method, int64_t *coeff, Error *error);
SampleStats met_describe(const int64_t *values, int count);
void met_format_correlation(const Series *left, const Series *right,
                            const char *method, int64_t coeff,
                            char *out, size_t cap);
void met_format_report(const Series *series, char *out, size_t cap);
void met_format_rank_header(const char *anchor, const char *method,
                            int count, char *out, size_t cap);
void met_format_rank_row(int position, const char *ident, int64_t coeff,
                         char *out, size_t cap);

bool srch_rank(const Registry *registry, const Series *anchor,
               const char *method, int64_t limit, const char *group,
               RankRow *rows, int *row_count, Error *error);

#endif
