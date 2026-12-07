#ifndef P301_COMMON_H
#define P301_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ALIENS 20
#define MAX_ARGS 6
#define MAX_TEXT 64

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_SYNTAX,
    ST_CMD,
    ST_RANGE,
    ST_STATE,
    ST_NOT_FOUND,
    ST_DEAD,
    ST_LIMIT,
    ST_BOUNDS,
    ST_EMPTY
} StatusCode;

typedef enum { KIND_SCOUT = 0, KIND_DRONE, KIND_TANK } AlienKind;

typedef struct {
    int width;
    int wave;
    int tick;
    int score;
    int ship_x;
    int shields;
    bool initialized;
    bool game_over;
} GameState;

typedef struct {
    int aid;
    AlienKind kind;
    int x;
    int hp;
    int max_hp;
    int points;
    bool alive;
} Alien;

typedef struct {
    Alien items[MAX_ALIENS];
    int count;
    int next_id;
} Registry;

typedef struct {
    GameState state;
    Alien rows[MAX_ALIENS];
    int row_count;
    int next_id;
} Frame;

typedef struct {
    Frame *frames;
    int count;
    int capacity;
} Journal;

typedef struct {
    GameState state;
    Registry registry;
    Journal journal;
} OperationEngine;

typedef struct {
    char command[MAX_TEXT];
    char keys[MAX_ARGS][MAX_TEXT];
    char values[MAX_ARGS][MAX_TEXT];
    int count;
} Request;

StatusCode lex_decode(const char *line, Request *request);
StatusCode lex_int(const Request *request, const char *key,
                   int64_t low, int64_t high, int64_t *value);
StatusCode lex_text(const Request *request, const char *key,
                    const char *const *allowed, int count, char *out);
StatusCode lex_ensure(const Request *request, const char *const *allowed, int count);
const char *lex_status_name(StatusCode status);

void dom_kind_name(AlienKind kind, char *out, size_t cap);
int dom_kind_speed(AlienKind kind);
int dom_kind_points(AlienKind kind);
bool dom_kind_parse(const char *text, AlienKind *kind);
Alien dom_build_alien(int aid, AlienKind kind, int x, int hp);
bool dom_damage(Alien *alien, int amount);
void dom_state_header(const GameState *state, int alive, int total,
                      char *out, size_t cap);
void dom_alien_line(const Alien *alien, char *out, size_t cap);

void reg_reset(Registry *registry);
void reg_add(Registry *registry, const Alien *alien);
Alien *reg_get(Registry *registry, int aid);
void reg_sorted(Registry *registry, Alien *out, int *count);
int reg_alive_count(const Registry *registry);
int reg_hp_total(const Registry *registry);

void jrn_reset(Journal *journal, const Frame *frame);
StatusCode jrn_capture(Journal *journal, const Frame *frame);
bool jrn_rollback(Journal *journal, int steps, Frame *restored);
void jrn_free(Journal *journal);

StatusCode ops_initialize(OperationEngine *engine, int width, int shields);
StatusCode ops_spawn(OperationEngine *engine, AlienKind kind, int x, int hp);
StatusCode ops_move(OperationEngine *engine, int delta);
StatusCode ops_fire(OperationEngine *engine, int aid);
StatusCode ops_step(OperationEngine *engine, int count);
StatusCode ops_rollback(OperationEngine *engine, int steps);
StatusCode ops_report(OperationEngine *engine, const char *view,
                      const char *kind, int limit);

void srch_filter(const Alien *rows, int count, const char *kind,
                 Alien *out, int *out_count);
void srch_top(const Alien *rows, int count, int limit,
              Alien *out, int *out_count);

int64_t met_mean_bp(int64_t total, int64_t count);
int met_median(int *values, int count);
void met_describe(const Alien *rows, int count, const Registry *registry,
                  char *out, size_t cap);

#endif
