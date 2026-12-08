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

#define MAX_TOKENS 12
#define MAX_TOKEN 64
#define KEY_CAP 32
#define VALUE_CAP 64
#define MAX_HEROES 128
#define MAX_HISTORY 512
#define DOM_CLASS_COUNT 3
#define DOM_STATUS_COUNT 3
#define DOM_ACTION_COUNT 4
#define DOM_SORT_COUNT 3
#define DOM_LIMIT_COUNT 5

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef enum { LIFE_ACTIVE = 0, LIFE_WOUNDED, LIFE_FALLEN } LifeStatus;

typedef struct {
    char items[MAX_TOKENS][MAX_TOKEN];
    int count;
} TokenList;

typedef struct {
    char keys[MAX_TOKENS][KEY_CAP];
    char values[MAX_TOKENS][VALUE_CAP];
    int count;
} PairMap;

typedef struct {
    char id[13];
    char cls[10];
    int64_t hp;
    int64_t max_hp;
    int64_t atk;
    int64_t def;
    int64_t gold;
    int64_t floor;
    int64_t turns;
    int64_t kills;
    int64_t score;
    LifeStatus status;
} Hero;

typedef struct {
    Hero items[MAX_HEROES];
    size_t len;
    int64_t registrations;
    int64_t actions;
    int64_t rollbacks;
} Registry;

typedef struct {
    char id[13];
    Hero *items;
    int len;
    int cap;
} JournalBucket;

typedef struct {
    JournalBucket buckets[MAX_HEROES];
    size_t count;
} Journal;

typedef struct {
    int64_t n;
    int64_t sum;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t mad;
    int64_t outliers;
    int64_t min;
    int64_t max;
} Stats;

typedef struct {
    const char *key;
    int64_t low;
    int64_t high;
} FieldLimit;

extern const char *const DOM_CLASSES[DOM_CLASS_COUNT];
extern const char *const DOM_STATUSES[DOM_STATUS_COUNT];
extern const char *const DOM_ACTIONS[DOM_ACTION_COUNT];
extern const char *const DOM_SORTS[DOM_SORT_COUNT];
extern const FieldLimit DOM_LIMITS[DOM_LIMIT_COUNT];

int lex_tokenize(const char *line, TokenList *tokens);
int lex_split_pair(const char *token, char *key, char *value);
int lex_unpack(const TokenList *tokens, int start, const char *const *allowed,
               int nallowed, const char *const *required, int nrequired,
               PairMap *pairs);
const char *lex_get(const PairMap *pairs, const char *key);
int lex_to_int(const char *text, int64_t low, int64_t high, int64_t *out);
void lex_normalized(const char *source, char *target, size_t cap);
int lex_command(const TokenList *tokens, const char *const *commands, int ncommands);

int dom_valid_id(const char *id);
LifeStatus dom_status_for(int64_t hp, int64_t max_hp);
const char *dom_status_name(LifeStatus status);
StatusCode dom_parse_status(const char *text, LifeStatus *status);
int64_t dom_score(const Hero *hero);
void dom_refresh(Hero *hero);
Hero dom_make(const char *id, const char *cls, int64_t hp, int64_t atk,
              int64_t def, int64_t gold, int64_t floor);

StatusCode reg_add(Registry *reg, const Hero *hero);
StatusCode reg_find(Registry *reg, const char *id, Hero **out);
StatusCode reg_replace(Registry *reg, const Hero *hero);
size_t reg_count(const Registry *reg);
void reg_ordered(const Registry *reg, Hero *out, size_t *count);
void reg_note_action(Registry *reg);
void reg_note_rollback(Registry *reg);

int jrn_record(Journal *journal, const Hero *hero);
StatusCode jrn_replay(Journal *journal, const char *id, int64_t steps, Hero *out);
void jrn_free(Journal *journal);

void ops_register(Registry *reg, Journal *journal, const PairMap *pairs,
                  const char *id, char *out, size_t cap);
void ops_act(Registry *reg, Journal *journal, const PairMap *pairs,
             const char *id, char *out, size_t cap);
void ops_rollback(Registry *reg, Journal *journal, const char *id,
                  int steps_ok, int64_t steps, char *out, size_t cap);

size_t srch_matching(const Hero *heroes, size_t n, const char *cls,
                     int use_status, LifeStatus status, int use_min,
                     int64_t min_score, int use_max, int64_t max_hp,
                     Hero *out);
size_t srch_leaderboard(const Hero *heroes, size_t n, int64_t top,
                        const char *field, Hero *out);

void met_calculate(const Hero *heroes, size_t n, Stats *stats);
void met_hero(const Hero *hero, char *out, size_t cap);
void met_rank(int64_t index, const Hero *hero, char *out, size_t cap);
void met_report(const Hero *hero, char *out, size_t cap);
void met_stats(const Stats *stats, char *out, size_t cap);

#endif
