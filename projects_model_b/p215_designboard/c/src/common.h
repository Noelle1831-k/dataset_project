#ifndef DESIGNBOARD_COMMON_H
#define DESIGNBOARD_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_CAP 17
#define KIND_CAP 10
#define STYLE_CAP 9
#define LABEL_CAP 9
#define NOTE_CAP 41
#define KEY_CAP 65
#define VALUE_CAP 65
#define CMD_CAP 17
#define MAX_PAIRS 16
#define IDX_SLOTS 4096
#define MAX_LINE_TEXT 2048
#define MAX_LEGAL_SCALE 40000
#define CANVAS_W 1000
#define CANVAS_H 1000

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_BAD_NUM,
    ST_SYNTAX,
    ST_UNKNOWN_CMD,
    ST_DUP_ID,
    ST_NOT_FOUND,
    ST_DUP_EDGE,
    ST_EMPTY,
    ST_INTERNAL
} StatusCode;

typedef struct {
    char id[ID_CAP];
    char kind[KIND_CAP];
    int x;
    int y;
    int w;
    int h;
    char style[STYLE_CAP];
    char note[NOTE_CAP];
} Element;

typedef struct {
    char from[ID_CAP];
    char to[ID_CAP];
    char label[LABEL_CAP];
} Edge;

typedef struct {
    int64_t rev;
    Element *items;
    int count;
    Edge *edges;
    int edge_count;
} Snapshot;

typedef struct {
    char key[KEY_CAP];
    char value[VALUE_CAP];
} Pair;

typedef struct {
    char cmd[CMD_CAP];
    Pair pairs[MAX_PAIRS];
    int pair_count;
} Command;

typedef struct {
    Element *items;
    int count;
    int cap;
    Edge *edges;
    int edge_count;
    int edge_cap;
    int64_t rev;
    int *slots;
} Registry;

typedef struct {
    Snapshot *entries;
    int depth;
    int cap;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} Engine;

typedef void (*LineSink)(const char *line, void *ctx);

extern const char *const KINDS[5];
extern const char *const STYLES[3];
extern const char *const LABELS[3];

const char *lex_status_name(StatusCode code);
StatusCode lex_tokenize(const char *line, Command *out);
bool lex_has(const Command *cmd, const char *key);
const char *lex_value(const Command *cmd, const char *key);
StatusCode lex_require(const Command *cmd, const char *key, const char **value);
StatusCode lex_int(const char *text, int64_t lo, int64_t hi, int64_t *out);
StatusCode lex_ints(const char *text, int count, int64_t *out);
StatusCode lex_id(const char *text, char out[ID_CAP]);
StatusCode lex_note(const char *text, char out[NOTE_CAP]);
StatusCode lex_enum(const char *text, const char *const *allowed, int count,
                    char *out, size_t cap);
StatusCode lex_reject_extra(const Command *cmd, const char *const *allowed, int count);

bool dom_fits(int x, int y, int w, int h);
int dom_clamp(int value, int lo, int hi);
int dom_area(const Element *element);
StatusCode dom_build(const char *id, const char *kind, int x, int y, int w, int h,
                     const char *style, const char *note, Element *out);
void dom_move(Element *element, int dx, int dy);
void dom_scale(Element *element, int scale_bp);
void dom_fields(const Element *element, char *buf, size_t cap);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
StatusCode reg_add(Registry *reg, const Element *element);
bool reg_has(Registry *reg, const char *id);
StatusCode reg_get(Registry *reg, const char *id, Element **out);
int reg_count(const Registry *reg);
int reg_edge_count(const Registry *reg);
StatusCode reg_link(Registry *reg, const char *source, const char *target,
                    const char *label);
int reg_outgoing(const Registry *reg, const char *id, Edge *out, int max);
StatusCode reg_snapshot(const Registry *reg, Snapshot *snap);
void reg_restore(Registry *reg, const Snapshot *snap);
void reg_totals(const Registry *reg, int *element_count, int *edge_count,
                int64_t *area);
void snap_free(Snapshot *snap);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_record(Journal *journal, const Snapshot *snap);
StatusCode jrn_rollback(Journal *journal, int count, Snapshot *base, int *undone);
void jrn_discard(Journal *journal, int count);
int jrn_depth(const Journal *journal);

void ops_init(Engine *engine);
void ops_free(Engine *engine);
StatusCode ops_execute(Engine *engine, const Command *args, LineSink sink, void *ctx);

StatusCode srch_filter(Registry *reg, const Command *args, LineSink sink, void *ctx);
StatusCode met_report(const Registry *reg, LineSink sink, void *ctx);

#endif
