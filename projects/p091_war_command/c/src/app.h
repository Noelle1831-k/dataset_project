#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 48
#define MAX_TERR 6
#define MAX_UNDO 32
#define MAX_ID 16
#define MAX_NAME 24
#define MAX_TOKEN 24
#define MAX_ARGS 8
#define MAX_INT_ARG 1000000000LL

typedef struct {
    char id[MAX_ID];
    char type[4];
    char terr[MAX_NAME];
    long long count;
} Unit;

typedef struct {
    char name[MAX_NAME];
    long long defense;
    long long base;
    int owned;
} Terr;

typedef struct {
    int inited;
    long long gold;
    long long cap;
    Unit units[MAX_UNITS];
    int unit_count;
    Terr terrs[MAX_TERR];
    int terr_count;
} State;

typedef struct {
    State snapshots[MAX_UNDO];
    int len;
} History;

typedef struct {
    State cur;
    History hist;
} Game;

typedef struct {
    char *data;
    int len;
    int cap;
} OutBuf;

/* parser.c */
int tokenize_line(const char *line, char tokens[MAX_ARGS][MAX_TOKEN]);
int parse_integer(const char *token, long long *value);
int parse_non_negative(const char *token, long long *value);
int valid_id(const char *token);
const char *canonical_type(const char *token);
const char *err_line(const char *code);
void out_init(OutBuf *out, char *storage, int cap);
void out_emit(OutBuf *out, const char *line);
void out_format(OutBuf *out, const char *fmt, ...);

/* store.c */
void state_init_empty(State *state);
void state_init_new(State *state, long long gold, long long cap);
int find_unit(const State *state, const char *id);
Terr *find_terr(State *state, const char *name);
int terr_exists(const State *state, const char *name);
long long unit_cost(const char *type);
long long unit_supply(const char *type);
long long unit_attack(const char *type);
long long unit_power(const Unit *unit);
long long supply_used(const State *state);
long long owned_count(const State *state);
void remove_unit(State *state, int index);

/* history.c */
void history_push(Game *game);
int history_depth(const Game *game);
void history_clear(Game *game);
void history_undo(Game *game, OutBuf *out);

/* mutations.c */
void cmd_init(Game *game, long long gold, long long cap, OutBuf *out);
void cmd_recruit(Game *game, const char *id, const char *type,
                 const char *count_token, OutBuf *out);
void cmd_deploy(Game *game, const char *id, const char *terr_name, OutBuf *out);
void cmd_attack(Game *game, const char *id, const char *terr_name, OutBuf *out);
void cmd_disband(Game *game, const char *id, OutBuf *out);

/* query.c */
int query_collect(const State *state, int filtered, const char *terr_name,
                  const Unit *pool[MAX_UNITS]);
const Unit *query_strongest(const State *state, int filtered,
                            const char *terr_name);

/* ranking.c */
void rank_units(const State *state, long long limit, int filtered,
                const char *terr_name, OutBuf *out);

/* analytics.c */
void stats_report(const State *state, OutBuf *out);

/* main.c */
void handle_command(Game *game, char tokens[MAX_ARGS][MAX_TOKEN], int ntok,
                    OutBuf *out);

#endif
