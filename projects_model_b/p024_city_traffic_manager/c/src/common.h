#ifndef TRAFFIC_COMMON_H
#define TRAFFIC_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ID 17
#define MAX_ASSETS 1000
#define MAX_JOURNAL 256
#define MAX_FIELDS 16
#define MAX_LINE 260
#define MAX_OUTPUT 1002

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef enum { KIND_ROAD = 0, KIND_SIGNAL, KIND_TRANSIT } AssetKind;
typedef enum { ZONE_NORTH = 0, ZONE_SOUTH, ZONE_EAST, ZONE_WEST } Zone;
typedef enum { LEVEL_LOW = 0, LEVEL_MEDIUM, LEVEL_HIGH, LEVEL_CRITICAL } Level;
typedef enum { MODE_BALANCED = 0, MODE_PRIORITY } Mode;
typedef enum { JRN_ADD = 1, JRN_UPDATE, JRN_REMOVE } JournalOp;

typedef struct {
    char key[16];
    char value[64];
} Field;

typedef struct {
    char verb[16];
    Field fields[MAX_FIELDS];
    int field_count;
} Command;

typedef struct {
    char ident[MAX_ID];
    AssetKind kind;
    Zone zone;
    int64_t flow;
    int64_t capacity;
} Asset;

typedef struct {
    Asset items[MAX_ASSETS];
    bool active[MAX_ASSETS];
    int64_t capacity;
    Mode mode;
    int64_t tick;
} Registry;

typedef struct {
    JournalOp op;
    char ident[MAX_ID];
    Asset asset;
    bool has_asset;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    char lines[MAX_OUTPUT][MAX_LINE];
    int count;
} Output;

typedef struct {
    Registry registry;
    Journal journal;
} OperationEngine;

void err_set(const char *code);
const char *err_get(void);
void err_clear(void);
bool err_any(void);
void out_reset(Output *out);
void out_add(Output *out, const char *text);
void out_addf(Output *out, const char *fmt, ...);

int lex_parse(const char *line, Command *cmd);
int lex_uint(const char *text, int64_t maximum, int64_t *value);
int lex_id(const char *text, char *result);
const char *lex_require(const Command *cmd, const char *key);
int lex_has(const Command *cmd, const char *key);
int lex_reject(const Command *cmd, const char *allowed[], int count);
int lex_key_is(const Command *cmd, const char *key);

int dom_kind_parse(const char *text, AssetKind *kind);
int dom_zone_parse(const char *text, Zone *zone);
int dom_mode_parse(const char *text, Mode *mode);
const char *dom_kind_name(AssetKind kind);
const char *dom_zone_name(Zone zone);
const char *dom_mode_name(Mode mode);
int64_t dom_util(const Asset *asset);
Level dom_level(int64_t util);
const char *dom_level_name(Level level);
int64_t dom_alert_cutoff(Mode mode);
int dom_build(Asset *asset, const char *ident, AssetKind kind, Zone zone,
              int64_t flow, int64_t capacity);
int dom_revise(Asset *asset, bool has_flow, int64_t flow, bool has_capacity,
               int64_t capacity, bool has_zone, Zone zone);

void reg_init(Registry *reg);
int reg_configure(Registry *reg, int64_t capacity, Mode mode);
Asset *reg_find(Registry *reg, const char *ident);
void reg_insert(Registry *reg, const Asset *asset);
int reg_remove(Registry *reg, const char *ident, Asset *prior);
int64_t reg_count(const Registry *reg);
int reg_sorted(Registry *reg, Asset *result[], int maximum);
void reg_totals(const Registry *reg, int64_t *flow, int64_t *capacity);
void reg_bump(Registry *reg);
void reg_rewind(Registry *reg, int64_t amount);

void jrn_init(Journal *journal);
void jrn_clear(Journal *journal);
void jrn_record_add(Journal *journal, const char *ident);
void jrn_record_update(Journal *journal, const Asset *prior);
void jrn_record_remove(Journal *journal, const Asset *prior);
int jrn_pop_last(Journal *journal, int64_t count, JournalEntry *taken);
int64_t jrn_size(const Journal *journal);

int ops_apply(OperationEngine *engine, const Command *cmd, Output *out);
int srch_filter(Registry *reg, const Command *cmd, Output *out);
int met_report(const Registry *reg, const Journal *journal, const Command *cmd,
               Output *out);

#endif
