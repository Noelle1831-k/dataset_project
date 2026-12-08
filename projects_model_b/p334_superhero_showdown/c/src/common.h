#ifndef SHOWDOWN_COMMON_H
#define SHOWDOWN_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_MAX_LEN 24
#define INT_DIGITS_MAX 12
#define MAX_TOKEN_LEN 64
#define MAX_TOKENS 16
#define MAX_FIELDS 16
#define MAX_LINE_LEN 512
#define MAX_INPUT_LEN 4096
#define MAX_HEROES 64
#define MAX_VILLAINS 32
#define JOURNAL_CAP 4096
#define CRIT_COMBO 5
#define ARMOR_BPS_MAX 9000
#define POWER_MIN 1
#define POWER_MAX 999
#define AGILITY_MIN 1
#define AGILITY_MAX 999
#define ENERGY_MIN 0
#define ENERGY_MAX 100000
#define COMBO_MIN 1
#define COMBO_MAX 20
#define HP_MIN 1
#define HP_MAX 100000
#define THREAT_MIN 1
#define THREAT_MAX 10
#define TOPK_MIN 1
#define TOPK_MAX 64
#define DAMAGE_MIN 0
#define DAMAGE_MAX 1000000000

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
  char key[ID_MAX_LEN + 1];
  char value[MAX_TOKEN_LEN];
} Field;

typedef struct {
  Field items[MAX_FIELDS];
  int count;
} Fields;

typedef struct {
  char hid[ID_MAX_LEN + 1];
  char name[ID_MAX_LEN + 1];
  int64_t power;
  int64_t agility;
  int64_t energy;
  int64_t energy_max;
  int64_t strikes;
  int64_t total_damage;
} Hero;

typedef struct {
  char vid[ID_MAX_LEN + 1];
  int64_t hp;
  int64_t hp_max;
  int64_t armor;
  int64_t threat;
  int64_t strikes;
  int64_t total_damage;
} Villain;

typedef struct {
  Hero heroes[MAX_HEROES];
  Villain villains[MAX_VILLAINS];
  int hero_count;
  int villain_count;
} Registry;

typedef struct {
  char hid[ID_MAX_LEN + 1];
  char vid[ID_MAX_LEN + 1];
  int64_t energy_before;
  int64_t hp_before;
  int64_t damage;
} StrikeRecord;

typedef struct {
  StrikeRecord records[JOURNAL_CAP];
  int64_t damages[JOURNAL_CAP];
  int count;
} Journal;

typedef struct {
  int64_t count;
  int64_t total;
  int64_t mean;
  int64_t median;
  int64_t p90;
  int64_t max_value;
} Stats;

int lex_tokenize(const char *line, char tokens[][MAX_TOKEN_LEN], int max_tokens);
bool lex_valid_id(const char *text);
bool lex_decode_kv(char tokens[][MAX_TOKEN_LEN], int count, Fields *fields, const char **err);
bool lex_require_field(const Fields *fields, const char *key, const char **value);
bool lex_decode_range(const char *text, int64_t low, int64_t high, int64_t *value, const char **err);
bool lex_reject_unknown(const Fields *fields, const char *const *allowed, int allowed_count);

Hero dom_make_hero(const char *hid, const char *name, int64_t power, int64_t agility, int64_t energy);
Villain dom_make_villain(const char *vid, int64_t hp, int64_t armor, int64_t threat);
bool dom_hero_invariant(const Hero *hero);
bool dom_villain_invariant(const Villain *villain);
bool dom_villain_defeated(const Villain *villain);
int64_t dom_combo_cost(int64_t combo);
int64_t dom_raw_power(int64_t power, int64_t agility, int64_t combo);
int64_t dom_armor_reduce(int64_t raw, int64_t armor);
int64_t dom_crit_scale(int64_t effective, int64_t combo);
int64_t dom_strike_damage(int64_t power, int64_t agility, int64_t combo, int64_t armor, int64_t hp);

void reg_init(Registry *registry);
void reg_add_hero(Registry *registry, const Hero *hero);
void reg_add_villain(Registry *registry, const Villain *villain);
Hero *reg_find_hero(Registry *registry, const char *hid);
Villain *reg_find_villain(Registry *registry, const char *vid);
int reg_hero_count(const Registry *registry);
int reg_villain_count(const Registry *registry);
int reg_defeated_count(const Registry *registry);

void ops_roster(Registry *registry, const Fields *fields);
void ops_summon(Registry *registry, const Fields *fields);
void ops_strike(Registry *registry, Journal *journal, const Fields *fields);
void ops_rollback(Registry *registry, Journal *journal, const Fields *fields);
bool ops_field_int(const Fields *fields, const char *key, int64_t low, int64_t high,
                   int64_t *value, const char **err);

bool jrn_full(const Journal *journal);
int64_t jrn_size(const Journal *journal);
bool jrn_record(Journal *journal, const char *hid, const char *vid,
                int64_t energy_before, int64_t hp_before, int64_t damage);
int64_t jrn_rollback(Journal *journal, Registry *registry, int64_t count);

int srch_top_heroes(Registry *registry, int64_t limit, int64_t min_damage,
                    Hero *out[], int capacity);

Stats met_summarize(const int64_t *damages, int count);
void met_render_report(const Registry *registry, const Journal *journal, char *out, size_t cap);
void met_render_villain(const Villain *villain, char *out, size_t cap);
int met_render_leaderboard(Hero *const *heroes, int count, char lines[][MAX_LINE_LEN], int capacity);

#endif
