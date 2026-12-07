#ifndef CODESNIPPER_COMMON_H
#define CODESNIPPER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_KEY_MAX 32
#define LEX_VALUE_MAX 160
#define LEX_TOKEN_MAX 161
#define LEX_MAX_TOKENS 16
#define LEX_MAX_FIELDS 12

#define SNIPPET_CAP 2048
#define JOURNAL_CAP 4096
#define LANG_CAP 24
#define TITLE_CAP 65
#define TAGS_CAP 256
#define TAG_NAME_CAP 25
#define MAX_TAGS 8
#define MAX_LINES 1000000LL
#define MAX_ID 1000000000LL

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_SYNTAX,
    ST_BAD_LANG,
    ST_BAD_TAGS,
    ST_DUP_ID,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_BAD_CMD,
    ST_CAPACITY
} StatusCode;

const char *status_code(StatusCode status);

typedef struct {
    char key[LEX_KEY_MAX + 1];
    char value[LEX_VALUE_MAX + 1];
} Field;

typedef struct {
    Field items[LEX_MAX_FIELDS];
    int count;
} Fields;

typedef struct {
    char command[LEX_KEY_MAX + 1];
    Fields fields;
} ParsedLine;

typedef struct {
    int64_t id;
    char lang[LANG_CAP];
    char title[TITLE_CAP];
    char tags[TAGS_CAP];
    int64_t lines;
    int quality;
} Snippet;

typedef struct {
    Snippet items[SNIPPET_CAP];
    int count;
} Registry;

typedef struct {
    int64_t ident;
    bool existed;
    Snippet snippet;
} Snapshot;

typedef struct {
    Snapshot items[JOURNAL_CAP];
    int length;
} Journal;

typedef enum { SORT_QUALITY = 0, SORT_LINES, SORT_ID, SORT_TITLE } SortKind;

typedef struct {
    bool has_lang;
    char lang[LANG_CAP];
    bool has_tag;
    char tag[TAG_NAME_CAP];
    int64_t min_quality;
    int64_t max_lines;
    SortKind sort;
    bool descending;
    int64_t limit;
} FilterQuery;

char *lex_trim(char *text);
StatusCode lex_int(const char *text, int64_t minimum, int64_t maximum, int64_t *out);
StatusCode lex_parse(const char *line, ParsedLine *out);
const char *lex_get(const Fields *fields, const char *key);
bool lex_has(const Fields *fields, const char *key);
StatusCode lex_reject_unknown(const Fields *fields, const char *const allowed[], int count);
StatusCode lex_require(const Fields *fields, const char *const required[], int count);
StatusCode lex_must_int(const Fields *fields, const char *key, int64_t minimum,
                        int64_t maximum, int64_t *out);

StatusCode dom_validate_lang(const char *raw, char *out, size_t cap);
StatusCode dom_validate_title(const char *raw, char *out, size_t cap);
int dom_split_tags(const char *tags, char out[][TAG_NAME_CAP], int cap);
StatusCode dom_normalize_tags(const char *raw, char *out, size_t cap);
StatusCode dom_build(const Fields *fields, int64_t id, Snippet *out);
StatusCode dom_apply_update(const Snippet *old, const Fields *fields, Snippet *out);

void reg_init(Registry *registry);
int reg_find(const Registry *registry, int64_t id);
const Snippet *reg_get(const Registry *registry, int64_t id);
bool reg_contains(const Registry *registry, int64_t id);
StatusCode reg_insert(Registry *registry, const Snippet *snippet);
StatusCode reg_replace(Registry *registry, int index, const Snippet *snippet);
bool reg_remove(Registry *registry, int64_t id);
int reg_count(const Registry *registry);
int reg_lang_count(const Registry *registry);
int reg_tag_count(const Registry *registry);
void reg_restore(Registry *registry, int64_t id, bool existed, const Snippet *snippet);

void jrn_init(Journal *journal);
StatusCode jrn_record(Journal *journal, int64_t id, bool existed, const Snippet *snippet);
int jrn_length(const Journal *journal);
bool jrn_take(Journal *journal, int64_t steps, Snapshot *out, int *count);

StatusCode ops_register(Registry *registry, Journal *journal, const Fields *fields,
                        char *out, size_t cap);
StatusCode ops_update(Registry *registry, Journal *journal, const Fields *fields,
                      char *out, size_t cap);
StatusCode ops_remove(Registry *registry, Journal *journal, const Fields *fields,
                      char *out, size_t cap);
StatusCode ops_rollback(Registry *registry, Journal *journal, const Fields *fields,
                        char *out, size_t cap);

StatusCode srch_parse_filter(const Fields *fields, FilterQuery *query);
StatusCode srch_filter(const Registry *registry, const Fields *fields, Snippet *rows,
                       int capacity, int *total, int *shown);
StatusCode srch_leaderboard(const Registry *registry, const Fields *fields, Snippet *rows,
                            int capacity, int *total, int *shown);

int met_format_snippet(const Snippet *snippet, char *out, size_t cap);
int met_format_rank(int position, const Snippet *snippet, char *out, size_t cap);
int met_report(const Snippet *items, int count, const char *lang, char *out, size_t cap);

#endif
