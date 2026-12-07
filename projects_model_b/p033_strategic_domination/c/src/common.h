#ifndef CAMPAIGN_COMMON_H
#define CAMPAIGN_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_LINE 512
#define LEX_MAX_PAIRS 12
#define DOM_MAX_TERRITORIES 96
#define DOM_MAX_HISTORY 64
#define DOM_MAX_TROOPS 9999
#define DOM_MAX_SUPPLY 9999
#define DOM_MAX_INTEL 999

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_SYNTAX, ST_RANGE, ST_DUPLICATE,
    ST_NOT_FOUND, ST_EMPTY, ST_STATE, ST_FULL, ST_CMD, ST_INTERNAL } StatusCode;
typedef enum { TERRAIN_PLAIN = 0, TERRAIN_FOREST, TERRAIN_HILL, TERRAIN_FORT } Terrain;
typedef enum { STATUS_ROUTED = 0, STATUS_STRAINED, STATUS_READY } TerritoryStatus;

typedef struct {
    char id[17];
    char faction[17];
    Terrain terrain;
    int64_t troops;
    int64_t supply;
    int64_t intel;
} Territory;

typedef struct {
    char verb[17];
    char keys[LEX_MAX_PAIRS][17];
    char values[LEX_MAX_PAIRS][LEX_MAX_LINE + 1];
    int npairs;
} ParsedLine;

typedef struct { char key[17]; int slot; } RegSlot;
typedef struct { Territory items[DOM_MAX_TERRITORIES]; int count; RegSlot index[128]; } Registry;
typedef struct { int64_t round; Territory items[DOM_MAX_TERRITORIES]; int count; } Snapshot;
typedef struct { Snapshot snaps[DOM_MAX_HISTORY]; int count; } Journal;
typedef struct { Registry reg; Journal journal; int64_t round; char name[17]; } Engine;

const char *lex_trim(char *text);
bool lex_valid_id(const char *value);
bool lex_valid_faction(const char *value);
bool lex_decode_int(const char *raw, int64_t *out);
StatusCode lex_parse_line(const char *raw, ParsedLine *out);
const char *lex_value(const ParsedLine *line, const char *key);
bool lex_has(const ParsedLine *line, const char *key);
void lex_without_key(ParsedLine *dst, const ParsedLine *src, const char *key);
const char *sts_name(StatusCode status);

bool dom_terrain_parse(const char *name, Terrain *out);
const char *dom_terrain_name(Terrain terrain);
int64_t dom_score(const Territory *item);
TerritoryStatus dom_status(const Territory *item);
const char *dom_status_name(TerritoryStatus status);

void reg_init(Registry *reg);
Territory *reg_get(Registry *reg, const char *id);
int reg_count(const Registry *reg);
bool reg_add(Registry *reg, const Territory *item);
bool reg_remove(Registry *reg, const char *id);
void reg_clear(Registry *reg);
void reg_restore(Registry *reg, const Territory *items, int count);

void jrn_init(Journal *journal);
void jrn_push(Journal *journal, const Registry *reg, int64_t round);
bool jrn_rollback(Journal *journal, int steps, int64_t *round, Registry *reg);

void ops_engine_init(Engine *engine);
StatusCode ops_init(Engine *engine, const ParsedLine *line, char *out, size_t cap);
StatusCode ops_register(Engine *engine, const ParsedLine *line, char *out, size_t cap);
StatusCode ops_update(Engine *engine, const ParsedLine *line, char *out, size_t cap);
StatusCode ops_advance(Engine *engine, const ParsedLine *line, char *out, size_t cap);
StatusCode ops_remove(Engine *engine, const ParsedLine *line, char *out, size_t cap);
StatusCode ops_rollback(Engine *engine, const ParsedLine *line, char *out, size_t cap);

StatusCode srch_filter(const Registry *reg, const ParsedLine *line,
    const Territory **rows, int *count);
StatusCode srch_rank(const Registry *reg, const ParsedLine *line,
    const Territory **rows, int *count);
void met_render_row(const Territory *item, char *out, size_t cap);
void met_render_territory(const Territory *item, char *out, size_t cap);
void met_render_rank(int position, const Territory *item, char *out, size_t cap);
void met_render_stats(const Registry *reg, char *out, size_t cap);
#endif
