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

#define MAX_CONTACTS 320
#define MAX_JOURNAL 512
#define MAX_ARGS 8
#define MAX_LINE 1024
#define MAX_BASE 16

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_SYNTAX,
  ST_DUPLICATE, ST_UNKNOWN } StatusCode;
typedef struct { char key[24]; char val[64]; } Pair;
typedef struct { char cmd[16]; Pair args[MAX_ARGS]; int nargs; } Command;
typedef struct {
  int id; char sector; char type[8]; int64_t power, hp, max_hp, reward;
  char status[8];
} Alien;
typedef struct { Alien items[MAX_CONTACTS]; int count, next_id; } Registry;
typedef struct {
  char base[MAX_BASE + 1]; int difficulty, revision; int64_t score;
  bool initialized; Registry registry;
} State;
typedef struct { State frames[MAX_JOURNAL]; int count; } Journal;
typedef struct { State state; Journal journal; } Engine;
typedef struct {
  bool ok; Alien *alien; int64_t damage, gain, total; int revision; char error[80];
} OpsResult;
typedef struct {
  bool ok; int revision, active, total; int64_t score; char error[80];
} RollbackResult;
typedef struct {
  bool has_sector, has_type, has_status; char sector, type[8], status[8];
  int min_power, max_power, top;
} FilterSpec;
typedef struct { int matched, chosen_count; Alien *chosen[MAX_CONTACTS]; } ScanResult;

int lex_tokenize(char *line, Command *cmd, char *error);
int lex_check_keys(const Command *cmd, const char *const *allowed, int count, char *error);
int lex_parse_int(const char *raw, const char *key, int64_t low, int64_t high,
  int64_t *out, char *error);
const char *lex_find(const Command *cmd, const char *key);
int lex_require(const Command *cmd, const char *key, const char **out, char *error);
char dom_sector(const char *raw, bool *ok);
bool dom_valid_type(const char *type);
bool dom_valid_weapon(const char *weapon);
Alien dom_build(int id, char sector, const char *type, int64_t power, int difficulty);
int64_t dom_damage(const char *type, const char *weapon, int difficulty);
const char *dom_threat(int64_t total_power);
void reg_reset(Registry *reg);
Alien *reg_add(Registry *reg, char sector, const char *type, int64_t power, int difficulty);
Alien *reg_find(Registry *reg, int id);
int reg_active_count(Registry *reg);
int64_t reg_active_power(Registry *reg);
void reg_sector_counts(Registry *reg, int counts[26]);
void jrn_clear(Journal *journal);
int jrn_record(Journal *journal, const State *state);
int jrn_available(const Journal *journal);
int jrn_rollback(Journal *journal, int steps, State *restored);
void ops_initialize(Engine *engine, const char *base, int difficulty);
OpsResult ops_deploy(Engine *engine, char sector, const char *type, int64_t power);
OpsResult ops_strike(Engine *engine, int id, const char *weapon);
RollbackResult ops_rollback(Engine *engine, int steps);
void srch_top(Registry *reg, const FilterSpec *spec, ScanResult *result);
void met_report(State *state);

#endif
