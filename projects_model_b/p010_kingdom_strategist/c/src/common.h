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

typedef enum StatusCode {
    STATUS_OK = 0,
    STATUS_SYNTAX,
    STATUS_TERRAIN,
    STATUS_ID,
    STATUS_NAME,
    STATUS_EXISTS,
    STATUS_NOTFOUND,
    STATUS_SECTOR,
    STATUS_STATE,
    STATUS_RESOURCE,
    STATUS_TROOPS,
    STATUS_BAD_TARGET,
    STATUS_RANGE,
    STATUS_SORT,
    STATUS_UNKNOWN
} StatusCode;

typedef enum DomTerrain {
    DOM_TERRAIN_PLAINS = 0,
    DOM_TERRAIN_FOREST,
    DOM_TERRAIN_HILLS,
    DOM_TERRAIN_COAST
} DomTerrain;

typedef enum DomSector {
    DOM_SECTOR_FARM = 0,
    DOM_SECTOR_MINE,
    DOM_SECTOR_BARRACKS,
    DOM_SECTOR_WALLS
} DomSector;

typedef enum DomStatus {
    DOM_STATUS_ACTIVE = 0,
    DOM_STATUS_FALLEN
} DomStatus;

typedef struct DomKingdom {
    char *id;
    char *name;
    DomTerrain terrain;
    int64_t farm;
    int64_t mine;
    int64_t barracks;
    int64_t walls;
    int64_t grain;
    int64_t gold;
    int64_t troops;
    int64_t morale;
    int64_t wins;
    int64_t losses;
    DomStatus status;
} DomKingdom;

typedef struct DomState {
    DomKingdom *items;
    size_t count;
    size_t capacity;
} DomState;

typedef struct RegContext {
    DomKingdom *items;
    size_t count;
    size_t capacity;
    int64_t created;
    int64_t mutations;
} RegContext;

typedef struct LexArgs {
    char **keys;
    char **values;
    size_t count;
    size_t capacity;
} LexArgs;

typedef struct LexLine {
    char *storage;
    char *command;
    LexArgs args;
    bool blank;
    bool stop;
} LexLine;

typedef struct JrnEntry {
    char *action;
    DomState *state;
} JrnEntry;

typedef struct JrnContext {
    JrnEntry *entries;
    size_t count;
    size_t capacity;
} JrnContext;

typedef struct OpsContext {
    RegContext *reg;
    JrnContext *journal;
} OpsContext;

typedef enum SrchSort {
    SRCH_SORT_SCORE = 0,
    SRCH_SORT_TROOPS,
    SRCH_SORT_ID
} SrchSort;

/* Lexer and allocation helpers. */
void *lex_malloc(size_t size);
void *lex_calloc(size_t count, size_t size);
void *lex_realloc(void *memory, size_t size);
char *lex_strdup(const char *text);
StatusCode lex_parse_line(const char *raw, LexLine *line);
void lex_line_destroy(LexLine *line);
bool lex_has_arg(const LexArgs *args, const char *key);
const char *lex_arg(const LexArgs *args, const char *key);
StatusCode lex_require(const LexArgs *args, const char *const *keys, size_t count);
bool lex_decode_int(const char *raw, int64_t *value_out);
StatusCode lex_positive(const LexArgs *args, const char *key,
                        int64_t maximum, int64_t *value_out);
StatusCode lex_nonnegative(const LexArgs *args, const char *key,
                           int64_t maximum, int64_t *value_out);

/* Kingdom domain values and owned state helpers. */
const char *dom_terrain_name(DomTerrain terrain);
const char *dom_status_name(DomStatus status);
bool dom_parse_terrain(const char *text, DomTerrain *terrain_out);
bool dom_parse_sector(const char *text, DomSector *sector_out);
const char *dom_sector_name(DomSector sector);
int64_t *dom_sector_field(DomKingdom *kingdom, DomSector sector);
int64_t dom_terrain_attack(DomTerrain terrain);
int64_t dom_terrain_defense(DomTerrain terrain);
bool dom_valid_word(const char *text);
bool dom_make_kingdom(DomKingdom *kingdom, const char *id, const char *name,
                      DomTerrain terrain, int64_t grain, int64_t gold,
                      int64_t troops);
void dom_kingdom_destroy(DomKingdom *kingdom);
bool dom_kingdom_clone(DomKingdom *target, const DomKingdom *source);
int64_t dom_score(const DomKingdom *kingdom);
DomState *dom_state_create(void);
void dom_state_destroy(DomState *state);
bool dom_state_append_clone(DomState *state, const DomKingdom *kingdom);

/* Insertion-ordered registry. */
RegContext *reg_create(void);
void reg_destroy(RegContext *reg);
bool reg_add(RegContext *reg, const DomKingdom *kingdom);
DomKingdom *reg_get(RegContext *reg, const char *id);
bool reg_has(RegContext *reg, const char *id);
size_t reg_count(const RegContext *reg);
DomState *reg_snapshot(RegContext *reg);
void reg_restore(RegContext *reg, const DomState *state);

/* Snapshot journal. */
JrnContext *jrn_create(void);
void jrn_destroy(JrnContext *journal);
bool jrn_record(JrnContext *journal, const char *action, RegContext *reg);
size_t jrn_count(const JrnContext *journal);
DomState *jrn_undo(JrnContext *journal, int64_t steps);

/* Filtering and deterministic ordering. */
bool srch_parse_sort(const char *text, SrchSort *sort_out);
size_t srch_active_count(const RegContext *reg);
DomKingdom **srch_collect_active(const RegContext *reg, size_t *count_out);
void srch_sort_rows(DomKingdom **rows, size_t count, SrchSort sort);
size_t srch_leaderboard(const RegContext *reg, SrchSort sort, int64_t limit,
                        DomKingdom ***rows_out);

/* Formatting and metrics. */
void met_print_error(StatusCode status);
int64_t met_floor_div(int64_t numerator, int64_t denominator);
int64_t met_mean_score(DomKingdom **rows, size_t count);
void met_print_status(const DomKingdom *kingdom);
void met_print_report(const RegContext *reg, SrchSort sort, int64_t limit);

/* Stateful operation handlers. */
OpsContext *ops_create(RegContext *reg, JrnContext *journal);
void ops_destroy(OpsContext *ops);
StatusCode ops_found(OpsContext *ops, const LexArgs *args);
StatusCode ops_develop(OpsContext *ops, const LexArgs *args);
StatusCode ops_recruit(OpsContext *ops, const LexArgs *args);
StatusCode ops_march(OpsContext *ops, const LexArgs *args);

#endif /* COMMON_H */
