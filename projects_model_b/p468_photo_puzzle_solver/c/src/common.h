#ifndef PUZZLE_COMMON_H
#define PUZZLE_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_PIECES 512
#define MAX_HISTORY 1024
#define MAX_ARGS 8
#define NAME_LEN 16
#define LINE_LEN 512
#define OUT_LEN 512

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_DUP, ST_OCCUPIED, ST_RANGE, ST_SYNTAX, ST_SOLVED } StatusCode;

typedef struct {
    char id[NAME_LEN + 1];
    char cat[NAME_LEN + 1];
    int target_slot;
    int target_rot;
    int slot;
    int rot;
    int hints;
    int moves;
    int turns;
} Piece;

typedef struct {
    char key[NAME_LEN + 1];
    char value[64];
} Arg;

typedef struct {
    char cmd[NAME_LEN + 1];
    int argc;
    Arg args[MAX_ARGS];
    int error;
    StatusCode status;
} Parsed;

typedef struct {
    Piece pieces[MAX_PIECES];
    int count;
} Registry;

typedef struct {
    Piece *items;
    int count;
} Snapshot;

typedef struct {
    Snapshot snaps[MAX_HISTORY];
    int depth;
} Journal;

typedef struct {
    char cat[NAME_LEN + 1];
    int pieces;
    int solved;
    int score;
} Row;

int lex_parse(const char *line, Parsed *parsed);
int lex_int(const char *raw, int low, int high, int *out);
int lex_name(const char *raw);
int lex_exact(const Parsed *parsed, const char *const *keys, int count);
const char *lex_get(const Parsed *parsed, const char *key);

void dom_make_piece(Piece *piece, const char *id, const char *cat, int target_slot, int target_rot);
int dom_fit(const Piece *piece);
int dom_score(const Piece *piece);
const char *dom_state(const Piece *piece);

Piece *reg_find(Registry *registry, const char *id);
Piece *reg_occupant(Registry *registry, int slot);
int reg_add(Registry *registry, const Piece *piece);
void reg_place(Piece *piece, int slot, int rot);
int reg_size(const Registry *registry);

int jrn_record(Journal *journal, const Registry *registry);
int jrn_can_rollback(const Journal *journal, int count);
int jrn_rollback(Journal *journal, Registry *registry, int count);

int ops_handle(const Parsed *parsed, Registry *registry, Journal *journal, char *out, size_t cap);
int srch_state_allowed(const char *value);
int srch_matches(const Piece *piece, const char *wanted);
int srch_filter(const Registry *registry, const char *cat, const char *state, Piece **out, int max);
int srch_leaderboard(const Registry *registry, int limit, Row *rows, int max);
void met_piece_line(const Piece *piece, char *out, size_t cap);
void met_rank_line(int index, const Row *row, char *out, size_t cap);
void met_summary(const Registry *registry, char *out, size_t cap);

#endif
