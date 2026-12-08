#ifndef P365_COMMON_H
#define P365_COMMON_H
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

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_SYNTAX, ST_UNKNOWN } StatusCode;

typedef struct {
    char sid[17];
    char kind[12];
    int64_t cases;
    int64_t coverage;
} Suite;

typedef struct { char key[13]; char value[32]; } Field;
typedef struct { char command[16]; Field fields[12]; size_t field_count; } Parsed;
typedef struct { char **items; size_t count; size_t cap; } LineBuf;
typedef struct { Suite *rows; size_t count; size_t cap; } Registry;
typedef struct {
    Suite *snapshots[64];
    size_t counts[64];
    char labels[64][32];
    size_t count;
} Journal;

const char *st_text(StatusCode status);
StatusCode lex_parse(const char *line, Parsed *out, bool *present);
StatusCode lex_int(const char *raw, int64_t low, int64_t high, int64_t *out);
StatusCode lex_id(const char *raw, char out[17]);
const char *lex_get(const Parsed *parsed, const char *key);
StatusCode lex_require_exact(const Parsed *parsed, const char *const *keys, size_t count);
StatusCode lex_require_subset(const Parsed *parsed, const char *const *keys, size_t count);

bool dom_kind_valid(const char *kind);
StatusCode dom_build(Suite *out, const char *sid, const char *kind, int64_t cases, int64_t coverage);
StatusCode dom_update(Suite *suite, const int64_t *cases, const int64_t *coverage);
Suite dom_clone_row(const Suite *source);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
StatusCode reg_add(Registry *reg, const Suite *suite);
const Suite *reg_find(const Registry *reg, const char *sid);
bool reg_has(const Registry *reg, const char *sid);
StatusCode reg_remove(Registry *reg, const char *sid);
size_t reg_count(const Registry *reg);
int64_t reg_total_cases(const Registry *reg);
Suite *reg_snapshot(const Registry *reg, size_t *count);
void reg_replace(Registry *reg, Suite *rows, size_t count, size_t cap);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_record(Journal *journal, const Registry *reg, const char *label);
bool jrn_empty(const Journal *journal);
size_t jrn_depth(const Journal *journal);
size_t jrn_rewind(Journal *journal, size_t steps, Suite **rows, size_t *count);

StatusCode ops_define(const Parsed *parsed, Registry *reg, Journal *journal, LineBuf *out);
StatusCode ops_update(const Parsed *parsed, Registry *reg, Journal *journal, LineBuf *out);
StatusCode ops_remove(const Parsed *parsed, Registry *reg, Journal *journal, LineBuf *out);
StatusCode ops_rollback(const Parsed *parsed, Registry *reg, Journal *journal, LineBuf *out);

int64_t srch_score(const Suite *row, const char *metric);
StatusCode srch_filter(const Registry *reg, const Parsed *parsed, LineBuf *out);
StatusCode srch_rank(const Registry *reg, const Parsed *parsed, LineBuf *out);
StatusCode met_report(const Registry *reg, LineBuf *out);

void lb_init(LineBuf *buf);
bool lb_add(LineBuf *buf, const char *fmt, ...);
void lb_print(const LineBuf *buf);
void lb_free(LineBuf *buf);
#endif
