#ifndef BATTLEFIELD_COMMON_H
#define BATTLEFIELD_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_MAX 16
#define BF_NAME_MAX 16
#define KEY_MAX 32
#define VALUE_MAX 64
#define TOKEN_MAX 128
#define BF_ARG_MAX 16
#define CMD_MAX 16

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_RANGE,
    ST_SUPPLIES,
    ST_STATE,
    ST_UNKNOWN,
    ST_SYNTAX
} StatusCode;

typedef struct {
    char key[KEY_MAX];
    char value[VALUE_MAX];
} KeyValue;

typedef struct {
    bool ok;
    StatusCode status;
    char cmd[CMD_MAX];
    KeyValue args[BF_ARG_MAX];
    int nargs;
} Lexed;

typedef struct {
    char id[ID_MAX];
    char unit[BF_NAME_MAX];
    int64_t strength;
    int sector;
    char stance[BF_NAME_MAX];
    int64_t wins;
    int64_t losses;
    int64_t battles;
} Squad;

typedef struct {
    Squad *items;
    size_t len;
} SquadList;

typedef struct {
    Squad *items;
    size_t len;
    size_t cap;
} Registry;

typedef struct {
    char terrain[BF_NAME_MAX];
    int64_t supplies;
    int64_t morale;
    bool initialized;
    int64_t battles;
    int64_t wins;
    int64_t losses;
} GameState;

typedef struct {
    char kind[BF_NAME_MAX];
    GameState state;
    SquadList squads;
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    size_t len;
    size_t cap;
} JournalLog;

typedef struct {
    GameState *state;
    Registry *registry;
    JournalLog *journal;
} OperationEngine;

typedef struct {
    bool has_type;
    bool has_stance;
    bool has_sector;
    bool has_min;
    bool has_max;
    char type[BF_NAME_MAX];
    char stance[BF_NAME_MAX];
    int64_t sector;
    int64_t min_strength;
    int64_t max_strength;
} SquadFilter;

typedef struct {
    StatusCode status;
    char id[ID_MAX];
    char unit[BF_NAME_MAX];
    char stance[BF_NAME_MAX];
    int64_t strength;
    int sector;
    int64_t total;
    int64_t enemy;
    char result[BF_NAME_MAX];
    int64_t force;
    int64_t enemy_power;
    int64_t casualties;
    int64_t routed;
    int64_t supplies;
    int64_t morale;
    int64_t battles;
    int64_t steps;
    int64_t depth;
} OpData;

typedef struct {
    int64_t squads;
    int64_t sectors;
    int64_t total_strength;
    int64_t mean_strength;
    int64_t median_strength;
    int64_t min_strength;
    int64_t max_strength;
    int64_t avg_score;
    char top_id[ID_MAX];
    int64_t top_score;
    int64_t battles;
    int64_t wins;
    int64_t losses;
} ReportSummary;

const char *status_code(StatusCode status);
bool lex_parse_i64(const char *text, int64_t *value);
bool lex_in_range(int64_t value, int64_t low, int64_t high);
bool lex_valid_id(const char *text);
const char *lex_find(const Lexed *lexed, const char *key);
bool lex_exact(const Lexed *lexed, const char *const *required, int nrequired,
               const char *const *optional, int noptional);
bool lex_optional_int(const Lexed *lexed, const char *key, int64_t low, int64_t high,
                      int64_t *value, bool *present);
bool lex_line(const char *line, Lexed *out);

int64_t dom_clamp(int64_t value, int64_t low, int64_t high);
int64_t dom_terrain_factor(const char *terrain);
int64_t dom_stance_factor(const char *stance);
bool dom_valid_unit(const char *unit);
bool dom_valid_stance(const char *stance);
int64_t dom_score(const Squad *squad);
void dom_reset_state(GameState *state, const char *terrain, int64_t supplies, int64_t morale);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
void reg_clear(Registry *registry);
Squad *reg_find(Registry *registry, const char *id);
bool reg_add(Registry *registry, const Squad *squad);
size_t reg_total(const Registry *registry);
SquadList reg_clone(const Registry *registry);
SquadList reg_collect_sector(const Registry *registry, int sector);
int reg_sector_count(const Registry *registry);
void reg_restore(Registry *registry, const SquadList *snapshot);
void squad_list_free(SquadList *list);

void jrn_init(JournalLog *journal);
void jrn_free(JournalLog *journal);
void jrn_clear(JournalLog *journal);
bool jrn_record(JournalLog *journal, const char *kind, const GameState *state,
                const Registry *registry);
size_t jrn_depth(const JournalLog *journal);
bool jrn_replay(JournalLog *journal, int steps, JournalEntry *out);

void ops_init(OperationEngine *engine, GameState *state, Registry *registry, JournalLog *journal);
OpData ops_initialize(OperationEngine *engine, const char *terrain, int64_t supplies, int64_t morale);
OpData ops_register(OperationEngine *engine, const char *id, const char *unit,
                    int64_t strength, int sector, const char *stance);
OpData ops_update(OperationEngine *engine, const char *id, bool has_strength, int64_t strength,
                  bool has_sector, int sector, bool has_stance, const char *stance);
OpData ops_engage(OperationEngine *engine, int sector, int64_t enemy);
OpData ops_rollback(OperationEngine *engine, int steps);

int srch_precedes(const Squad *left, const Squad *right, const char *mode);
SquadList srch_query(const Squad *all, size_t count, const SquadFilter *filter,
                     const char *mode, bool has_top, int top);

ReportSummary met_evaluate(const GameState *state, const SquadList *squads);
void met_format_squad(const Squad *squad, char *out, size_t cap);
void met_format_report(const ReportSummary *summary, char *out, size_t cap);

#endif
