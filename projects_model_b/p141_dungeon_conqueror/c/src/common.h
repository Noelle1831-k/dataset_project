#ifndef DUNGEON_COMMON_H
#define DUNGEON_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define DOM_MAX_HEROES 32
#define DOM_MAX_DEPTH 40
#define DOM_MAX_SNAPSHOTS 64
#define DOM_HP_FLOOR 1
#define LEX_MAX_TOKENS 24
#define LEX_TOKEN_LEN 96
#define OUT_MAX_LINES 40
#define OUT_LINE_LEN 160

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_LIMIT,
    ST_STATE,
    ST_SYNTAX,
    ST_EMPTY
} StatusCode;

typedef struct {
    char key[24];
    char value[80];
} Pair;

typedef struct {
    char items[LEX_MAX_TOKENS][LEX_TOKEN_LEN];
    int n;
} Tokens;

typedef struct {
    int64_t hid;
    char name[20];
    char klass[10];
    int64_t hp;
    int64_t maxhp;
    int64_t gold;
    int64_t depth;
    int64_t score;
} Hero;

typedef struct {
    Hero rows[DOM_MAX_HEROES];
    int n;
    int64_t next_id;
    int64_t depth;
} Frame;

typedef struct {
    Hero heroes[DOM_MAX_HEROES];
    int n;
    int64_t next_id;
    int64_t depth;
} Registry;

typedef struct {
    int64_t seqs[DOM_MAX_SNAPSHOTS];
    Frame frames[DOM_MAX_SNAPSHOTS];
    int n;
    int64_t seq;
} Journal;

typedef struct {
    StatusCode status;
    char lines[OUT_MAX_LINES][OUT_LINE_LEN];
    int n;
} Outcome;

typedef struct {
    Registry reg;
    Journal jrn;
    bool started;
} Engine;

/* lexer.c */
int lex_tokenize(const char *line, Tokens *tokens);
StatusCode lex_parse_pairs(const Tokens *args, Pair *pairs, int *np);
StatusCode lex_int(const char *raw, int64_t *out);
StatusCode lex_enum(const char *raw, char *out, size_t cap);
bool lex_in_range(int64_t value, int64_t low, int64_t high);
const char *lex_lookup(const Pair *pairs, int np, const char *key);
bool lex_keys_allowed(const Pair *pairs, int np, const char *const *allowed, int na);
bool lex_keys_required(const Pair *pairs, int np, const char *const *required, int nr);
void lex_num(int64_t value, char *buf, size_t cap);

/* domain.c */
bool dom_is_class(const char *klass);
int64_t dom_base_hp(const char *klass);
int64_t dom_base_attack(const char *klass);
Hero dom_build_hero(int64_t hid, const char *name, const char *klass);
int64_t dom_monster_power(int64_t depth, int64_t hid);
int64_t dom_attack_value(const Hero *hero, int64_t power);
int64_t dom_clamp_hp(int64_t hp);
void dom_hero_line(const Hero *hero, char *buf, size_t cap);
void dom_match_line(const Hero *hero, char *buf, size_t cap);

/* registry.c */
void reg_init(Registry *reg, int64_t depth);
Hero *reg_add(Registry *reg, const char *name, const char *klass);
Hero *reg_get(Registry *reg, int64_t hid);
bool reg_remove(Registry *reg, int64_t hid);
int reg_count(const Registry *reg);
int64_t reg_total_gold(const Registry *reg);
bool reg_is_full(const Registry *reg);
void reg_export(const Registry *reg, Frame *frame);
void reg_load(Registry *reg, const Frame *frame);

/* journal.c */
void jrn_init(Journal *jrn, const Frame *frame);
int64_t jrn_bump(Journal *jrn, const Frame *frame);
Frame *jrn_find(Journal *jrn, int64_t target);
int jrn_size(const Journal *jrn);

/* ops.c */
void ops_init(Engine *engine);
Outcome ops_apply(Engine *engine, const char *verb, const Pair *pairs, int np);

/* search.c */
void srch_filter(Registry *reg, const Pair *pairs, int np, Outcome *out);
void srch_board(Registry *reg, const Pair *pairs, int np, Outcome *out);

/* metrics.c */
void met_state(Registry *reg, int64_t seq, Outcome *out);
void met_count(Registry *reg, int64_t seq, Outcome *out);
void met_stats(Registry *reg, Outcome *out);

#endif
