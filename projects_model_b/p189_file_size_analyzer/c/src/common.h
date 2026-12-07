#ifndef FILE_SIZE_COMMON_H
#define FILE_SIZE_COMMON_H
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

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY,
               ST_EXISTS, ST_SYNTAX, ST_INTERNAL } StatusCode;

typedef struct {
    int64_t id;
    char path[65];
    int64_t size;
    char category[33];
} Record;

typedef struct {
    char cmd[16];
    int64_t id;
    char path[65];
    int64_t size;
    char category[33];
    int64_t low;
    int64_t high;
    int64_t limit;
    int64_t steps;
} Request;

typedef struct {
    int64_t count;
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t maximum;
} Stats;

typedef struct {
    char **items;
    size_t len;
    size_t cap;
} OutLines;

typedef struct {
    Record *items;
    size_t len;
    size_t cap;
} Registry;

typedef struct {
    char kind[16];
    int64_t id;
    bool had_old;
    Record old_record;
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    size_t len;
    size_t cap;
} Journal;

StatusCode lex_parse_line(const char *line, Request *request);
const char *status_text(StatusCode status);
StatusCode dom_build_record(int64_t id, const char *path, int64_t size,
                            const char *category, Record *record);
void dom_describe(const Record *record, char *buffer, size_t cap);
int dom_compare_records(const void *left, const void *right);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
StatusCode reg_add(Registry *registry, const Record *record);
StatusCode reg_put(Registry *registry, const Record *record);
Record *reg_get(Registry *registry, int64_t id);
StatusCode reg_discard(Registry *registry, int64_t id);
size_t reg_count(const Registry *registry);
int64_t reg_total_size(const Registry *registry);
Record *reg_records(const Registry *registry, size_t *count);

StatusCode jrn_init(Journal *journal);
void jrn_free(Journal *journal);
StatusCode jrn_push(Journal *journal, const char *kind, int64_t id,
                    const Record *old_record);
int64_t jrn_rollback(Journal *journal, Registry *registry, int64_t steps);

StatusCode srch_filter(const Record *records, size_t count,
                       const char *category, int64_t low, int64_t high,
                       Record **out, size_t *out_count);
StatusCode srch_leaderboard(const Record *records, size_t count, int64_t limit,
                            Record **out, size_t *out_count);

void out_init(OutLines *out);
void out_free(OutLines *out);
StatusCode out_pushf(OutLines *out, const char *format, ...);
Stats met_summarize(const Record *records, size_t count);
StatusCode met_report_line(const Record *records, size_t count,
                           char *buffer, size_t cap);
StatusCode met_push_filter(OutLines *out, const Record *rows, size_t count);
StatusCode met_push_leaderboard(OutLines *out, const Record *rows, size_t count);

StatusCode ops_execute(const Request *request, Registry *registry,
                       Journal *journal, OutLines *out);
#endif
