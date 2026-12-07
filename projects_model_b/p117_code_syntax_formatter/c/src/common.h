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

#define MAX_DOCS 256
#define MAX_HISTORY 64
#define MAX_ID 16
#define MAX_CODE 160
#define MAX_PARAMS 8
#define MAX_TOKEN 320
#define MAX_LINES 200
#define MAX_RENDER 1200
#define MAX_CMD 32

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_EXISTS,
    ST_RANGE,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char ident[MAX_ID + 1];
    char lang[5];
    int indent;
    char code[MAX_CODE + 1];
    int revision;
    char status[10];
    int score;
    int lines;
    int depth;
    char grade[8];
} Document;

typedef struct {
    char key[24];
    char value[MAX_TOKEN];
} Param;

typedef struct {
    Param items[MAX_PARAMS];
    int count;
} Params;

typedef struct {
    Document docs[MAX_DOCS];
    int count;
    int language_counts[4];
} Registry;

typedef struct {
    Document items[MAX_HISTORY];
    int count;
} History;

typedef struct {
    char ids[MAX_DOCS][MAX_ID + 1];
    History slots[MAX_DOCS];
    int count;
} Journal;

typedef struct {
    char lines[MAX_LINES][MAX_RENDER];
    int count;
    int depth;
    int score;
} FormatResult;

typedef struct {
    int count;
    int mean;
    int median;
    int maximum;
    int high;
} GradeStats;

typedef struct {
    Registry registry;
    Journal journal;
} OperationEngine;

StatusCode lex_parse_line(const char *line, char command[MAX_CMD], Params *params);
bool lex_has(const Params *params, const char *key);
StatusCode lex_require(const Params *params, const char *const allowed[],
                       const char *const required[]);
StatusCode lex_get_int(const Params *params, const char *key, int minimum,
                       int maximum, int *value);
StatusCode lex_get_id(const Params *params, const char *key, char out[MAX_ID + 1]);
StatusCode lex_get_lang(const Params *params, const char *key, char out[5]);
StatusCode lex_get_code(const Params *params, const char *key, char out[MAX_CODE + 1]);
StatusCode lex_steps(const Params *params, const char *key, int *steps);

int dom_lang_index(const char *lang);
void dom_clone(const Document *source, Document *target);
const char *dom_classify(int score);
StatusCode dom_build(const char *ident, const char *lang, int indent,
                     const char *code, Document *out);
StatusCode dom_update(const Document *current, const char *new_code,
                      const int *new_indent, Document *out);

void reg_init(Registry *registry);
StatusCode reg_add(Registry *registry, const Document *document);
StatusCode reg_put(Registry *registry, const Document *document);
Document *reg_find(Registry *registry, const char *ident);
StatusCode reg_remove(Registry *registry, const char *ident, Document *out);
int reg_size(const Registry *registry);
int reg_snapshot(const Registry *registry, Document *out, int capacity);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const Document *document);
StatusCode jrn_rewind(Journal *journal, const char *ident, int steps, Document *out);
void jrn_forget(Journal *journal, const char *ident);
int jrn_depth(const Journal *journal, const char *ident);

int srch_select(const Document *docs, int count, const char *lang,
                const char *grade, Document *out, int capacity);
void srch_rank(Document *docs, int count);
int srch_top(Document *docs, int count, int limit);

void met_normalize(const char *text, char *out, size_t capacity);
StatusCode met_format(const char *code, int indent_width, FormatResult *result);
void met_summarize(const Document *docs, int count, GradeStats *stats);
void met_render_format(const Document *document, const FormatResult *result);
void met_render_leaderboard(const Document *docs, int count, const GradeStats *stats);

void ops_init(OperationEngine *engine);
StatusCode ops_register(OperationEngine *engine, const char *ident, const char *lang,
                        int indent, const char *code, Document *out);
StatusCode ops_update(OperationEngine *engine, const char *ident,
                      const char *code, const int *indent, Document *out);
StatusCode ops_format(OperationEngine *engine, const char *ident,
                      Document *out, FormatResult *result);
StatusCode ops_remove(OperationEngine *engine, const char *ident, Document *out);
StatusCode ops_rollback(OperationEngine *engine, const char *ident,
                        int steps, Document *out);
StatusCode ops_leaderboard(OperationEngine *engine, int limit, const char *lang,
                           const char *grade);

#endif
