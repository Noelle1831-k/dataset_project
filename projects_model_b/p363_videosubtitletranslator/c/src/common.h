#pragma once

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

#define KEY_MAX 12
#define KEY_LEN 16
#define VAL_MAX 32
#define VAL_LEN 40
#define PID_LEN 32
#define NAME_LEN 40
#define MAX_FIELDS 12
#define MAX_CUES 400000
#define MAX_CHARS 8000000
#define LOW_COVERAGE 5000

extern const char *const FORMAT_NAMES[2];
extern const char *const LANG_NAMES[10];
extern const char *const STATUS_NAMES[4];

typedef enum {
    ST_OK = 0, ST_SYNTAX, ST_ARG, ST_RANGE, ST_DUP,
    ST_NOT_FOUND, ST_STATE, ST_EMPTY
} StatusCode;

typedef struct {
    char key[KEY_LEN];
    char value[VAL_LEN];
} Field;

typedef struct {
    char verb[KEY_LEN];
    Field fields[MAX_FIELDS];
    int nfields;
} Line;

typedef struct {
    char pid[PID_LEN];
    char video[NAME_LEN];
    char src[8];
    char dst[8];
    char fmt[8];
    int64_t cues;
    int64_t chars;
    int64_t cost;
    int64_t rev;
    char status[12];
    int64_t coverage;
    int64_t segs;
} Project;

typedef struct {
    int64_t cues;
    int64_t chars;
    int64_t cost;
    int64_t rev;
    char fmt[8];
    char status[12];
    int64_t coverage;
    int64_t segs;
} Snapshot;

typedef struct {
    int created;
    char pid[PID_LEN];
    Snapshot snap;
} JournalEntry;

typedef struct {
    JournalEntry *items;
    size_t len;
    size_t cap;
} JournalLog;

typedef struct {
    Project *items;
    size_t len;
    size_t cap;
    int64_t added;
    int64_t removed;
} Registry;

typedef struct {
    int64_t count;
    int64_t cues;
    int64_t chars;
    int64_t cost;
} Totals;

typedef struct {
    char **lines;
    size_t len;
    size_t cap;
} TextBuf;

typedef struct {
    Registry *reg;
    JournalLog *jrn;
} OperationEngine;

const char *st_code(StatusCode status);

void tb_init(TextBuf *buf);
int tb_add(TextBuf *buf, const char *line);
int tb_printf(TextBuf *buf, const char *format, ...);
void tb_free(TextBuf *buf);

StatusCode lex_parse_line(const char *raw, Line *out);
StatusCode lex_parse_int(const char *raw, int64_t low, int64_t high, int64_t *out);
StatusCode lex_parse_word(const char *raw, size_t low_len, size_t high_len,
                          char *out, size_t out_size);
StatusCode lex_parse_enum(const char *raw, const char *const *allowed, int count,
                          char *out, size_t out_size);
StatusCode lex_has_only(const Line *line, const char *const *allowed, int count);
StatusCode lex_require(const Line *line, const char *const *names, int count);
const char *lex_field(const Line *line, const char *key);

int64_t dom_unit_cost(int64_t cues, int64_t chars);
int64_t dom_coverage_bps(int64_t segs, int64_t cues);
void dom_classify(int64_t segs, int64_t cues, char *out, size_t out_size);
void dom_build(Project *project, const char *pid, const char *video,
               const char *src, const char *dst, const char *fmt,
               int64_t cues, int64_t chars);
void dom_snapshot(const Project *project, Snapshot *snap);
void dom_restore(Project *project, const Snapshot *snap);
void dom_refresh_cost(Project *project);

void reg_init(Registry *reg);
int reg_add(Registry *reg, const Project *project);
Project *reg_get(Registry *reg, const char *pid);
int reg_remove(Registry *reg, const char *pid);
int64_t reg_count(const Registry *reg);
Project **reg_all_sorted(Registry *reg, size_t *out_count);
Totals reg_totals(const Registry *reg);
int64_t reg_count_status(const Registry *reg, const char *status);
void reg_free(Registry *reg);

void jrn_init(JournalLog *journal);
int64_t jrn_size(const JournalLog *journal);
StatusCode jrn_record_create(JournalLog *journal, const char *pid);
StatusCode jrn_record_mutation(JournalLog *journal, const char *pid,
                               const Snapshot *snap);
StatusCode jrn_undo(JournalLog *journal, Registry *reg, int64_t n);
void jrn_free(JournalLog *journal);

StatusCode ops_create(OperationEngine *eng, const Line *line, TextBuf *out);
StatusCode ops_translate(OperationEngine *eng, const Line *line, TextBuf *out);
StatusCode ops_revise(OperationEngine *eng, const Line *line, TextBuf *out);
StatusCode ops_lock(OperationEngine *eng, const Line *line, TextBuf *out);
StatusCode ops_rollback(OperationEngine *eng, const Line *line, TextBuf *out);

StatusCode srch_filter(Registry *reg, const Line *line, TextBuf *out);
StatusCode srch_leaderboard(Registry *reg, const Line *line, TextBuf *out);

char *met_render_row(const Project *project, char *buf, size_t size);
char *met_render_project(const Project *project, char *buf, size_t size);
int64_t met_median(const int64_t *values, size_t count);
int64_t met_percentile(const int64_t *values, size_t count, int pct);
StatusCode met_report(Registry *reg, const Line *line, TextBuf *out);
