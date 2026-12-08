#ifndef SNIPPET_COMMON_H
#define SNIPPET_COMMON_H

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

#define MAX_RECORDS 512
#define MAX_ID_LEN 16
#define MAX_TITLE 80
#define MAX_BODY 80
#define MAX_DESC 120
#define MAX_TAGS 8
#define MAX_TAG_LEN 12
#define MAX_ARGS 10
#define MAX_VALUE 256
#define MAX_LINE 2048
#define JOURNAL_LIMIT 256
#define MAX_OUT_LINES 128
#define OUT_LINE_LEN 512

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_EXISTS,
    ST_FULL
} StatusCode;

typedef struct {
    char id[MAX_ID_LEN + 1];
    char title[MAX_TITLE + 1];
    char body[MAX_BODY + 1];
    char desc[MAX_DESC + 1];
    char tags[MAX_TAGS][MAX_TAG_LEN + 1];
    int tag_count;
    int rev;
    int64_t seq;
    int64_t score;
} Snippet;

typedef struct {
    char command[32];
    int argc;
    char keys[MAX_ARGS][24];
    char values[MAX_ARGS][MAX_VALUE];
} ParsedLine;

typedef struct {
    int count;
    Snippet items[MAX_RECORDS];
    int64_t last_seq;
} Registry;

typedef enum {
    JK_REGISTER = 0,
    JK_UPDATE,
    JK_REMOVE
} JournalKind;

typedef struct {
    JournalKind kind;
    Snippet old;
} JournalEntry;

typedef struct {
    JournalEntry entries[JOURNAL_LIMIT];
    int count;
} Journal;

typedef struct {
    int count;
    char lines[MAX_OUT_LINES][OUT_LINE_LEN];
} Output;

const char *lex_status_text(StatusCode status);
StatusCode lex_parse_line(const char *line, ParsedLine *out);
const char *lex_value(const ParsedLine *line, const char *key);
bool lex_has(const ParsedLine *line, const char *key);
StatusCode lex_require(const ParsedLine *line, const char *const *required,
                       int required_count, const char *const *optional,
                       int optional_count);
StatusCode lex_parse_int(const ParsedLine *line, const char *key,
                         int64_t fallback, int64_t low, int64_t high,
                         int64_t *out);
void out_add(Output *out, const char *format, ...);

StatusCode dom_validate_id(const char *value);
StatusCode dom_normalize_tags(const char *raw, char tags[][MAX_TAG_LEN + 1],
                              int *tag_count);
int64_t dom_score(const char *title, const char *body, const char *desc,
                  int tag_count);
StatusCode dom_build_snippet(const char *id, const char *title, const char *body,
                             const char *desc,
                             const char tags[][MAX_TAG_LEN + 1], int tag_count,
                             int64_t seq, Snippet *out);
void dom_tags_text(const Snippet *item, char *out);

void reg_init(Registry *registry);
int64_t reg_next_seq(Registry *registry);
int reg_find(const Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, const Snippet *item);
StatusCode reg_replace(Registry *registry, const Snippet *item);
StatusCode reg_remove(Registry *registry, const char *id, Snippet *old);
StatusCode reg_restore(Registry *registry, const Snippet *item);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, JournalKind kind, const Snippet *old);
StatusCode jrn_rollback(Journal *journal, Registry *registry, int steps,
                        int *applied);

StatusCode ops_register(Registry *registry, Journal *journal,
                        const ParsedLine *line, Output *out);
StatusCode ops_update(Registry *registry, Journal *journal,
                      const ParsedLine *line, Output *out);
StatusCode ops_remove(Registry *registry, Journal *journal,
                      const ParsedLine *line, Output *out);
StatusCode ops_rollback(Registry *registry, Journal *journal,
                        const ParsedLine *line, Output *out);
StatusCode ops_inspect(Registry *registry, const ParsedLine *line, Output *out);

StatusCode srch_run(const Registry *registry, const ParsedLine *line, Output *out);
StatusCode met_report(const Registry *registry, const ParsedLine *line,
                      Output *out);

#endif
