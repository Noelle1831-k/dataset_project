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

#define MAX_LEVEL 5
#define MAX_STRUCTURES 40
#define MAX_TREATIES 32
#define MAX_TURNS 50
#define MAX_POP 999
#define MAX_ARMY 9999
#define RESOURCE_CAP 999999
#define JOURNAL_LIMIT 64
#define MAX_ARG_VALUE 1000000000
#define MAX_PAIRS 12
#define MAX_TOKEN 32

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
  int64_t gold;
  int64_t wood;
  int64_t stone;
} Cost;

typedef struct {
  int64_t sid;
  int kind;
  int64_t level;
} Structure;

typedef struct {
  char name[24];
  int stance;
} Treaty;

typedef struct {
  bool initialized;
  int64_t turn;
  int64_t gold;
  int64_t food;
  int64_t wood;
  int64_t stone;
  int64_t pop;
  int64_t army;
  int64_t next_id;
  int64_t wins;
  int64_t losses;
  int64_t famines;
  int nstruct;
  Structure structs[MAX_STRUCTURES];
  int ntreaty;
  Treaty treaties[MAX_TREATIES];
} Kingdom;

typedef struct {
  char key[MAX_TOKEN];
  char value[MAX_TOKEN];
} KeyValue;

typedef struct {
  char verb[MAX_TOKEN];
  KeyValue pairs[MAX_PAIRS];
  int npairs;
  char error[16];
} ParsedLine;

typedef struct {
  Kingdom snaps[JOURNAL_LIMIT];
  int count;
} Journal;

typedef struct {
  Kingdom realm;
  Journal journal;
} Engine;

typedef struct {
  int64_t matched;
  int64_t total_score;
  int64_t mean_level_x10;
  int64_t median_score;
  int64_t max_score;
} Summary;

typedef struct {
  Kingdom *realm;
} Registry;

extern const char *const TYPE_NAMES[5];
extern const int64_t COST_GOLD[5];
extern const int64_t COST_WOOD[5];
extern const int64_t COST_STONE[5];
extern const int64_t SCORE_PER_LEVEL[5];
extern const int64_t DEFENSE_PER_LEVEL[5];
extern const char *const STANCE_NAMES[3];

bool lex_is_blank(const char *line);
bool lex_decode_int(const char *raw, int64_t *out);
StatusCode lex_parse(const char *line, ParsedLine *out);
int lex_find(const ParsedLine *line, const char *key);
int lex_int_arg(const ParsedLine *line, const char *key, int64_t *out, const char **error);
int lex_opt_int_arg(const ParsedLine *line, const char *key, int64_t *out,
                    const char **error);
int lex_word_arg(const ParsedLine *line, const char *key, char *out, size_t cap,
                 const char **error);

int64_t dom_clamp(int64_t value, int64_t low, int64_t high);
Cost dom_build_cost(int kind);
Cost dom_upgrade_cost(int kind, int64_t level);
int64_t dom_faction_hash(const char *name);
int dom_type_index(const char *name);
bool dom_stance_index(const char *name, int *out);
const char *dom_kind_name(int kind);
const char *dom_stance_name(int stance);
int64_t dom_defense(const Kingdom *realm);
int64_t dom_score(const Kingdom *realm);
int64_t dom_ally_count(const Kingdom *realm);

void reg_init(Registry *reg, Kingdom *realm);
int64_t reg_count(const Registry *reg);
bool reg_full(const Registry *reg);
Structure *reg_add(Registry *reg, int kind);
Structure *reg_find(Registry *reg, int64_t sid);
int64_t reg_level_sum(const Registry *reg, int kind);
bool reg_affordable(const Registry *reg, Cost cost);
void reg_pay(Registry *reg, Cost cost);

void jrn_init(Journal *log);
void jrn_record(Journal *log, const Kingdom *realm);
int jrn_size(const Journal *log);
bool jrn_restore(Journal *log, int64_t steps, Kingdom *out);
void jrn_clear(Journal *log);

int srch_filter(const Structure *items, int count, int kind, int64_t minlevel,
                Structure *out);
void srch_sort(Structure *items, int count, const char *mode);
int srch_top_k(int count, int64_t limit);
bool srch_valid_sort(const char *mode);

void met_format_state(const Kingdom *realm, char *out, size_t cap);
Summary met_summarize(const Structure *items, int count);
void met_format_header(const Summary *summary, int shown, char *out, size_t cap);
void met_format_row(const Structure *item, char *out, size_t cap);

void ops_engine_init(Engine *engine);
StatusCode ops_handle_init(Engine *engine, const ParsedLine *line);
StatusCode ops_handle_build(Engine *engine, const ParsedLine *line);
StatusCode ops_handle_upgrade(Engine *engine, const ParsedLine *line);
StatusCode ops_handle_tick(Engine *engine, const ParsedLine *line);
StatusCode ops_handle_diplomacy(Engine *engine, const ParsedLine *line);
StatusCode ops_handle_march(Engine *engine, const ParsedLine *line);
StatusCode ops_handle_rollback(Engine *engine, const ParsedLine *line);
void ops_advance_one(Engine *engine);

#endif
