#ifndef NUMBER_CONNECT_COMMON_H
#define NUMBER_CONNECT_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define NC_MAX_TILES 4096
#define NC_MAX_PATHS 4096
#define NC_MAX_TOKENS 8
#define NC_JOURNAL_DEPTH 512
#define ERR_SYNTAX "ERR SYNTAX"
#define ERR_RANGE "ERR RANGE"
#define ERR_NOT_FOUND "ERR NOENT"
#define ERR_DUP "ERR DUP"
#define ERR_FULL "ERR FULL"
#define ERR_CHAIN "ERR CHAIN"
#define ERR_USED "ERR USED"
#define ERR_SELF "ERR SELF"
#define ERR_EMPTY "ERR EMPTY"
#define ERR_STATE "ERR STATE"

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_DUP, ST_FULL,
    ST_CHAIN, ST_USED, ST_SELF, ST_EMPTY, ST_STATE
} StatusCode;

typedef enum { ARG_CAP, ARG_ID, ARG_NUM, ARG_POS, ARG_UNDO, ARG_K, ARG_MINLEN } ArgKind;

typedef struct {
    int64_t tid, num, x, y, path;
} Tile;

typedef struct {
    int64_t head, count, cap, gap, score;
    Tile *tiles;
} Path;

typedef struct {
    int64_t tid, num, x, y, path;
} TileRow;

typedef struct {
    int64_t head, gap, score, count;
    int64_t *ids;
} PathRow;

typedef struct {
    int64_t cap, links, tile_count, path_count;
    TileRow *tiles;
    PathRow *paths;
} Snapshot;

typedef struct {
    int64_t cap, tile_count, path_count, links;
    Tile tiles[NC_MAX_TILES];
    Path paths[NC_MAX_PATHS];
} Registry;

typedef struct {
    Snapshot frames[NC_JOURNAL_DEPTH];
    int64_t count;
} Journal;

typedef struct {
    Registry reg;
    Journal journal;
} OperationEngine;

int lex_split(char *line, char **tokens, int max_count);
bool lex_parse_i64(const char *token, int64_t *out);
bool lex_in_bounds(int64_t value, ArgKind kind);
bool lex_decode(char **tokens, int token_count, const ArgKind *kinds, int kind_count,
                int64_t *out);
bool lex_arity(int token_count, int want);
void lex_command(const char *word, char *out, size_t out_size);

int64_t dom_score(int64_t length, int64_t gap);
bool dom_chain_ok(int64_t prev_num, int64_t next_num);
void dom_path_init(Path *path, int64_t head, const Tile *first);
bool dom_path_push(Path *path, const Tile *tile);
void dom_path_release(Path *path);
int dom_compare(const Path *left, const Path *right);

void reg_init(Registry *reg, int64_t cap);
void reg_reset(Registry *reg, int64_t cap);
void reg_release(Registry *reg);
Tile *reg_find(Registry *reg, int64_t tid);
bool reg_is_full(const Registry *reg);
bool reg_insert(Registry *reg, const Tile *tile);
Path *reg_path_of(Registry *reg, const Tile *tile);
void reg_snapshot(Registry *reg, Snapshot *out);
void reg_restore(Registry *reg, const Snapshot *snap);

void jrn_clear(Journal *journal);
int64_t jrn_size(const Journal *journal);
void jrn_record(Journal *journal, Snapshot *snap);
bool jrn_replay(Journal *journal, int64_t count, Snapshot *out);
void snap_free(Snapshot *snap);

StatusCode ops_init(OperationEngine *eng, int64_t cap);
StatusCode ops_add(OperationEngine *eng, int64_t tid, int64_t num, int64_t x, int64_t y);
StatusCode ops_link(OperationEngine *eng, int64_t tid, int64_t nid);
StatusCode ops_undo(OperationEngine *eng, int64_t count);
StatusCode ops_inspect(OperationEngine *eng, int64_t tid);

int64_t srch_select(Registry *reg, int64_t lo, int64_t hi, int64_t min_len,
                    Path **rows, int64_t max_rows);
int64_t srch_top(Registry *reg, int64_t k, Path **rows, int64_t max_rows);

void met_print_stats(const Registry *reg);
void met_print_rows(Path *const *rows, int64_t count);

#endif
