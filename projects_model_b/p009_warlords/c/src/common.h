#ifndef WARLORDS_COMMON_H
#define WARLORDS_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define WR_CAPACITY 64
#define WR_JOURNAL_LIMIT 1024
#define WR_MAX_TOKENS 12
#define WR_TOKEN_LEN 32
#define WR_NAME_LEN 16
#define WR_LINE_LEN 512
#define WR_MAX_GOLD 99999
#define WR_MAX_TROOPS 1000
#define WR_MAX_ID 9999
#define WR_MAX_LEVEL 5

typedef enum {
    TER_PLAINS = 0,
    TER_FOREST = 1,
    TER_HILLS = 2,
    TER_DESERT = 3,
    TER_COAST = 4
} Terrain;

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_BAD_RANGE,
    ST_BAD_NAME,
    ST_BAD_TERRAIN,
    ST_EXISTS,
    ST_CAPACITY,
    ST_NOT_FOUND,
    ST_STATE,
    ST_FUNDS,
    ST_LIMIT,
    ST_TROOPS,
    ST_EMPTY,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    int64_t ident;
    char name[WR_NAME_LEN];
    Terrain terrain;
    int64_t gold;
    int64_t troops;
    int64_t level;
    int64_t territory;
    int64_t wins;
    int64_t losses;
    bool active;
} Warlord;

typedef struct {
    Warlord items[WR_CAPACITY];
    int count;
} Registry;

typedef enum {
    JRN_REGISTER = 0,
    JRN_SINGLE = 1,
    JRN_PAIR = 2
} JournalKind;

typedef struct {
    JournalKind kind;
    int64_t ident;
    Warlord first;
    Warlord second;
} JournalEntry;

typedef struct {
    JournalEntry entries[WR_JOURNAL_LIMIT];
    int len;
} Journal;

typedef struct {
    char tokens[WR_MAX_TOKENS][WR_TOKEN_LEN];
    int count;
} TokenList;

typedef struct {
    StatusCode status;
    char line[WR_LINE_LEN];
} OpResult;

typedef struct {
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t top;
} Metrics;

int64_t dom_power(const Warlord *entity);
bool dom_is_active(const Warlord *entity);
void dom_make_warlord(Warlord *entity, int64_t ident, const char *name,
                      Terrain terrain, int64_t gold, int64_t troops);
int64_t dom_attack_mod(Terrain terrain);
int64_t dom_defense_mod(Terrain terrain);
int64_t dom_capacity(int64_t level);

void lex_tokenize(const char *line, TokenList *out);
bool lex_parse_i64(const char *token, int64_t *out);
bool lex_in_range(int64_t value, int64_t low, int64_t high);
bool lex_valid_name(const char *name);
bool lex_parse_terrain(const char *token, Terrain *out);
Terrain lex_terrain_at(int index);
const char *lex_terrain_name(Terrain terrain);
const char *lex_status_name(StatusCode status);

void reg_init(Registry *reg);
Warlord *reg_find(Registry *reg, int64_t ident);
bool reg_add(Registry *reg, const Warlord *entity);
bool reg_remove(Registry *reg, int64_t ident);
bool reg_replace(Registry *reg, const Warlord *entity);
int reg_count(const Registry *reg);
int reg_active_count(const Registry *reg);
bool reg_has_capacity(const Registry *reg);

void jrn_init(Journal *jrn);
void jrn_record_register(Journal *jrn, int64_t ident);
void jrn_record_single(Journal *jrn, const Warlord *entity);
void jrn_record_pair(Journal *jrn, const Warlord *first, const Warlord *second);
int jrn_size(const Journal *jrn);
int jrn_replay(Registry *reg, Journal *jrn, int steps);

StatusCode ops_register(Registry *reg, Journal *jrn, const TokenList *args,
                        OpResult *result);
StatusCode ops_recruit(Registry *reg, Journal *jrn, const TokenList *args,
                       OpResult *result);
StatusCode ops_upgrade(Registry *reg, Journal *jrn, const TokenList *args,
                       OpResult *result);
StatusCode ops_march(Registry *reg, Journal *jrn, const TokenList *args,
                     OpResult *result);
StatusCode ops_rollback(Registry *reg, Journal *jrn, const TokenList *args,
                        OpResult *result);

int srch_filter(const Registry *reg, Terrain terrain, int64_t minimum,
                Warlord *out, int capacity);
int srch_leaderboard(const Registry *reg, int limit, Warlord *out,
                     int capacity);
void srch_sort(Warlord *rows, int count);

void met_evaluate(const Registry *reg, Metrics *metrics);
void met_render_filter(const Warlord *rows, int count);
void met_render_leaderboard(const Registry *reg, const Warlord *rows, int count);
#endif
