#ifndef BRAWLER_COMMON_H
#define BRAWLER_COMMON_H
#include <ctype.h>
#include <inttypes.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FIGHTERS 32
#define MAX_ARGS 8
#define MAX_SNAPSHOTS 1600
#define ID_CAP 16
#define KEY_CAP 24
#define VALUE_CAP 64

typedef enum {
  ST_OK = 0,
  ST_BAD_ARG,
  ST_NOT_FOUND,
  ST_EXISTS,
  ST_NOT_READY,
  ST_STATE,
  ST_METER,
  ST_RANGE,
  ST_UNKNOWN_CMD
} StatusCode;

typedef struct {
  char key[KEY_CAP];
  char value[VALUE_CAP];
} Pair;

typedef struct {
  char command[24];
  Pair args[MAX_ARGS];
  int nargs;
} ParsedLine;

typedef struct {
  char id[ID_CAP];
  int64_t hp;
  int64_t max_hp;
  int64_t attack;
  int status;
  int guard;
  int64_t meter;
  int64_t score;
  int64_t kos;
} Fighter;

typedef struct {
  int rounds;
  int64_t maxhp;
  int combo;
} Config;

typedef struct {
  Config config;
  Fighter items[MAX_FIGHTERS];
  int count;
} Snapshot;

typedef struct {
  Snapshot snaps[MAX_SNAPSHOTS];
  int count;
} Journal;

typedef struct {
  Fighter items[MAX_FIGHTERS];
  int count;
} Registry;

typedef struct {
  Registry registry;
  Journal journal;
  Config config;
  int ready;
} Arena;

typedef struct {
  int count;
  int active;
  int ko;
  int64_t total_score;
  int64_t mean;
  int64_t median;
  int64_t max_score;
} Summary;

StatusCode lex_parse_line(const char *raw, ParsedLine *out, int *blank);
StatusCode lex_require_keys(const ParsedLine *line, const char *allowed[],
                            int nallowed, const char *required[], int nrequired);
StatusCode lex_read_int(const ParsedLine *line, const char *key, int64_t low,
                        int64_t high, int required, int64_t fallback,
                        int64_t *out);
StatusCode lex_read_text(const ParsedLine *line, const char *key, int required,
                         const char *fallback, char *out, size_t cap);
StatusCode lex_validate_id(const char *id);
int lex_has_key(const ParsedLine *line, const char *key);
const char *lex_status_name(StatusCode status);

Fighter dom_create_fighter(const char *id, int64_t hp, int64_t max_hp,
                           int64_t attack);
int dom_stance_divisor(Fighter *target);
void dom_apply_damage(Fighter *attacker, Fighter *target, int64_t damage);
int dom_valid_guard(const char *mode);
void dom_fighter_line(const Fighter *fighter, char *out, size_t cap);
const char *dom_status_name(int status);
const char *dom_guard_name(int guard);

void reg_reset(Registry *registry);
int reg_add(Registry *registry, const Fighter *fighter);
Fighter *reg_find(Registry *registry, const char *id);
int reg_all(Registry *registry, Fighter *out);
void reg_restore(Registry *registry, const Fighter *fighters, int count);

int jrn_reset(Journal *journal, const Snapshot *snapshot);
int jrn_commit(Journal *journal, const Snapshot *snapshot);
int jrn_undo(Journal *journal, int steps, Snapshot *restored);
int jrn_revision(const Journal *journal);

void ops_engine_init(Arena *arena);
StatusCode ops_execute(Arena *arena, const ParsedLine *line);

void met_compute(const Fighter *fighters, int count, Summary *summary);
void met_summary_line(const Fighter *fighters, int count, char *out, size_t cap);
StatusCode srch_report(Arena *arena, const ParsedLine *line);
#endif
