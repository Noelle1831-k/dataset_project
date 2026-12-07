#ifndef NOTEBOOKMIND_COMMON_H
#define NOTEBOOKMIND_COMMON_H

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

#define ID_MAX 16
#define LABEL_MAX 24
#define ID_BUF 17
#define LABEL_BUF 25
#define COLOR_BUF 8
#define KEY_BUF 64
#define VALUE_BUF 128
#define VERB_BUF 16
#define MAX_FIELDS 12
#define WEIGHT_MIN 0
#define WEIGHT_MAX 1000
#define ORDER_MIN 0
#define ORDER_MAX 999
#define LIMIT_MIN 1
#define LIMIT_MAX 64
#define BOARD_K_MAX 32
#define SNAPSHOT_DEPTH 96
#define NB_CAP 32
#define PAGE_CAP 128
#define IDEA_CAP 512
#define PAGE_IDEA_CAP 64
#define ALERT_THRESHOLD 2000
#define OUTLIER_BAND 150
#define OUT_LINES 80
#define OUT_LINE_LEN 256
#define FIND_LIMIT_DEFAULT 10
#define BOARD_WIDTH_DEFAULT 5

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char id[ID_BUF];
    char title[LABEL_BUF];
    char color[COLOR_BUF];
} Notebook;

typedef struct {
    char id[ID_BUF];
    char nb[ID_BUF];
    int64_t order;
    char title[LABEL_BUF];
} Page;

typedef struct {
    char id[ID_BUF];
    char page[ID_BUF];
    char tool[8];
    int64_t weight;
    char label[LABEL_BUF];
    char color[COLOR_BUF];
    int64_t seq;
} Idea;

typedef struct {
    char key[KEY_BUF];
    char value[VALUE_BUF];
} Field;

typedef struct {
    Field fields[MAX_FIELDS];
    int count;
} FieldMap;

typedef struct {
    char verb[VERB_BUF];
    Field fields[MAX_FIELDS];
    int nfields;
    bool syntactic;
} Line;

typedef struct {
    Notebook notebooks[NB_CAP];
    Page pages[PAGE_CAP];
    Idea ideas[IDEA_CAP];
    int nb_count;
    int page_count;
    int idea_count;
    int64_t seq;
} Registry;

typedef struct {
    Registry *states[SNAPSHOT_DEPTH];
    int count;
    int64_t total_records;
    int64_t total_rollbacks;
} Journal;

typedef struct {
    Registry reg;
    Journal jrn;
} Engine;

typedef struct {
    bool has_tool;
    bool has_weight;
    bool has_label;
    bool has_color;
    char tool[8];
    int64_t weight;
    char label[LABEL_BUF];
    char color[COLOR_BUF];
} IdeaUpdate;

typedef struct {
    int64_t count;
    int64_t sum;
    int64_t mean_bps;
    int64_t median;
    int64_t p90;
    int64_t spread;
    int64_t outliers;
} Rollup;

typedef struct {
    char page_id[ID_BUF];
    int64_t score;
    int count;
    int64_t order;
} PageScore;

typedef struct {
    char lines[OUT_LINES][OUT_LINE_LEN];
    int count;
    bool stop;
} Output;

void out_init(Output *out);
void out_push(Output *out, const char *format, ...);
void out_error(Output *out, const char *code, const char *detail);

Line lex_line(const char *text);
bool lex_gather(const Field *fields, int nfields, const char *const *allowed,
                int allowed_count, FieldMap *out);
const char *lex_get(const FieldMap *map, const char *key);
bool lex_has(const FieldMap *map, const char *key);
StatusCode lex_parse_i64(const char *text, int64_t *value);
bool lex_valid_id(const char *text);
bool lex_valid_label(const char *text);
bool lex_in_range(int64_t value, int64_t low, int64_t high);

bool dom_tool_valid(const char *tool);
bool dom_color_valid(const char *color);
void dom_build_notebook(Notebook *nb, const char *id, const char *title, const char *color);
void dom_build_page(Page *page, const char *id, const char *nb, int64_t order,
                    const char *title);
void dom_build_idea(Idea *idea, const char *id, const char *page, const char *tool,
                    int64_t weight, const char *label, const char *color);
bool dom_idea_invariant(const Idea *idea);
bool dom_page_invariant(const Page *page);
void dom_with_updates(const Idea *idea, const IdeaUpdate *changes, Idea *out);

void reg_init(Registry *reg);
const Notebook *reg_notebook(const Registry *reg, const char *id);
const Page *reg_page(const Registry *reg, const char *id);
const Idea *reg_idea(const Registry *reg, const char *id);
int reg_idea_index(const Registry *reg, const char *id);
int reg_page_index(const Registry *reg, const char *id);
int reg_notebook_index(const Registry *reg, const char *id);
int reg_capacity_left(const Registry *reg, const char *kind);
bool reg_add_notebook(Registry *reg, const Notebook *nb);
bool reg_add_page(Registry *reg, const Page *page);
bool reg_add_idea(Registry *reg, const Idea *idea);
bool reg_set_idea(Registry *reg, const Idea *idea);
int reg_pages_of(const Registry *reg, const char *nb, Page *out, int max);
int reg_page_ideas(const Registry *reg, const char *page, Idea *out, int max);
int reg_ideas_of(const Registry *reg, const char *nb, Idea *out, int max);
int reg_remove_idea(Registry *reg, const char *id);
int reg_remove_page(Registry *reg, const char *id);
int reg_remove_notebook(Registry *reg, const char *id);
void reg_clone(const Registry *source, Registry *target);

void jrn_init(Journal *jrn);
bool jrn_record(Journal *jrn, const char *verb, const Registry *reg);
int jrn_depth(const Journal *jrn);
bool jrn_rollback(Journal *jrn, Registry *restored, int steps);
void jrn_free(Journal *jrn);

void ops_handle(Engine *engine, const char *verb, const Field *fields, int nfields,
                Output *out);
void ops_cmd_notebook(Engine *engine, const Field *fields, int nfields, Output *out);
void ops_cmd_page(Engine *engine, const Field *fields, int nfields, Output *out);
void ops_cmd_idea(Engine *engine, const Field *fields, int nfields, Output *out);
void ops_cmd_update(Engine *engine, const Field *fields, int nfields, Output *out);
void ops_cmd_remove(Engine *engine, const Field *fields, int nfields, Output *out);
void ops_cmd_rollback(Engine *engine, const Field *fields, int nfields, Output *out);

int64_t met_percentile(const int64_t *values, int count, int num);
int64_t met_median(const int64_t *values, int count);
int64_t met_mean_bps(int64_t total, int64_t count);
Rollup met_rollup(const int64_t *values, int count);
void met_format_find(Output *out, const char *nb, int64_t total, int64_t matched,
                     const Idea *rows, int shown);
void met_format_board(Output *out, const char *nb, const PageScore *pages, int page_count,
                      const Rollup *summary, int64_t limit);

void srch_order_ideas(Idea *rows, int count, const char *sort_key, bool descending);
int srch_page_ladder(const Registry *reg, const char *nb, PageScore *rows, int max);
void srch_run_find(const Registry *reg, const Field *fields, int nfields, Output *out);
void srch_run_board(const Registry *reg, const Field *fields, int nfields, Output *out);

#endif
