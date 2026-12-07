#ifndef NINJA_COMMON_H
#define NINJA_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_LINE 512
#define MAX_NINJAS 64
#define MAX_DUELS 32
#define JOURNAL_LIMIT 100
#define FATIGUE_TICK 12
#define HEAVY_HIT 150
#define LOW_HP_PCT 20
#define TOKEN_MAX 24
#define TOKEN_LEN 96
#define PAIR_MAX 32
#define KEY_LEN 24
#define VALUE_LEN 96
#define OUT_MAX 66
#define OUT_LEN 256
#define ID_LEN 17
#define NAME_LEN 16

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef enum { STYLE_BLADE = 0, STYLE_SHURIKEN, STYLE_CHAIN, STYLE_COUNT } StyleId;

typedef enum { STATUS_READY = 0, STATUS_DUELING, STATUS_DEFEATED, STATUS_COUNT } NinjaStatus;

typedef enum { MOVE_STRIKE = 0, MOVE_GUARD, MOVE_FEINT, MOVE_SHURIKEN, MOVE_COUNT } MoveId;

typedef struct {
    char id[ID_LEN];
    int64_t max_hp;
    int64_t hp;
    int64_t atk;
    int64_t dfn;
    int64_t spd;
    StyleId style;
    NinjaStatus status;
    int64_t guard;
    int64_t wins;
} Ninja;

typedef struct {
    char a[ID_LEN];
    char b[ID_LEN];
    int64_t tick;
} Duel;

typedef struct {
    Ninja ninjas[MAX_NINJAS];
    int ninja_count;
    Duel duels[MAX_DUELS];
    int duel_count;
} Registry;

typedef struct {
    char label[NAME_LEN];
    Ninja ninjas[MAX_NINJAS];
    int ninja_count;
    Duel duels[MAX_DUELS];
    int duel_count;
} JournalFrame;

typedef struct {
    JournalFrame frames[JOURNAL_LIMIT];
    int count;
} Journal;

typedef struct {
    char item[TOKEN_MAX][TOKEN_LEN];
    int count;
} TokenList;

typedef struct {
    char key[KEY_LEN];
    char value[VALUE_LEN];
} Pair;

typedef struct {
    Pair items[PAIR_MAX];
    int count;
} Pairs;

typedef struct {
    char line[OUT_MAX][OUT_LEN];
    int count;
} OutLines;

void out_reset(OutLines *out);
char *out_next(OutLines *out);
void out_add(OutLines *out, const char *text);

const char *lex_split(const char *line, TokenList *tokens);
const char *lex_parse_pairs(const TokenList *tokens, Pairs *pairs);
const char *lex_require(const Pairs *pairs, const char *const *allowed, int allowed_count,
                        const char *const *required, int required_count);
const char *lex_int(const char *text, int64_t low, int64_t high, int64_t *out);
const char *lex_id(const char *text, char *out);
const char *lex_value(const Pairs *pairs, const char *key);

const char *dom_style_name(StyleId style);
const char *dom_status_name(NinjaStatus status);
int dom_style_from_name(const char *text);
int dom_status_from_name(const char *text);
int dom_move_from_name(const char *text);
int64_t dom_pct_hp(const Ninja *ninja);
int64_t dom_score(const Ninja *ninja);
bool dom_style_beats(StyleId attacker, StyleId defender);
bool dom_valid_ninja(const Ninja *ninja);

bool reg_add(Registry *registry, const Ninja *ninja);
Ninja *reg_get(Registry *registry, const char *id);
int reg_all(const Registry *registry, const Ninja **slots, int capacity);
Duel *reg_find_duel(Registry *registry, const char *id);
void reg_close_duel(Registry *registry, const char *id);
void reg_clone(const Registry *registry, Ninja *ninjas, int *ninja_count, Duel *duels, int *duel_count);
void reg_restore(Registry *registry, const Ninja *ninjas, int ninja_count, const Duel *duels, int duel_count);

void jrn_push(Journal *journal, const char *label, const Registry *registry);
const char *jrn_rollback(Registry *registry, Journal *journal, int64_t count, int64_t *depth);

int64_t ops_damage(const Ninja *actor, const Ninja *target, MoveId move, int64_t tick);
const char *ops_register(Registry *registry, Journal *journal, const Pairs *pairs, OutLines *out);
const char *ops_duel(Registry *registry, Journal *journal, const Pairs *pairs, OutLines *out);
const char *ops_act(Registry *registry, Journal *journal, const Pairs *pairs, OutLines *out);
const char *ops_rollback(Registry *registry, Journal *journal, const Pairs *pairs, OutLines *out);

const char *srch_filter(const Registry *registry, const Pairs *pairs, OutLines *out);
const char *srch_board(const Registry *registry, const Pairs *pairs, OutLines *out);

const char *met_report(const Registry *registry, const Pairs *pairs, OutLines *out);

#endif
