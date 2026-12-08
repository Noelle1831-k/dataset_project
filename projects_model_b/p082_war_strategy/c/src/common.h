#ifndef WAR_COMMON_H
#define WAR_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TERRITORIES 1024
#define MAX_JOURNAL 512
#define MAX_ARGS 12
#define ID_CAP 24
#define ARG_KEY_CAP 32
#define ARG_VALUE_CAP 64
#define MAX_GOLD INT64_C(100000000)
#define MAX_INCOME INT64_C(10000)
#define MAX_TROOPS INT64_C(1000000)

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_BAD_RANGE,
    ST_BAD_TYPE,
    ST_BAD_SYNTAX,
    ST_DUPLICATE,
    ST_NOT_FOUND,
    ST_NO_HISTORY,
    ST_UNKNOWN_CMD,
    ST_INTERNAL
} StatusCode;

typedef struct {
    char key[ARG_KEY_CAP];
    char value[ARG_VALUE_CAP];
} Arg;

typedef struct {
    bool present;
    char command[ARG_KEY_CAP];
    int argc;
    Arg args[MAX_ARGS];
} ParsedLine;

typedef struct {
    char id[ID_CAP];
    char owner[ID_CAP];
    int terrain;
    int64_t income;
    int64_t troops;
    int64_t defense;
    int64_t fort;
    int64_t develop;
    int64_t gold;
} Territory;

typedef struct {
    Territory items[MAX_TERRITORIES];
    int count;
} Registry;

typedef struct {
    int64_t turn;
    int count;
    Territory *items;
} JournalFrame;

typedef struct {
    JournalFrame frames[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
    int64_t turn;
} OperationEngine;

typedef struct {
    char owner[ID_CAP];
    int64_t territories;
    int64_t troops;
    int64_t income;
    int64_t gold;
    int64_t defense;
    int64_t fort;
    int64_t develop;
} OwnerTotal;

typedef struct {
    OwnerTotal total;
    int64_t score;
} OwnerScore;

const char *status_name(StatusCode code);
StatusCode lex_parse_line(const char *text, ParsedLine *line);
int lex_find_arg(const ParsedLine *line, const char *key);
StatusCode lex_decode_int(const char *value, int64_t low, int64_t high,
                          int64_t *out);
StatusCode lex_optional_int(const ParsedLine *line, const char *key,
                            int64_t fallback, int64_t low, int64_t high,
                            int64_t *out);
StatusCode lex_required_int(const ParsedLine *line, const char *key,
                            int64_t low, int64_t high, int64_t *out);
StatusCode lex_text_arg(const ParsedLine *line, const char *key,
                        char *out, size_t capacity);
StatusCode lex_allow_only(const ParsedLine *line,
                          const char *const *allowed, int allowed_count);

int dom_terrain_index(const char *name);
const char *dom_terrain_name(int index);
int64_t dom_defense_bp(int terrain);
int64_t dom_train_cost(int terrain);
int64_t dom_combat_defense(const Territory *territory);
StatusCode dom_build_territory(const ParsedLine *line, Territory *out);

void reg_init(Registry *registry);
void reg_clear(Registry *registry);
int reg_find(const Registry *registry, const char *id);
int reg_count(const Registry *registry);
StatusCode reg_add(Registry *registry, const Territory *territory);
Territory *reg_require(Registry *registry, const char *id);
const Territory *reg_require_const(const Registry *registry, const char *id);
int reg_copy_items(const Registry *registry, Territory **out);
void reg_restore(Registry *registry, const Territory *items, int count);
int reg_owner_totals(const Registry *registry, OwnerTotal *out, int capacity);

StatusCode jrn_capture(Journal *journal, const Registry *registry,
                       int64_t turn);
StatusCode jrn_undo(Journal *journal, int n, JournalFrame *restored);
void jrn_free_frame(JournalFrame *frame);
void jrn_clear(Journal *journal);

StatusCode ops_engine_init(OperationEngine *engine);
void ops_engine_dispose(OperationEngine *engine);
StatusCode ops_init(OperationEngine *engine, const ParsedLine *line);
StatusCode ops_register(OperationEngine *engine, const ParsedLine *line);
StatusCode ops_mobilize(OperationEngine *engine, const ParsedLine *line);
StatusCode ops_march(OperationEngine *engine, const ParsedLine *line);
StatusCode ops_rollback(OperationEngine *engine, const ParsedLine *line);
StatusCode ops_inspect(OperationEngine *engine, const ParsedLine *line,
                       const Territory **out);

StatusCode srch_filter(const Registry *registry, const ParsedLine *line,
                       Territory *rows, int *out_count);
StatusCode srch_leaderboard(const OwnerTotal *totals, int total_count,
                            const ParsedLine *line, OwnerScore *rows,
                            int *out_count);

void met_print_inspect(const Territory *territory);
void met_print_filter(const Territory *rows, int count);
void met_print_leaderboard(const OwnerScore *rows, int count);
void met_print_stats(const Registry *registry, int owner_count);

#endif
