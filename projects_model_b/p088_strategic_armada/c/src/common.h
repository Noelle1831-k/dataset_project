#pragma once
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

#define MAX_SHIPS 64
#define MAX_TOKENS 16
#define TOKEN_LEN 64
#define MAX_JOURNAL 1024
#define START_FUNDS 6000
#define START_FUEL 4000

typedef enum { ST_OK = 0, ST_SYNTAX, ST_TYPE, ST_ARG, ST_RANGE, ST_NOT_FOUND,
               ST_DUPLICATE, ST_STATE, ST_FUNDS, ST_FUEL, ST_LIMIT, ST_EMPTY } StatusCode;
typedef enum { SHIP_READY = 0, SHIP_DEPLOYED, SHIP_DESTROYED } ShipStatus;

typedef struct {
    char ident[16]; char cls[16];
    int64_t attack, shield, speed, hull, max_hull;
    ShipStatus status; int64_t sector, threat, kills;
} Ship;

typedef struct { Ship ships[MAX_SHIPS]; int count; int64_t funds, fuel, turn; } SavedState;
typedef struct { Ship ships[MAX_SHIPS]; int count; } Registry;
typedef struct { SavedState *entries; int count; } Journal;
typedef struct { Registry *reg; Journal *jrn; int64_t funds, fuel, turn; } Engine;
typedef struct { char items[MAX_TOKENS][TOKEN_LEN]; int count; } TokenList;
typedef struct { char keys[12][24]; char values[12][TOKEN_LEN]; int count; } KeyValues;

const char *st_name(StatusCode status);
StatusCode lex_tokenize(const char *line, TokenList *out);
StatusCode lex_split(const TokenList *tokens, char command[32], TokenList *args);
StatusCode lex_parse_identifier(const char *text, char out[16]);
StatusCode lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_parse_kv(const TokenList *args, const char *const *allowed, int allowed_count, KeyValues *out);
const char *lex_kv_get(const KeyValues *values, const char *key, const char *fallback);
bool lex_kv_has(const KeyValues *values, const char *key);
StatusCode lex_require_arity(const TokenList *args, int count);

int64_t dom_class_factor(const char *cls);
int64_t dom_registration_cost(const char *cls, int64_t attack, int64_t shield, int64_t speed);
StatusCode dom_make_ship(const char *ident, const char *cls, int64_t attack, int64_t shield, int64_t speed, Ship *out);
StatusCode dom_upgrade_value(const Ship *ship, const char *stat, int64_t delta, int64_t *out);
int64_t dom_upgrade_cost(const Ship *ship, const char *stat, int64_t delta);
const char *dom_status_name(ShipStatus status);

void reg_init(Registry *reg);
StatusCode reg_add(Registry *reg, const Ship *ship);
StatusCode reg_lookup(Registry *reg, const char *ident, Ship **out);
int reg_count(const Registry *reg);
void reg_sorted(const Registry *reg, Ship *out);
void reg_counts(const Registry *reg, int64_t *ready, int64_t *deployed, int64_t *destroyed, int64_t *damaged);
void reg_export(const Registry *reg, Ship *out);
void reg_import(Registry *reg, const Ship *rows, int count);

bool jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, const SavedState *state);
int jrn_size(const Journal *journal);
int64_t jrn_rewind(Journal *journal, int64_t steps, SavedState *restored);

void ops_init(Engine *engine, Registry *registry, Journal *journal);
void ops_capture(const Engine *engine, SavedState *out);
void ops_restore(Engine *engine, const SavedState *state);
StatusCode ops_register(Engine *engine, const TokenList *args);
StatusCode ops_upgrade(Engine *engine, const TokenList *args);
StatusCode ops_deploy(Engine *engine, const TokenList *args);
StatusCode ops_engage(Engine *engine, const TokenList *args);
StatusCode ops_rollback(Engine *engine, const TokenList *args);

StatusCode srch_filter(const Registry *reg, const TokenList *args);
void met_report(const Registry *reg, const Engine *engine);
