#ifndef MYSTIC_COMMON_H
#define MYSTIC_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define GRID_SIZE 10
#define MAX_HEROES 200
#define JOURNAL_CAP 512
#define LINE_LIMIT 4096
#define ID_LIMIT 24
#define PARAM_MAX 8
#define PARAM_VALUE 40
#define OUT_LINE 192

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_RANGE,
    ST_SYNTAX,
    ST_DUP_ID,
    ST_NO_HERO,
    ST_HERO_FALLEN,
    ST_WALL,
    ST_INSUFFICIENT,
    ST_NO_HISTORY
} StatusCode;

typedef struct {
    char id[ID_LIMIT + 1];
    int64_t hp;
    int64_t power;
    int64_t armor;
    int64_t cell;
    int64_t kills;
    int64_t score;
    int64_t moves;
    int fallen;
} Hero;

typedef struct {
    char key[16];
    char value[PARAM_VALUE];
    size_t raw_len;
    int digits_only;
} Param;

typedef struct {
    char verb[16];
    Param params[PARAM_MAX];
    int count;
} Command;

typedef struct {
    char op[16];
    int count;
    Hero heroes[MAX_HEROES];
} Frame;

typedef struct {
    Hero heroes[MAX_HEROES];
    int count;
} Registry;

typedef struct {
    Frame *frames;
    size_t start;
    size_t count;
} Journal;

typedef struct {
    int64_t count;
    int64_t avg;
    int64_t median;
    int64_t max_score;
} Stats;

StatusCode lex_tokenize(const char *line, Command *cmd);
const Param *lex_get(const Command *cmd, const char *key);
StatusCode lex_require(const Command *cmd, const char *const *keys, int nkeys);
StatusCode lex_reject_extra(const Command *cmd, const char *const *keys, int nkeys);
StatusCode lex_parse_uint(const Param *param, int64_t low, int64_t high, int64_t *value);
StatusCode lex_parse_id(const Param *param, char *out, size_t cap);
bool lex_known_verb(const char *verb);
const char *lex_code(StatusCode status);

void dom_make_hero(Hero *hero, const char *id, int64_t hp, int64_t power, int64_t armor, int64_t cell);
bool dom_kind_mult(const char *name, int64_t *mult_bp);
const char *dom_status_name(int fallen);

int reg_find(const Registry *reg, const char *id);
Hero *reg_at(Registry *reg, int index);
bool reg_has(const Registry *reg, const char *id);
bool reg_add(Registry *reg, const Hero *hero);
void reg_copy_all(const Registry *reg, Hero *out);
void reg_restore(Registry *reg, const Frame *frame);

bool jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_record(Journal *journal, const char *op, const Registry *reg);
bool jrn_rewind(Journal *journal, size_t steps, Registry *reg);

StatusCode ops_register(Registry *reg, Journal *journal, const Command *cmd, char *out, size_t cap);
StatusCode ops_move(Registry *reg, Journal *journal, const Command *cmd, char *out, size_t cap);
StatusCode ops_engage(Registry *reg, Journal *journal, const Command *cmd, char *out, size_t cap);
StatusCode ops_upgrade(Registry *reg, Journal *journal, const Command *cmd, char *out, size_t cap);

bool srch_matches(const Hero *hero, const char *kind, int64_t min_score);
int srch_order(const Hero *src, int n, Hero *out);
int srch_filter(const Hero *src, int n, const char *kind, int64_t min_score, Hero *out);
int srch_top_k(const Hero *src, int n, size_t limit, Hero *out);

void met_summarize(const Hero *heroes, int n, Stats *stats);
void met_summary_line(const Stats *stats, char *out, size_t cap);
void met_hero_line(const Hero *hero, char *out, size_t cap);
void met_rank_line(size_t index, const Hero *hero, char *out, size_t cap);

#endif
