#ifndef TEAMRECRUITER_COMMON_H
#define TEAMRECRUITER_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <errno.h>

#define TR_MIN_AGE 16
#define TR_MAX_AGE 40
#define TR_MIN_RATING 1
#define TR_MAX_RATING 99
#define TR_MAX_FEE 1000000
#define TR_MAX_BUDGET 100000000
#define TR_MAX_SLOTS 50
#define TR_MAX_STEPS 1000
#define TR_MAX_PLAYERS 50
#define TR_ROLE_ANY "ANY"

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char id[33];
    char name[33];
    char role[8];
    int64_t age;
    int64_t skill;
    int64_t potential;
    int64_t fee;
    int64_t score;
} Player;

typedef struct {
    char key[24];
    char value[64];
} Pair;

typedef struct {
    Pair items[16];
    int count;
} Pairs;

typedef struct {
    StatusCode status;
    char command[16];
    Pairs pairs;
    char error[24];
} Request;

typedef struct {
    bool ok;
    int64_t value;
    const char *error;
} IntOut;

typedef struct {
    Player items[TR_MAX_PLAYERS];
    int count;
} Registry;

typedef struct {
    int64_t budget;
    Player players[TR_MAX_PLAYERS];
    int count;
} JournalState;

typedef struct {
    JournalState *items;
    int count;
    int capacity;
} Journal;

typedef struct {
    Registry *reg;
    Journal *journal;
    int64_t budget;
    int64_t slots;
    bool initialized;
} Ops;

typedef struct {
    int64_t roster;
    int64_t avg_skill;
    int64_t median_skill;
    int64_t p90_skill;
    int64_t avg_score;
    int64_t top_score;
    int64_t elite;
} Metrics;

StatusCode lex_parse_request(const char *line, Request *request);
bool lex_identifier_ok(const char *text);
bool lex_parse_int(const char *text, int64_t *value);
IntOut lex_decode_int(const Pairs *pairs, const char *key, int64_t low, int64_t high);
IntOut lex_decode_optional(const Pairs *pairs, const char *key, int64_t low,
                           int64_t high, int64_t fallback);
const char *lex_pairs_get(const Pairs *pairs, const char *key);
const char *lex_reject_unknown(const Pairs *pairs, const char *const *allowed, int n);
const char *lex_has_only(const Pairs *pairs, const char *const *keys, int n);

bool dom_normalise_role(const char *text, char *out, size_t cap);
int64_t dom_age_factor(int64_t age);
int64_t dom_overall_score(const Player *player);
void dom_create_player(Player *player, const char *id, const char *name,
                       const char *role, int64_t age, int64_t skill,
                       int64_t potential, int64_t fee);
bool dom_role_ok(const char *role);
bool dom_rating_ok(int64_t value);

void reg_clear(Registry *registry);
int reg_count(const Registry *registry);
Player *reg_find(Registry *registry, const char *id);
const Player *reg_find_const(const Registry *registry, const char *id);
bool reg_add(Registry *registry, const Player *player);
bool reg_remove(Registry *registry, const char *id, Player *removed);
int reg_snapshot(const Registry *registry, Player *out, int cap);
void reg_restore(Registry *registry, const Player *players, int count);
int64_t reg_total_skill(const Registry *registry);

bool jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_reset(Journal *journal, const JournalState *state);
bool jrn_record(Journal *journal, const JournalState *state);
int jrn_depth(const Journal *journal);
bool jrn_rollback(Journal *journal, int steps, JournalState *out);

void ops_snapshot(const Ops *ops, JournalState *state);
void ops_record(Ops *ops);
void ops_init(Ops *ops, const Pairs *pairs, char *out, size_t cap);
void ops_sign(Ops *ops, const Pairs *pairs, char *out, size_t cap);
void ops_train(Ops *ops, const Pairs *pairs, char *out, size_t cap);
void ops_release(Ops *ops, const Pairs *pairs, char *out, size_t cap);
void ops_rollback(Ops *ops, const Pairs *pairs, char *out, size_t cap);

int srch_shortlist(const Registry *registry, const char *role, int64_t min_skill,
                   const char *key, const char *order, int64_t limit,
                   Player *out, int cap);
void met_evaluate(const Player *players, int count, Metrics *metrics);
void met_render(const Metrics *metrics, int64_t budget, int64_t slots,
                char *out, size_t cap);
#endif
