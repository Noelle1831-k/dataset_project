#ifndef KNOWLEDGE_COMMON_H
#define KNOWLEDGE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define KS_MAX_FIELDS 8
#define KS_MAX_VERB 16
#define KS_MAX_KEY 24
#define KS_MAX_VALUE 64
#define KS_ID_CAP 13
#define KS_TITLE_CAP 33
#define KS_CATEGORY_CAP 17

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_DOMAIN,
    ST_DUPLICATE,
    ST_NOT_FOUND,
    ST_ROLLBACK_RANGE
} StatusCode;

typedef struct {
    int64_t start;
    int64_t end;
} Span;

typedef struct {
    char id[KS_ID_CAP];
    char title[KS_TITLE_CAP];
    char category[KS_CATEGORY_CAP];
    int64_t pages;
    int64_t quality;
    Span *spans;
    int span_count;
    int span_cap;
} DomSource;

typedef struct {
    int64_t version;
    DomSource *records;
    int count;
} Snapshot;

typedef struct {
    DomSource *items;
    int count;
    int cap;
    int64_t version;
} Registry;

typedef struct {
    Snapshot *items;
    int count;
    int cap;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

typedef struct {
    char verb[KS_MAX_VERB];
    char keys[KS_MAX_FIELDS][KS_MAX_KEY];
    char values[KS_MAX_FIELDS][KS_MAX_VALUE];
    int count;
    StatusCode status;
} Parsed;

typedef struct {
    bool has_category;
    char category[KS_CATEGORY_CAP];
    bool has_min_quality;
    int64_t min_quality;
    bool has_max_pages;
    int64_t max_pages;
} SearchFilter;

typedef struct {
    int span_count;
    int64_t coverage_bp;
} HighlightResult;

typedef struct {
    int64_t version;
    int count;
} RollbackResult;

const char *st_name(StatusCode status);

StatusCode lex_parse(const char *line, Parsed *out);
StatusCode lex_int(const char *raw, int64_t low, int64_t high, int64_t *out);
StatusCode lex_id(const char *raw, char *out, size_t cap);
bool lex_has(const Parsed *parsed, const char *key);
const char *lex_value(const Parsed *parsed, const char *key);
StatusCode lex_exact(const Parsed *parsed, const char **names, int count);
StatusCode lex_optional(const Parsed *parsed, const char **names, int count);

bool dom_text_valid(const char *value);
void dom_lower(const char *input, char *out, size_t cap);
StatusCode dom_make_source(const char *id, const char *title, const char *category,
                           int64_t pages, int64_t quality, DomSource *out);
void dom_source_free(DomSource *source);
StatusCode dom_clone_source(const DomSource *source, DomSource *out);
StatusCode dom_apply_update(DomSource *source, const char *field, const char *raw);
StatusCode dom_merge_span(DomSource *source, int64_t start, int64_t end);
int64_t dom_coverage_bp(const DomSource *source);
int dom_compare_ci(const char *left, const char *right);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
DomSource *reg_find(Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, const DomSource *source);
StatusCode reg_replace(Registry *registry, const DomSource *source);
bool reg_remove(Registry *registry, const char *id);
int64_t reg_bump(Registry *registry);
StatusCode reg_snapshot(const Registry *registry, Snapshot *out);
void reg_restore(Registry *registry, const Snapshot *snapshot);
void snap_free(Snapshot *snapshot);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
StatusCode jrn_record(Journal *journal, Snapshot *snapshot);
bool jrn_restore(Journal *journal, int64_t steps, Snapshot *out);
int jrn_depth(const Journal *journal);
int64_t jrn_latest_version(const Journal *journal);

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal);
StatusCode ops_register(OperationEngine *engine, const char *id, const char *title,
                        const char *category, int64_t pages, int64_t quality, int64_t *version);
StatusCode ops_update(OperationEngine *engine, const char *id, const char *field, const char *raw,
                      int64_t *version);
StatusCode ops_remove(OperationEngine *engine, const char *id, int64_t *version);
StatusCode ops_highlight(OperationEngine *engine, const char *id, int64_t start, int64_t end,
                         HighlightResult *out);
StatusCode ops_rollback(OperationEngine *engine, int64_t steps, RollbackResult *out);

StatusCode srch_search(const Registry *registry, const SearchFilter *filter, const char *sort_field,
                       const char *order, int64_t limit, DomSource ***out, int *out_count);

void met_format_source(const DomSource *source, char *out, size_t cap);
StatusCode met_report(const Registry *registry, char *out, size_t cap);
int64_t met_median_pages(const int64_t *values, int count);
int64_t met_p90_pages(const int64_t *values, int count);

#endif
