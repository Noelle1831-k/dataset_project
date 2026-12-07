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

#define MAX_DIM 64
#define MAX_ID 9999
#define MAX_TOP 64
#define MAX_BLOCKS 256
#define MAX_LINKS 512
#define MAX_HISTORY 256
#define MAX_LINE 1024
#define MAX_TOKENS 16
#define MAX_TOKEN 64

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    int id;
    int color;
    int row;
    int col;
} Block;

typedef struct {
    int a;
    int b;
    int color;
} Link;

typedef struct {
    int width;
    int height;
    int nblocks;
    int nlinks;
    Block blocks[MAX_BLOCKS];
    Link links[MAX_LINKS];
} Registry;

typedef struct {
    Registry snaps[MAX_HISTORY];
    char actions[MAX_HISTORY][16];
    int count;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} Engine;

typedef struct {
    int blocks;
    int links;
    int groups;
    int complete;
    int64_t score;
} EvalData;

typedef struct {
    int blocks;
    int links;
    int degree_sum;
    int mean_bp;
    int median;
    int maximum;
    int colors;
    int groups;
    int outliers;
} StatsData;

typedef struct {
    const char *color;
    int links;
    int64_t score;
} RankRow;

int lex_split(char *line, char **tokens, int cap);
bool lex_int(const char *token, int64_t lo, int64_t hi, int64_t *out);
bool lex_pos(const char *token, int *out);
bool lex_id(const char *token, int *out);
void lex_upper(char *out, const char *in, size_t cap);

int dom_parse_color(const char *token);
const char *dom_color_name(int code);
Block dom_make_block(int id, int color, int row, int col);
Link dom_make_link(int first, int second, int color);
int dom_adjacent(const Block *first, const Block *second);
int dom_in_bounds(int row, int col, int width, int height);
int dom_block_cmp(const void *left, const void *right);
int dom_link_cmp(const void *left, const void *right);

void reg_reset(Registry *reg, int width, int height);
Block *reg_find(Registry *reg, int id);
Block *reg_find_const(const Registry *reg, int id);
int reg_index(const Registry *reg, int id);
int reg_occupied(const Registry *reg, int row, int col);
int reg_has_link(const Registry *reg, int a, int b);
void reg_add_block(Registry *reg, Block block);
void reg_add_link(Registry *reg, Link link);
void reg_color_counts(const Registry *reg, int counts[4]);
int reg_components(const Registry *reg, int colors[], int sizes[], int cap);
void reg_degrees(const Registry *reg, int values[], int *count);

void jrn_clear(Journal *journal);
void jrn_record(Journal *journal, const char *action, const Registry *reg);
int jrn_undo(Journal *journal, Registry *reg, char *action, size_t cap);
int jrn_size(const Journal *journal);

void ops_init(Engine *engine, char **tokens, int count, char *out, size_t cap);
void ops_place(Engine *engine, char **tokens, int count, char *out, size_t cap);
void ops_link(Engine *engine, char **tokens, int count, char *out, size_t cap);
void ops_undo(Engine *engine, char **tokens, int count, char *out, size_t cap);

int srch_blocks(const Registry *reg, int color, Block out[], int cap);
int srch_links(const Registry *reg, Link out[], int cap);
int srch_leaderboard(const Registry *reg, int limit, RankRow out[], int cap);

EvalData met_eval(const Registry *reg);
StatsData met_rollup(const Registry *reg);
void met_render_eval(const EvalData *data, char *out, size_t cap);
void met_render_stats(const StatsData *data, char *out, size_t cap);

#endif
