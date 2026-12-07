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

#define ID_LIMIT 16
#define MAX_FRAMES 100
#define MAX_ARGS 8
#define MAX_VISIBLE_RANKS 50
#define MAX_LINES 64
#define LINE_CAP 320
#define JOURNAL_CAP 64

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_SYNTAX,
    ST_RANGE,
    ST_LAYOUT_NOT_FOUND,
    ST_FRAME_NOT_FOUND,
    ST_DUPLICATE,
    ST_BOUNDS,
    ST_ZORDER,
    ST_EXISTS,
    ST_EMPTY,
    ST_STOP
} StatusCode;

typedef enum {
    LEX_OK = 0,
    LEX_ARGS,
    LEX_RANGE
} LexCode;

typedef struct {
    int64_t low;
    int64_t high;
} Range;

typedef struct {
    char photo[ID_LIMIT + 1];
    int x;
    int y;
    int w;
    int h;
    int border;
    int zorder;
} Frame;

typedef struct {
    Frame items[MAX_FRAMES];
    int count;
} FrameTable;

typedef struct {
    char ident[ID_LIMIT + 1];
    int width;
    int height;
    FrameTable frames;
} Layout;

typedef struct {
    char lines[MAX_LINES][LINE_CAP];
    int count;
} StrList;

typedef struct {
    char verb[24];
    char *args[MAX_ARGS];
    int argc;
} Token;

typedef struct {
    Layout **items;
    int count;
    int cap;
    int mutations;
    int created;
} Registry;

typedef struct {
    char kind[12];
    FrameTable frames;
} Snapshot;

typedef struct {
    char ident[ID_LIMIT + 1];
    Snapshot *stack;
    int depth;
} JournalEntry;

typedef struct {
    JournalEntry *items;
    int count;
    int cap;
} Journal;

typedef struct {
    Registry reg;
    Journal log;
} Engine;

/* lexer.c */
int lex_split(char *line, Token *tok);
LexCode lex_decode_int(const char *token, int64_t *out);
LexCode lex_decode_id(const char *token, char *out);
LexCode lex_decode_uint(const char *token, int64_t low, int64_t high, int64_t *out);
LexCode lex_decode_operands(char **args, int argc, int id_count,
                            char (*ids)[ID_LIMIT + 1], int64_t *nums,
                            const Range *ranges, int range_count);
const char *lex_code_name(LexCode code);

/* domain.c */
Frame dom_frame(const char *photo, int x, int y, int w, int h, int border, int zorder);
void dom_layout_init(Layout *layout, const char *ident, int width, int height);
int64_t dom_area(const Frame *frame);
int64_t dom_ring_px(const Frame *frame);
void dom_center(const Frame *frame, int *cx, int *cy);
int dom_fits(const Layout *layout, int x, int y, int w, int h);
int dom_zorder_used(const Layout *layout, int zorder, const char *skip);
int dom_first_free_zorder(const Layout *layout);
void dom_snapshot(const Layout *layout, FrameTable *out);

/* registry.c */
void reg_init(Registry *reg);
void reg_free(Registry *reg);
Layout *reg_create(Registry *reg, const char *ident, int width, int height);
Layout *reg_get(Registry *reg, const char *ident);
Frame *reg_find(Layout *layout, const char *photo);
int reg_has(const Layout *layout, const char *photo);
void reg_put(Layout *layout, const Frame *frame);
int reg_drop(Layout *layout, const char *photo);
int reg_count(const Layout *layout);
int reg_total(const Registry *reg);
void reg_touch(Registry *reg);

/* journal.c */
void jrn_init(Journal *log);
void jrn_free(Journal *log);
JournalEntry *jrn_entry(Journal *log, const char *ident);
int jrn_record(Journal *log, const char *ident, const char *kind, const FrameTable *frames);
int jrn_undo(Journal *log, const char *ident, Snapshot *out);
int jrn_depth(Journal *log, const char *ident);
void jrn_forget(Journal *log, const char *ident);

/* search.c */
int srch_rank_less(const Frame *left, const Frame *right);
int srch_rank(const Frame *frames, int count, int limit, const Frame **out);
int srch_count_bordered(const Frame *frames, int count);
const Frame *srch_largest(const Frame *frames, int count);

/* metrics.c */
void sl_clear(StrList *list);
int sl_push(StrList *list, const char *text);
typedef struct {
    int frames;
    int64_t total;
    int64_t used;
    int64_t canvas;
    int64_t coverage;
    int64_t mean;
    int64_t median;
    int64_t border_px;
    int small;
    int large;
} Metrics;

void met_evaluate(const Layout *layout, Metrics *out);
void met_format_frame(const char *layout_id, const Frame *frame, char *buf, size_t cap);
void met_format_fit(const Layout *layout, char *buf, size_t cap);
void met_format_rank(int index, const Frame *frame, char *buf, size_t cap);
void met_format_report(const Layout *layout, int bordered, const Frame *hero,
                       char *buf, size_t cap);

/* ops.c */
void ops_init(Engine *eng);
void ops_free(Engine *eng);
StatusCode ops_handle(Engine *eng, Token *tok, StrList *out);
const char *ops_status_name(StatusCode code);

/* main.c */
int cli_run(FILE *in, FILE *out);

#endif /* COMMON_H */
