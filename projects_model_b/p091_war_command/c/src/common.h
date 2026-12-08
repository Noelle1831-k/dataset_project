#ifndef WAR_COMMAND_COMMON_H
#define WAR_COMMAND_COMMON_H
/* Shared ADT declarations for the prefixed C implementation. */
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define CMD_MAX 16
#define WC_ARG_MAX 8
#define KEY_MAX 16
#define VAL_MAX 64
#define WC_LINE_MAX 512
#define OUT_MAX 768
#define SELECT_MAX 1000
#define TYPE_INFANTRY "infantry"
#define TYPE_CAVALRY "cavalry"
#define TYPE_ARTILLERY "artillery"
#define POST_GARRISON_NAME "garrison"
#define POST_MARCHING_NAME "marching"
#define POST_FORTIFIED_NAME "fortified"
#define POST_ENGAGED_NAME "engaged"

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef enum { POST_GARRISON = 0, POST_MARCHING, POST_FORTIFIED, POST_ENGAGED } Posture;

typedef struct {
    char uid[17];
    char kind[16];
    long long power;
    long long upkeep;
    char sector[25];
    Posture status;
} Unit;

typedef struct {
    int initialized;
    long long supply;
    long long capacity;
    long long tick;
} World;

typedef struct {
    int present;
    char command[CMD_MAX];
    int nargs;
    char keys[WC_ARG_MAX][KEY_MAX];
    char values[WC_ARG_MAX][VAL_MAX];
    char error[16];
} Parsed;

typedef struct {
    int ok;
    char error[24];
    char text[OUT_MAX];
} Result;

typedef struct {
    int count;
    int cap;
    Unit *units;
} Registry;

typedef struct {
    World world;
    Unit *units;
    int count;
} Snapshot;

typedef struct {
    int count;
    int cap;
    int limit;
    Snapshot *items;
} Journal;

typedef struct {
    World *world;
    Registry *registry;
    Journal *journal;
} OpsEngine;

static inline void res_error(Result *out, const char *code) {
    out->ok = 0;
    snprintf(out->error, sizeof out->error, "%s", code);
    out->text[0] = '\0';
}

static inline void res_text(Result *out, const char *text) {
    out->ok = 1;
    out->error[0] = '\0';
    snprintf(out->text, sizeof out->text, "%s", text);
}

int lex_parse_line(const char *raw, Parsed *out);
int lex_parse_int(const char *text, long long low, long long high, long long *value);
int lex_valid_id(const char *text);
int lex_valid_sector(const char *text);
void lex_lower(const char *text, char *out, size_t cap);
int lex_has(const Parsed *parsed, const char *key);
const char *lex_get(const Parsed *parsed, const char *key);
const char *lex_require_keys(const Parsed *parsed, const char *const required[],
                             int nreq, const char *const optional[], int nopt);

const char *dom_posture_name(Posture status);
int dom_posture_valid(const char *text);
int dom_type_valid(const char *text);
Unit dom_build_unit(const char *uid, const char *kind, long long power,
                    long long upkeep, const char *sector);
long long dom_battle_score(const Unit *unit, int attacking);
void dom_after_battle(Unit *winner, const Unit *loser);
void dom_render_unit(const Unit *unit, char *out, size_t cap);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
void reg_clear(Registry *reg);
int reg_add(Registry *reg, const Unit *unit);
Unit *reg_get(Registry *reg, const char *uid);
Unit *reg_at(Registry *reg, int index);
int reg_remove(Registry *reg, const char *uid);
int reg_count(const Registry *reg);
long long reg_total_upkeep(const Registry *reg);
long long reg_total_power(const Registry *reg);
long long reg_count_status(const Registry *reg, Posture status);
void reg_restore(Registry *reg, const Unit *units, int count);

void jrn_init(Journal *journal, int limit);
void jrn_free(Journal *journal);
void jrn_clear(Journal *journal);
void jrn_record(Journal *journal, const World *world, const Registry *reg);
int jrn_restore_last(Journal *journal, long long steps, World *world, Registry *reg);
void jrn_rollback(Journal *journal, const Parsed *parsed, World *world,
                  Registry *reg, Result *out);

void ops_engine_init(OpsEngine *engine, World *world, Registry *reg, Journal *journal);
void ops_init(OpsEngine *engine, const Parsed *parsed, Result *out);
void ops_deploy(OpsEngine *engine, const Parsed *parsed, Result *out);
void ops_order(OpsEngine *engine, const Parsed *parsed, Result *out);

StatusCode srch_select(Registry *reg, const Parsed *parsed, Unit **selected,
                       int *count, char *error);
void met_render(const World *world, const Registry *reg, char *out, size_t cap);
#endif
