#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_PIECES 2500
#define SLOT_COUNT 2500
#define ID_LIMIT 10000
#define MAX_ARGS 16
#define ARG_KEY_MAX 32
#define ARG_VALUE_MAX 64

typedef enum {
    ST_OK = 0, ST_SYNTAX, ST_UNKNOWN_CMD, ST_MISSING_ARG, ST_BAD_ARG,
    ST_DUPLICATE_ID, ST_SLOT_TAKEN, ST_UNKNOWN_ID, ST_ALREADY_PLACED,
    ST_NOT_PLACED, ST_NO_HISTORY, ST_ARG_RANGE
} StatusCode;

typedef struct {
    char key[ARG_KEY_MAX];
    char value[ARG_VALUE_MAX];
} Arg;

typedef struct {
    char name[ARG_KEY_MAX];
    Arg args[MAX_ARGS];
    int argc;
} Command;

typedef struct {
    int64_t id;
    int64_t row;
    int64_t col;
    int64_t edges[4];
    int64_t rot;
    bool placed;
    int64_t fit;
} Piece;

typedef struct {
    Piece pieces[MAX_PIECES];
    Piece *by_id[ID_LIMIT];
    Piece *by_slot[SLOT_COUNT];
    int count;
    int placed_count;
} Registry;

typedef struct {
    int64_t id;
    int64_t rot;
    bool placed;
    int64_t fit;
} JournalEntry;

typedef struct {
    JournalEntry entries[256];
    int length;
} Journal;

typedef struct {
    StatusCode status;
    char kind[16];
    int64_t id;
    int64_t row;
    int64_t col;
    int64_t rot;
    int64_t fit;
    int64_t grade;
    int64_t applied;
    int64_t remaining;
} OpsResult;

typedef struct {
    bool has_row;
    bool has_col;
    bool has_minfit;
    int64_t row;
    int64_t col;
    int64_t minfit;
    const char *state;
    const char *sort;
    const char *order;
    int64_t limit;
} FilterSpec;

typedef struct {
    int64_t pieces;
    int64_t placed;
    int64_t idle;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t best;
    int64_t best_id;
    int64_t perfect;
} Aggregate;

bool lex_tokenize(const char *line, Command *out);
const char *lex_get(const Command *cmd, const char *key);
bool lex_has(const Command *cmd, const char *key);
bool lex_parse_i64(const char *text, int64_t lo, int64_t hi, int64_t *out);
StatusCode lex_arg_int(const Command *cmd, const char *key, int64_t lo, int64_t hi, int64_t *out);
StatusCode lex_arg_int_default(const Command *cmd, const char *key, int64_t lo, int64_t hi,
                               int64_t fallback, int64_t *out);
StatusCode lex_arg_choice(const Command *cmd, const char *key, const char **allowed, int count,
                          const char **out);
StatusCode lex_arg_choice_default(const Command *cmd, const char *key, const char **allowed, int count,
                                  const char *fallback, const char **out);
StatusCode lex_arg_edges(const Command *cmd, const char *key, int64_t edges[4]);
bool lex_stray_key(const Command *cmd, const char **allowed, int count);
const char *lex_status_name(StatusCode status);

void dom_build_piece(Piece *piece, int64_t id, int64_t row, int64_t col, const int64_t edges[4]);
int64_t dom_edge_on(const Piece *piece, int side);
void dom_neighbour_slot(int64_t row, int64_t col, int side, int64_t *next_row, int64_t *next_col,
                        bool *inside);
int dom_opposite(int side);
int64_t dom_evaluate_fit(const Piece *piece, const Registry *reg);
int64_t dom_grade(int64_t fit);

void reg_reset(Registry *reg);
StatusCode reg_add(Registry *reg, const Piece *piece);
Piece *reg_get(Registry *reg, int64_t id);
Piece *reg_at(Registry *reg, int64_t row, int64_t col);
void reg_mark(Registry *reg, Piece *piece, bool flag);
void reg_recount(Registry *reg);
void reg_counters(const Registry *reg, int64_t *pieces, int64_t *placed, int64_t *idle);

void jrn_reset(Journal *journal);
void jrn_record(Journal *journal, const Piece *piece);
int jrn_size(const Journal *journal);
int jrn_undo(Journal *journal, Registry *reg, int64_t count);

StatusCode ops_register(Registry *reg, const Command *cmd, OpsResult *result);
StatusCode ops_place(Registry *reg, Journal *journal, const Command *cmd, OpsResult *result);
StatusCode ops_rotate(Registry *reg, Journal *journal, const Command *cmd, OpsResult *result);
StatusCode ops_remove(Registry *reg, Journal *journal, const Command *cmd, OpsResult *result);
StatusCode ops_rollback(Registry *reg, Journal *journal, const Command *cmd, OpsResult *result);

StatusCode srch_parse(const Command *cmd, FilterSpec *spec);
int srch_filter(Registry *reg, const FilterSpec *spec, Piece **out, int capacity);

int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int percent);
void met_aggregate(const Registry *reg, Aggregate *agg);
void met_render_register(const OpsResult *result, char *buf, size_t cap);
void met_render_status(const OpsResult *result, char *buf, size_t cap);
void met_render_remove(const OpsResult *result, char *buf, size_t cap);
void met_render_rollback(const OpsResult *result, char *buf, size_t cap);
void met_print_filter(Piece **pieces, int count);
void met_print_report(const Aggregate *agg);
void met_render_error(StatusCode status, char *buf, size_t cap);
