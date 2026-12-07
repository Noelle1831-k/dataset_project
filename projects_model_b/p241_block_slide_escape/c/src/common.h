#ifndef ENGINE_COMMON_H
#define ENGINE_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MIN_SIZE 3
#define MAX_SIZE 25
#define MAX_BLOCKS 120
#define MAX_UNDO 10
#define MAX_RADIUS 50
#define MAX_TOP 20
#define INT_LIMIT 2147483647
#define MAX_TOKENS 16
#define MAX_TOKEN_LEN 64
#define MAX_KV 8
#define JRN_MAX 1024

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct { int row; int col; } Pos;
typedef struct {
    int width;
    int height;
    Pos start;
    Pos exit_pos;
    Pos player;
    char status[12];
    int moves;
    int pushes;
    int undos;
    int shifts;
} Board;

typedef struct {
    int next_id;
    int count;
    int ids[MAX_BLOCKS];
    Pos positions[MAX_BLOCKS];
} RegSnap;

typedef struct {
    int next_id;
    int count;
    int ids[MAX_BLOCKS];
    Pos positions[MAX_BLOCKS];
} Registry;

typedef struct {
    char kind[12];
    int score;
    Board board;
    RegSnap reg;
} JournalEntry;

typedef struct {
    JournalEntry entries[JRN_MAX];
    int count;
} Journal;

typedef struct {
    int ready;
    Board board;
    Registry registry;
    Journal journal;
} Engine;

typedef struct { int count; char items[MAX_TOKENS][MAX_TOKEN_LEN]; } Tokens;
typedef struct {
    int count;
    char keys[MAX_KV][16];
    char values[MAX_KV][MAX_TOKEN_LEN];
} KV;
typedef struct { int row; int col; int shifted; } MoveInfo;
typedef struct { int id; int row; int col; int distance; } BlockView;
typedef struct { int mean; int median; int p90; int max; int outliers; } Stats;

StatusCode lex_parse_int(const char *text, long long lo, long long hi, long long *out);
StatusCode lex_parse_pair(const char *text, long long lo, long long hi, Pos *out);
int lex_tokenize(const char *line, Tokens *tokens);
int lex_parse_kv(const Tokens *tokens, const char *const *allowed, int allowed_count,
                 const char *const *required, int required_count, KV *out);
const char *kv_get(const KV *table, const char *key);

void dom_init(Board *board, int width, int height, Pos start, Pos exit_pos);
void dom_clone(const Board *src, Board *dst);
int dom_in_bounds(const Board *board, int row, int col);
int dom_direction(const char *text, Pos *delta);
void dom_snap(Board *board);
int dom_distance(const Board *board);
const char *dom_validate(const Board *board, int row, int col);

void reg_reset(Registry *reg);
int reg_add(Registry *reg, int row, int col);
int reg_at(const Registry *reg, int row, int col);
int reg_count(const Registry *reg);
void reg_move_chain(Registry *reg, const int *ids, int n, int dr, int dc);
void reg_snapshot(const Registry *reg, RegSnap *snap);
void reg_restore(Registry *reg, const RegSnap *snap);

void jrn_reset(Journal *journal);
void jrn_record(Journal *journal, const char *kind, int score, const Board *board,
                const Registry *reg);
int jrn_total(const Journal *journal);
int jrn_values(const Journal *journal, int *out, int cap);
int jrn_rewind(Journal *journal, int count, JournalEntry *out);

void ops_reset(Engine *engine);
const char *ops_init(Engine *engine, int width, int height, Pos start, Pos exit_pos);
const char *ops_place(Engine *engine, int row, int col, int *block_id);
const char *ops_move(Engine *engine, const char *direction, MoveInfo *info);
const char *ops_undo(Engine *engine, int count, int *actual);

const char *srch_cell_kind(const Board *board, const Registry *reg, int row, int col);
int srch_sorted(const Registry *reg, BlockView *out, int cap);
int srch_near(const Registry *reg, int row, int col, int radius, int limit,
              BlockView *out, int cap);
int srch_top(const Registry *reg, const char *key, int limit, BlockView *out, int cap);

void met_stats(const int *values, int n, Stats *out);
int met_score(const Board *board, const Journal *journal);
const char *met_grade(int score);
void met_state_header(const Board *board, int blocks, char *out, size_t cap);
void met_print_report(const Board *board, const Journal *journal, int blocks);
#endif
