#ifndef PALETTE_COMMON_H
#define PALETTE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_BAD_ID,
    ST_BAD_HEX,
    ST_BAD_WEIGHT,
    ST_BAD_BUCKET,
    ST_NOT_FOUND,
    ST_EXISTS,
    ST_CAPACITY,
    ST_SYNTAX,
    ST_UNKNOWN,
    ST_EMPTY,
    ST_INTERNAL
} StatusCode;

enum {
    MAX_PROJECTS = 32,
    MAX_COLORS = 64,
    MAX_PALETTE = 8,
    OUT_MAX_LINES = 2,
    OUT_LINE_MAX = 1400
};

#define MIN_WEIGHT 1LL
#define MAX_WEIGHT 1000LL

typedef struct {
    char hex[7];
    int64_t weight;
    int64_t r;
    int64_t g;
    int64_t b;
    int64_t lum;
    int64_t bucket;
    char complement[7];
} Color;

typedef struct {
    Color items[MAX_COLORS];
    int count;
} ColorList;

typedef struct {
    char id[17];
    ColorList colors;
} Project;

typedef struct {
    Project projects[MAX_PROJECTS];
    int count;
    size_t add_calls;
    size_t remove_calls;
} Registry;

typedef struct {
    char hex[7];
    int64_t weight;
} SnapshotPair;

typedef struct {
    SnapshotPair pairs[MAX_COLORS];
    int count;
} Snapshot;

typedef struct {
    Snapshot *items;
    size_t len;
    size_t cap;
} History;

typedef struct {
    char ids[MAX_PROJECTS][17];
    History histories[MAX_PROJECTS];
    int count;
    size_t pushes;
} JournalLog;

typedef struct {
    int64_t count;
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t dominant;
} Summary;

typedef struct {
    bool ok;
    char command[16];
    char args[3][32];
    int argc;
    StatusCode error;
} ParsedCommand;

typedef struct {
    char lines[OUT_MAX_LINES][OUT_LINE_MAX];
    int count;
} Output;

typedef struct {
    Registry registry;
    JournalLog journal;
} OperationEngine;

bool lex_tokenize(const char *line, char tokens[][32], int *count);
bool lex_decode_project(const char *token, char *out);
bool lex_decode_hex(const char *token, char *out);
bool lex_decode_uint(const char *token, int64_t low, int64_t high,
                     int64_t *out);
bool lex_decode_bucket(const char *token, int64_t *out);
void lex_parse(const char *line, ParsedCommand *out);
const char *lex_status_code(StatusCode status);

bool dom_build_color(const char *hex, int64_t weight, Color *out);
bool dom_weight_in_range(int64_t weight);
void dom_color_label(const Color *color, char *buffer, size_t cap);
void dom_color_triplet(const Color *color, char *buffer, size_t cap);

void reg_init(Registry *reg);
Project *reg_find_project(Registry *reg, const char *project_id);
const Project *reg_find_project_const(const Registry *reg, const char *project_id);
bool reg_create(Registry *reg, const char *project_id);
bool reg_add(Registry *reg, const char *project_id, const Color *color);
Color *reg_find_color(Project *project, const char *hex);
bool reg_update(Registry *reg, const char *project_id, const char *hex,
                int64_t weight);
bool reg_remove(Registry *reg, const char *project_id, const char *hex);
void reg_snapshot(const Project *project, Snapshot *out);
int reg_restore(Registry *reg, const char *project_id, const Snapshot *snapshot);
int reg_project_count(const Registry *reg);
bool reg_at_capacity(const Registry *reg);
size_t reg_total_swatches(const Registry *reg);

void jrn_init(JournalLog *journal);
History *jrn_find(JournalLog *journal, const char *project_id);
void jrn_ensure(JournalLog *journal, const char *project_id);
int jrn_push(JournalLog *journal, const char *project_id,
             const Snapshot *snapshot);
int jrn_depth(const JournalLog *journal, const char *project_id);
int jrn_rewind(JournalLog *journal, const char *project_id, int64_t steps,
               Snapshot *target, int *remaining);
void jrn_free(JournalLog *journal);

void srch_filter(const ColorList *list, int64_t minimum, int64_t bucket,
                 ColorList *out);
void srch_top(const ColorList *list, int64_t count, ColorList *out);

Summary met_rollup(const ColorList *list);
void met_render_palette(const char *project_id, const ColorList *selected,
                        char *buffer, size_t cap);
void met_render_metrics(const Summary *summary, char *buffer, size_t cap);

void ops_init(OperationEngine *engine);
void ops_execute(OperationEngine *engine, const char *command,
                 char args[][32], int argc, Output *out);

#endif
