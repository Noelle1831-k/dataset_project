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

#define MAX_SIZE 2000000000LL
#define MAX_ACTIVE 1000
#define MAX_TOP 20
#define MAX_LIMIT 50
#define MAX_FIELDS 8
#define MAX_HISTORY 4096
#define MAX_GROUPS 500

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_DUPLICATE,
    ST_EMPTY, ST_RANGE, ST_SYNTAX
} StatusCode;

typedef struct {
    char key[16];
    char value[128];
} Field;

typedef struct {
    char command[16];
    Field fields[MAX_FIELDS];
    int nfields;
} Parsed;

typedef struct {
    char id[17];
    char name[33];
    int64_t size;
    char hash[9];
    char path[81];
} FileRecord;

typedef struct {
    FileRecord items[MAX_ACTIVE];
    int count;
    int64_t added_total;
} Registry;

typedef enum { J_INDEX, J_UPDATE, J_REMOVE } JKind;
typedef struct {
    JKind kind;
    FileRecord prior;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_HISTORY];
    int top;
} Journal;

typedef struct {
    int64_t size;
    char hash[9];
    int64_t count;
    int64_t reclaim;
    char keep[17];
} Group;

typedef struct {
    int64_t low;
    int64_t high;
    char name[33];
    char prefix[17];
    char hash[9];
    int has_name;
    int has_prefix;
    int has_hash;
    size_t limit;
} FilterSpec;

typedef struct {
    int64_t files, groups, duplicates, reclaim;
    int64_t mean, median, p90, outliers, rate;
} Stats;

const char *status_text(StatusCode status);
StatusCode lex_parse_line(char *line, Parsed *out);
StatusCode lex_parse_uint(const char *raw, int64_t lo, int64_t hi, int64_t *out);
const char *lex_get(const Parsed *parsed, const char *key);
StatusCode lex_require_only(const Parsed *parsed, const char *const *allowed, int count);

StatusCode dom_valid_id(const char *text);
StatusCode dom_valid_name(const char *text);
StatusCode dom_valid_path(const char *text);
StatusCode dom_valid_hash(const char *text);
StatusCode dom_create(const Parsed *parsed, FileRecord *out);
StatusCode dom_update(const FileRecord *current, const Parsed *parsed, FileRecord *out);
void dom_format_file(const FileRecord *record, bool with_size, char *out, size_t cap);
int dom_cmp_name(const void *left, const void *right);

void reg_init(Registry *reg);
FileRecord *reg_find(Registry *reg, const char *id);
StatusCode reg_add(Registry *reg, const FileRecord *record);
void reg_put(Registry *reg, const FileRecord *record);
bool reg_remove(Registry *reg, const char *id);
int reg_active(const Registry *reg, FileRecord **out);

void jrn_init(Journal *journal);
bool jrn_empty(const Journal *journal);
int jrn_size(const Journal *journal);
void jrn_push(Journal *journal, JKind kind, const FileRecord *prior);
int jrn_rollback(Journal *journal, Registry *reg, int steps);

StatusCode ops_index(const Parsed *parsed, Registry *reg, Journal *journal);
StatusCode ops_update(const Parsed *parsed, Registry *reg, Journal *journal);
StatusCode ops_remove(const Parsed *parsed, Registry *reg, Journal *journal);
StatusCode ops_rollback(const Parsed *parsed, Registry *reg, Journal *journal);

StatusCode srch_prepare_filter(const Parsed *parsed, FilterSpec *out);
int srch_filter(const Registry *reg, const FilterSpec *spec, FileRecord *out);
int srch_build_groups(const Registry *reg, Group *out);
void srch_totals(const Group *groups, int count, int64_t *duplicates, int64_t *reclaim);

StatusCode met_prepare_report(const Parsed *parsed, int *stats_mode, size_t *top);
Stats met_compute(const Registry *reg, const Group *groups, int count);
void met_render_groups(const Registry *reg, size_t top);
void met_render_stats(const Registry *reg);
void met_render_filter(const FileRecord *matches, int count, size_t limit);

#endif
