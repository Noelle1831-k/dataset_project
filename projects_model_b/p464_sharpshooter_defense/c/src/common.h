#ifndef SHARPSHOOTER_COMMON_H
#define SHARPSHOOTER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ID 33
#define MAX_RIFLE 8
#define MAX_TOKENS 12
#define MAX_LINE 4096
#define MAX_SNIPERS 80
#define MAX_ENEMIES 200
#define MAX_HISTORY 200
#define MAX_REPORT_ROWS 80
#define OUT_CAP 65536

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    int64_t damage;
    int magazine;
    int range;
} RifleProfile;

typedef struct {
    char ident[MAX_ID];
    int lane;
    char rifle[MAX_RIFLE];
    int skill;
    int ammo;
    int64_t damage;
    int range_limit;
    int64_t score;
    int kills;
    int shots;
} Sniper;

typedef struct {
    char ident[MAX_ID];
    int lane;
    int hp;
    int max_hp;
    int speed;
    int reward;
    int progress;
    bool active;
} Enemy;

typedef struct {
    bool inited;
    int64_t base_hp;
    int max_ticks;
    int ticks;
    Sniper snipers[MAX_SNIPERS];
    int sniper_count;
    Enemy enemies[MAX_ENEMIES];
    int enemy_count;
    int64_t eliminated;
    int64_t breached;
} Registry;

typedef struct {
    Registry *snapshots;
    int count;
    int capacity;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

typedef struct {
    int remaining;
    bool killed;
} HitResult;

typedef struct {
    int64_t base_hp;
    int ticks;
    int snipers;
    int enemies_active;
    int64_t eliminated;
    int64_t breached;
    int64_t shots;
    int64_t kills;
    int64_t mean_score;
    int64_t median_score;
    int64_t p90_score;
    int outliers;
} Summary;

int lex_split(char *line, char **tokens, int capacity);
StatusCode lex_parse_int(const char *text, int64_t low, int64_t high,
                         int64_t *value);
bool lex_parse_id(const char *text, char *out);
bool lex_parse_rifle(const char *text, char *out);

const RifleProfile *dom_rifle(const char *rifle);
void dom_build_sniper(Sniper *out, const char *ident, int lane,
                      const char *rifle, int skill);
void dom_build_enemy(Enemy *out, const char *ident, int lane, int hp,
                     int speed, int reward);
int64_t dom_breach_damage(const Enemy *enemy);
HitResult dom_apply_hit(Enemy *enemy, int64_t damage);

void reg_init(Registry *registry, int64_t base_hp, int max_ticks);
bool reg_has_id(const Registry *registry, const char *ident);
bool reg_add_sniper(Registry *registry, const Sniper *sniper);
bool reg_add_enemy(Registry *registry, const Enemy *enemy);
Sniper *reg_find_sniper(Registry *registry, const char *ident);
Enemy *reg_find_enemy(Registry *registry, const char *ident);
int reg_active_count(const Registry *registry);

int jrn_init(Journal *journal, Registry *storage, int capacity);
void jrn_reset(Journal *journal);
bool jrn_record(Journal *journal, const Registry *registry);
bool jrn_rollback(Journal *journal, Registry *registry, int steps);

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal);
void ops_initialize(OperationEngine *engine, char **tokens, int count,
                    char *out, size_t cap);
void ops_register(OperationEngine *engine, char **tokens, int count,
                  char *out, size_t cap);
void ops_spawn(OperationEngine *engine, char **tokens, int count,
               char *out, size_t cap);
void ops_engage(OperationEngine *engine, char **tokens, int count,
                char *out, size_t cap);
void ops_step(OperationEngine *engine, char **tokens, int count,
              char *out, size_t cap);
void ops_rollback(OperationEngine *engine, char **tokens, int count,
                  char *out, size_t cap);

int srch_sniper_mode(const char *key);
int srch_enemy_mode(const char *key);
int srch_filter_snipers(const Registry *registry, int lane, int64_t minimum,
                        int mode, int limit, const Sniper **rows);
int srch_filter_enemies(const Registry *registry, int lane, int64_t minimum,
                        int mode, int limit, const Enemy **rows);
int srch_rank_snipers(const Registry *registry, int limit,
                      const Sniper **rows);

void met_summarize(const Registry *registry, Summary *summary);
void met_format_summary(const Summary *summary, char *out, size_t cap);
void met_format_sniper_rows(const Sniper **rows, int count,
                            char *out, size_t cap);
void met_format_enemy_rows(const Enemy **rows, int count,
                           char *out, size_t cap);
void met_format_rank(const Sniper **rows, int count, char *out, size_t cap);

#endif
