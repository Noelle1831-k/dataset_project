#ifndef BATTLEZONE_COMMON_H
#define BATTLEZONE_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TOKENS 16
#define MAX_ARGS 8
#define MAX_TANKS 64
#define JOURNAL_CAP 4096

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char id[33];
    char kind[8];
    int64_t x, y, hp, max_hp, power, speed;
    bool alive;
    int64_t kills, shots, score;
} Tank;

typedef struct {
    Tank tanks[MAX_TANKS];
    int count;
    int64_t size, turn;
    bool ready;
} ArenaState;

typedef struct {
    ArenaState *frames;
    int depth;
    int capacity;
} Journal;

typedef struct {
    ArenaState arena;
    Journal journal;
} Engine;

typedef struct {
    const char *keys[MAX_ARGS];
    const char *values[MAX_ARGS];
    int count;
} LexArgs;

int lex_split(char *line, char **tokens, int capacity);
int lex_decode(char **tokens, int count, const char *const *allowed, int allowed_count,
               const char *const *required, int required_count, LexArgs *out, const char **error);
int lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
int lex_parse_ident(const char *text, char *out, size_t capacity);
int lex_parse_kind(const char *text, char *out, size_t capacity);
int lex_parse_bool(const char *text, bool *out);
const char *lex_arg(const LexArgs *args, const char *key);

int dom_build(const char *id, const char *kind, int64_t x, int64_t y, Tank *out);
void dom_render(const Tank *tank, char *line, size_t capacity);
int dom_invariant(const Tank *tank, int64_t size);

void reg_reset(ArenaState *state, int64_t size);
void reg_add(ArenaState *state, const Tank *tank);
Tank *reg_get(ArenaState *state, const char *id);
const Tank *reg_get_const(const ArenaState *state, const char *id);
void reg_snapshot(ArenaState *out, const ArenaState *state);
void reg_restore(ArenaState *state, const ArenaState *snapshot);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_clear(Journal *journal);
void jrn_record(Journal *journal, const ArenaState *state);
int jrn_rewind(Journal *journal, int64_t steps, ArenaState *out);

void ops_init(Engine *engine);
void ops_execute(Engine *engine, const char *command, char **tokens, int count);

void srch_filter(const ArenaState *state, const char *kind, bool has_kind,
                 bool alive_only, const Tank **rows, int *count);
void srch_rank(const ArenaState *state, int64_t top, const Tank **rows, int *count);
int64_t srch_range(const Tank *left, const Tank *right);

void met_summary(const ArenaState *state);
void met_ranking(const Tank *const *rows, int count);

#endif
