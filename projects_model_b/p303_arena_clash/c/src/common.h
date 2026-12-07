#ifndef ARENA_CLASH_COMMON_H
#define ARENA_CLASH_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define AD_MAX_PLAYERS 64
#define AD_MAX_JOURNAL 1024
#define AD_MAX_ARGS 16
#define AD_LINE_MAX 4096
#define AD_ID_MAX 16
#define AD_ID_CAP 17
#define AD_MAX_DAMAGE 50

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef enum {
    DOM_ACTIVE = 0,
    DOM_DOWN = 1
} DomStatus;

typedef struct {
    int total_registered;
    int total_removed;
    int total_strikes;
    int total_damage;
    int knockouts;
} DomCounters;

typedef struct {
    char pid[AD_ID_CAP];
    char hero[8];
    char team[8];
    int attack;
    int defense;
    int max_hp;
    int hp;
    DomStatus status;
    int wins;
    int losses;
    int damage;
} DomPlayer;

typedef struct {
    char key[32];
    char *value;
} LexArg;

typedef struct {
    char command[32];
    LexArg args[AD_MAX_ARGS];
    size_t arg_count;
} TokenizedLine;

typedef struct {
    DomPlayer players[AD_MAX_PLAYERS];
    size_t count;
} Registry;

typedef struct {
    DomPlayer players[AD_MAX_PLAYERS];
    size_t player_count;
    DomCounters counters;
    size_t log_len;
} JournalSnapshot;

typedef struct {
    JournalSnapshot snapshots[AD_MAX_JOURNAL];
    size_t count;
    size_t event_count;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
    DomCounters counters;
    char mode[8];
    int limit;
} Engine;

typedef struct {
    bool ok;
    char message[256];
} OperationResult;

const char *lex_tokenize(char *line, TokenizedLine *line_out);
const char *lex_check_keys(const TokenizedLine *line,
                           const char *const *required, size_t required_count,
                           const char *const *optional, size_t optional_count);
const char *lex_parse_int(const char *raw, int low, int high, int *value);
const char *lex_parse_choice(const char *raw, const char *const *choices,
                             size_t choice_count, char *normalized,
                             size_t normalized_size);
bool lex_valid_slug(const char *raw);
const char *lex_arg_get(const TokenizedLine *line, const char *key);
const char *lex_arg_or(const TokenizedLine *line, const char *key,
                       const char *fallback);

void dom_build_player(DomPlayer *out, const char *pid, const char *hero,
                      const char *team, int attack, int defense);
int dom_score(const DomPlayer *player);
const char *dom_status_label(DomStatus status);
void dom_clone(DomPlayer *out, const DomPlayer *player);

void reg_init(Registry *registry);
DomPlayer *reg_find(Registry *registry, const char *pid);
bool reg_add(Registry *registry, const DomPlayer *player);
bool reg_remove(Registry *registry, const char *pid);
void reg_restore(Registry *registry, const DomPlayer *players, size_t count);
size_t reg_active_count(const Registry *registry);
size_t reg_down_count(const Registry *registry);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal);
bool jrn_push(Journal *journal, const Registry *registry,
              const DomCounters *counters);
bool jrn_rewind(Journal *journal, int steps, JournalSnapshot **snapshot);
size_t jrn_history_size(const Journal *journal);

void ops_default(Engine *engine);
OperationResult ops_init(Engine *engine, const char *mode,
                         int limit);
OperationResult ops_register(Engine *engine, const char *pid,
                             const char *hero, const char *team, int attack,
                             int defense);
OperationResult ops_strike(Engine *engine, const char *attacker,
                           const char *target, int power);
OperationResult ops_remove(Engine *engine, const char *pid);
OperationResult ops_rollback(Engine *engine, int steps);

bool srch_matches(const DomPlayer *player, const char *team,
                  const char *status);
size_t srch_rank(const Registry *registry, const char *team,
                 const char *status, const char *mode, int limit,
                 DomPlayer *out, size_t out_capacity);

void met_summarize(const Registry *registry, int *mean_hp, int *median_hp,
                   int *top_score);
void met_render_stats(const Engine *engine, FILE *out);
void met_render_rank(const DomPlayer *players, size_t count, const char *mode,
                     FILE *out);

#endif
