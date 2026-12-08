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
#include <stdarg.h>

#define LEX_MAX_FIELDS 12
#define LEX_KEY_CAP 24
#define LEX_VALUE_CAP 64
#define LEX_MAX_LINES 64
#define LEX_LINE_CAP 256

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef enum {
    KIND_ROOM = 0,
    KIND_CORRIDOR = 1,
    KIND_TRAP = 2,
    KIND_TREASURE = 3
} Kind;

typedef struct {
    char key[LEX_KEY_CAP];
    char value[LEX_VALUE_CAP];
} Field;

typedef struct {
    Field items[LEX_MAX_FIELDS];
    int count;
} Fields;

typedef struct {
    bool blank;
    char command[16];
    Fields fields;
} Tokenized;

typedef struct {
    char code[16];
    char field[40];
} LexError;

typedef struct {
    char items[LEX_MAX_LINES][LEX_LINE_CAP];
    int count;
} LineList;

typedef struct {
    char id[16];
    Kind kind;
    int x;
    int y;
    int value;
    int risk;
} Tile;

typedef struct {
    char first[16];
    char second[16];
} Link;

typedef struct {
    bool active;
    int width;
    int height;
    int budget;
    int used;
    Tile *tiles;
    int tile_count;
    int tile_cap;
    Link *links;
    int link_count;
    int link_cap;
} Registry;

typedef struct {
    int width;
    int height;
    int budget;
    int used;
    Tile *tiles;
    int tile_count;
    Link *links;
    int link_count;
} RegistryState;

typedef struct {
    RegistryState *states;
    int count;
    int cap;
} Journal;

typedef struct {
    int cost;
    int removed;
} RemoveResult;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

typedef struct {
    int count;
    int used;
    int links;
    int64_t value_total;
    int risk_average;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int high_risk;
    int isolated;
    int kind_counts[4];
} ReportStats;

void lex_lines_init(LineList *lines);
void lex_lines_add(LineList *lines, const char *format, ...);
bool lex_parse_line(const char *line, Tokenized *out, LexError *error);
const char *lex_field(const Fields *fields, const char *key);
const char *lex_require_id(const Fields *fields, const char *key,
                           LexError *error);
bool lex_is_id(const char *text);
bool lex_decode_uint(const char *text, const char *field, int low, int high,
                     int *out, LexError *error);

const char *dom_kind_name(Kind kind);
bool dom_parse_kind(const char *text, Kind *kind);
void dom_build_tile(Tile *tile, const char *id, Kind kind, int x, int y,
                    int value, int risk);
int dom_cost(const Tile *tile);
int64_t dom_score(const Tile *tile, int links);
void dom_label(const Tile *tile, int links, char *out, size_t cap);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
void reg_reset(Registry *registry, int width, int height, int budget);
int reg_find(const Registry *registry, const char *id);
int reg_remaining(const Registry *registry);
bool reg_add(Registry *registry, const Tile *tile);
bool reg_add_link(Registry *registry, const char *first, const char *second);
bool reg_has_link(const Registry *registry, const char *first,
                  const char *second);
int reg_degree(const Registry *registry, const char *id);
RemoveResult reg_remove(Registry *registry, const char *id);
RegistryState reg_snapshot(const Registry *registry);
void reg_restore(Registry *registry, RegistryState *state);
void reg_state_free(RegistryState *state);

void jrn_init(Journal *journal);
void jrn_clear(Journal *journal);
int jrn_size(const Journal *journal);
bool jrn_push(Journal *journal, const Registry *registry);
int jrn_rollback(Journal *journal, Registry *registry, int steps);

void ops_bind(OperationEngine *engine, Registry *registry, Journal *journal);
bool ops_do_init(OperationEngine *engine, const Fields *fields,
                 LineList *lines, char *error, size_t cap);
bool ops_place(OperationEngine *engine, const Fields *fields,
               LineList *lines, char *error, size_t cap);
bool ops_link(OperationEngine *engine, const Fields *fields,
              LineList *lines, char *error, size_t cap);
bool ops_remove(OperationEngine *engine, const Fields *fields,
                LineList *lines, char *error, size_t cap);
bool ops_rollback(OperationEngine *engine, const Fields *fields,
                  LineList *lines, char *error, size_t cap);

bool srch_query(const Registry *registry, const Fields *fields,
                LineList *lines, char *error, size_t cap);
void met_summarize(const Registry *registry, ReportStats *stats);
bool met_report(const Registry *registry, LineList *lines,
                char *error, size_t cap);

#endif
