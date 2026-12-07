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

#define LEX_ARG_MAX 10
#define MAX_TOKENS 10
#define MAX_TOKEN_LEN 32
#define MAX_ID_LEN 12
#define MAX_ROOMS 128
#define JOURNAL_CAP 128

#define DEFAULT_MAXHP 100
#define DEFAULT_FOCUS 20
#define TIER_MIN 1
#define TIER_MAX 5
#define REWARD_MIN 10
#define REWARD_MAX 900
#define COST_MIN 1
#define COST_MAX 25
#define HINT_COST 3
#define HINT_MAX 5
#define PENALTY_STEP 25

typedef int64_t i64;

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_NOT_INIT,
    ST_ROOM_STATE,
    ST_FOCUS,
    ST_HINT_LIMIT,
    ST_ROLLBACK_RANGE,
    ST_DUPLICATE,
    ST_FULL,
    ST_SYNTAX
} StatusCode;

enum { ROOM_LOCKED = 0, ROOM_OPEN = 1, ROOM_SOLVED = 2 };

typedef struct {
    char keys[LEX_ARG_MAX][16];
    char vals[LEX_ARG_MAX][MAX_TOKEN_LEN + 1];
    int n;
} Args;

typedef struct {
    char id[MAX_ID_LEN + 1];
    i64 tier;
    i64 reward;
    i64 cost;
    i64 hints;
    i64 payout;
    int state;
} Room;

typedef struct {
    i64 maxhp;
    i64 focus_cap;
    i64 hp;
    i64 focus;
    i64 score;
    i64 turns;
    int initialized;
    int nrooms;
    Room rooms[MAX_ROOMS];
} GameState;

typedef struct {
    GameState slots[JOURNAL_CAP];
    int len;
} Journal;

typedef struct {
    i64 count;
    i64 mean_x100;
    i64 median;
    i64 p90;
    i64 maxv;
    i64 minv;
} Metrics;

char *lex_trim(char *text);
int lex_parse_line(const char *line, char *cmd, Args *args, char *err, size_t err_cap);
int lex_validate(const char *cmd, const Args *args, char *err, size_t err_cap);
int lex_int_value(const char *text, i64 *out);
int lex_valid_id(const char *text);
const char *lex_arg_str(const Args *args, const char *key);
i64 lex_arg_int(const Args *args, const char *key, i64 fallback);

const char *dom_state_name(int state);
int dom_make_room(const char *rid, i64 tier, i64 reward, i64 cost, Room *out);
i64 dom_payout(i64 reward, i64 hints);
i64 dom_clamp(i64 value, i64 low, i64 high);

void reg_reset(GameState *game, i64 maxhp, i64 focus);
int reg_is_full(const GameState *game);
int reg_add(GameState *game, const Room *room);
Room *reg_find(GameState *game, const char *rid);
void reg_counts(const GameState *game, i64 *solved, i64 *open_rooms, i64 *locked);

void jrn_clear(Journal *journal);
void jrn_record(Journal *journal, const GameState *game);
i64 jrn_available(const Journal *journal);
const GameState *jrn_read_back(const Journal *journal, i64 steps);
void jrn_discard(Journal *journal, i64 steps);
void jrn_rollback(GameState *game, Journal *journal, i64 n, char *out, size_t cap);

void ops_room(GameState *game, Journal *journal, const Args *args, char *out, size_t cap);
void ops_enter(GameState *game, Journal *journal, const Args *args, char *out, size_t cap);
void ops_hint(GameState *game, Journal *journal, const Args *args, char *out, size_t cap);
void ops_solve(GameState *game, Journal *journal, const Args *args, char *out, size_t cap);

int srch_matches(const Room *room, const Args *args);
int srch_select(const GameState *game, const Args *args, Room *out, int cap);

void met_compute(const i64 *values, int n, Metrics *metrics);
void met_render(const Metrics *metrics, char *out, size_t cap);
void met_row(const Room *room, char *out, size_t cap);
int met_filter(const Room *rooms, int n, char *out, size_t cap);
int met_stats(const GameState *game, char *out, size_t cap);

#endif
