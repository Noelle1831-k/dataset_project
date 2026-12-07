#ifndef LASER_COMMON_H
#define LASER_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ENEMIES 64
#define MAX_SNAPSHOTS 32
#define MAX_NOTES 40
#define MAX_TOKENS 10
#define TOKEN_LEN 32
#define LINE_LEN 160
#define RESULT_LINES 2048
typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_EXISTS, ST_LIMIT } StatusCode;
typedef struct { char ident[24]; int hp, max_hp, armor, lane, speed, distance; } Enemy;
typedef struct {
 char sector[24]; int difficulty; bool initialized; bool game_over; int tick;
 int hull, barrier, charges, laser, shield_level, score;
 int kills, breaches, shots, hits, damage, undo_ops, total_spawned, total_removed, deflects, salvage;
 Enemy enemies[MAX_ENEMIES]; int enemy_count;
} State;
typedef struct { State snapshots[MAX_SNAPSHOTS]; int count; char notes[MAX_NOTES][LINE_LEN]; int note_count; } Journal;
typedef struct { bool ok; char error[LINE_LEN]; char lines[RESULT_LINES][LINE_LEN]; int count; bool stop; } Result;
typedef struct { int lane, count, nearest, pressure; } LaneRow;
typedef struct { bool ok; int value; char error[LINE_LEN]; } Decoded;

int lex_tokenize(const char *line, char tokens[][TOKEN_LEN], int limit);
bool lex_int(const char *text, int low, int high, const char *label, Decoded *out);
bool lex_name(const char *text);
bool lex_need(char tokens[][TOKEN_LEN], int got, int want, const char *usage, char *error);
bool lex_upper(const char *text, const char *const *allowed, int count, char *word, char *error);
Enemy dom_make(const char *ident, int hp, int armor, int lane, int speed);
State dom_reset(const char *sector, int difficulty);
void dom_apply_salvage(State *state);
int dom_absorb(State *state, int raw);
bool dom_active(const State *state);
int reg_find(const State *state, const char *ident);
StatusCode reg_add(State *state, const Enemy *enemy, char *error);
bool reg_remove(State *state, const char *ident, Enemy *removed);
void reg_ordered(const State *state, Enemy *rows, int *count);
void reg_lanes(const State *state, LaneRow *rows);
void ops_spawn(State *state, const char *ident, int hp, int armor, int lane, int speed, Result *result);
void ops_fire(State *state, const char *ident, int power, bool focus, Result *result);
void ops_shield(State *state, const char *mode, int amount, Result *result);
void ops_tick(State *state, int count, Result *result);
void jrn_push(Journal *journal, const State *state);
int jrn_rollback(Journal *journal, State *state, int count);
void jrn_note(Journal *journal, const char *text);
void jrn_recent(Journal *journal, Result *result, int limit);
bool srch_fragile(const Enemy *enemy);
int srch_median(int *values, int count);
int srch_top_threat(const State *state);
int srch_pressure(const State *state);
void met_state(const State *state, char *out);
void met_score(const State *state, char *out);
void met_stats(const State *state, char *out);
void met_lanes(const State *state, Result *result);
void app_dispatch(State *state, Journal *journal, char tokens[][TOKEN_LEN], int count, Result *result);
#endif
