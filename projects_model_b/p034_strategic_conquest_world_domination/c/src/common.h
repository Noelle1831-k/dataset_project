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

#define MAX_TERRITORIES 12
#define MAX_ARGS 8
#define MAX_KEY 24
#define MAX_VAL 64
#define MAX_LINE 400
#define MAX_VERB 24
#define MAX_JOURNAL 64
#define OUT_CAP 1024

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char key[MAX_KEY];
    char val[MAX_VAL];
} Arg;

typedef struct {
    char verb[MAX_VERB];
    Arg items[MAX_ARGS];
    int nargs;
} Command;

typedef struct {
    char tid[8];
    char name[24];
    char terrain[16];
    char owner[16];
    int64_t troops;
    int64_t fort;
    int64_t resource;
} Territory;

typedef struct {
    Territory items[MAX_TERRITORIES];
    int count;
} Registry;

typedef struct {
    Registry registry;
    char faction[24];
    int64_t gold;
    int64_t turn;
    bool initialized;
} GameState;

typedef struct {
    char label[16];
    GameState state;
} Snapshot;

typedef struct {
    Snapshot items[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    StatusCode status;
    char code[32];
    char lines[8][OUT_CAP];
    int nlines;
} OpResult;

StatusCode lex_parse(const char *raw, Command *cmd, char *code, size_t code_cap);
void lex_upper(const char *raw, char *out, size_t cap);
const char *lex_get(const Command *cmd, const char *key);
bool lex_has(const Command *cmd, const char *key);
bool lex_int(const Command *cmd, const char *key, int64_t low, int64_t high,
             int64_t *out, char *code, size_t code_cap);
bool lex_token(const Command *cmd, const char *key, const char *const *allowed,
               int nallowed, char *out, size_t out_cap, char *code,
               size_t code_cap);
const char *lex_id(const Command *cmd, const char *key, char *out, size_t out_cap,
                   char *code, size_t code_cap);

void dom_build_world(Registry *reg);
int64_t dom_terrain_def(const char *terrain);
int64_t dom_capacity(const Territory *territory);
int64_t dom_power(const Territory *territory);
bool dom_valid(const Territory *territory);

void reg_clear(Registry *reg);
void reg_add(Registry *reg, const Territory *territory);
Territory *reg_find(Registry *reg, const char *tid);
const Territory *reg_find_const(const Registry *reg, const char *tid);
int reg_sorted(const Registry *reg, const Territory *out[]);
int reg_owned_count(const Registry *reg);
int64_t reg_total_troops(const Registry *reg);
int64_t reg_income(const Registry *reg);

void jrn_init(Journal *journal);
void jrn_push(Journal *journal, const char *label, const GameState *state);
bool jrn_rollback(Journal *journal, int64_t steps, GameState *out);

void op_set_ok(OpResult *out, const char *line);
void op_set_err(OpResult *out, const char *code);
void ops_init(GameState *state, Journal *journal, const Command *cmd, OpResult *out);
void ops_recruit(GameState *state, Journal *journal, const Command *cmd, OpResult *out);
void ops_fortify(GameState *state, Journal *journal, const Command *cmd, OpResult *out);
void ops_march(GameState *state, Journal *journal, const Command *cmd, OpResult *out);
void ops_tick(GameState *state, Journal *journal, const Command *cmd, OpResult *out);
void ops_rollback(GameState *state, Journal *journal, const Command *cmd, OpResult *out);
void ops_inspect(GameState *state, Journal *journal, const Command *cmd, OpResult *out);

void srch_filter(const Registry *registry, const Command *cmd, OpResult *out);
void srch_leaderboard(const Registry *registry, const Command *cmd, OpResult *out);

int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_dominance_bp(int64_t owned, int64_t total);
void met_render_territory(const Territory *territory, char *buf, size_t cap);
void met_render_report(const GameState *state, char *buf, size_t cap);

#endif
