#ifndef APP_H
#define APP_H

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DRIVERS 16
#define MAX_SNAPSHOTS 32
#define MAX_TOKENS 8
#define TOKEN_LEN 32
#define OUT_CAP 4096
#define NO_TIME (-1)
#define DEFAULT_RANK_LIMIT 64

typedef struct {
    char text[OUT_CAP];
    size_t len;
} Buffer;

typedef struct {
    char items[MAX_TOKENS][TOKEN_LEN];
    int count;
} Tokens;

typedef struct {
    char id[8];
    int base_ms;
    int hazard_bp;
} TrackRow;

typedef struct {
    char id[8];
    int pace;
    int power;
    int capacity;
} VehicleRow;

typedef struct {
    char id[24];
    char vehicle[8];
    int skill;
    int consistency;
    int boost;
    int runs;
    int best_total;
    int best_lap;
    int clean_laps;
} Driver;

typedef struct {
    char track[12];
    int laps;
    Driver drivers[MAX_DRIVERS];
    int count;
} State;

typedef struct {
    State stack[MAX_SNAPSHOTS];
    int depth;
} History;

typedef struct {
    State state;
    History history;
} Garage;

typedef struct {
    int total;
    int best;
    int clean;
    int energy;
} SimResult;

typedef struct {
    int total;
    char id[24];
    int lap;
} RankRow;

/* parser.c: buffer assembly plus token and scalar validation. */
void buf_reset(Buffer *buf);
void buf_add(Buffer *buf, const char *text);
void buf_addf(Buffer *buf, const char *fmt, ...);
void tokenize(const char *line, Tokens *tokens);
bool parse_int(const char *text, int low, int high, int *out);
bool parse_id(const char *text, size_t limit, char *out, size_t cap);
bool parse_track(const char *text);
bool parse_vehicle(const char *text);

/* store.c: catalogs and fixed-capacity driver table. */
void store_init(Garage *garage);
bool store_track(const char *name, TrackRow *out);
bool store_vehicle(const char *name, VehicleRow *out);
Driver store_new_driver(const char *id, const char *vehicle, int skill,
                        int consistency);
int store_find(const Garage *garage, const char *id);
bool store_add(Garage *garage, const Driver *drv);
bool store_remove(Garage *garage, const char *id);

/* history.c: bounded snapshot stack. */
void history_push(Garage *garage);
void history_undo(Garage *garage, Buffer *out);

/* mutations.c: state transitions and lap simulation. */
void do_init(Garage *garage, const Tokens *tokens, Buffer *out);
void do_add(Garage *garage, const Tokens *tokens, Buffer *out);
void do_tune(Garage *garage, const Tokens *tokens, Buffer *out);
void do_boost(Garage *garage, const Tokens *tokens, Buffer *out);
void do_run(Garage *garage, const Tokens *tokens, Buffer *out);
void do_drop(Garage *garage, const Tokens *tokens, Buffer *out);
SimResult simulate_laps(const TrackRow *track, const VehicleRow *row,
                        const Driver *drv, int laps);

/* query.c, ranking.c and analytics.c: read-only reporting. */
void do_query(const Garage *garage, const Tokens *tokens, Buffer *out);
void do_rank(const Garage *garage, const Tokens *tokens, Buffer *out);
void do_stats(const Garage *garage, const Tokens *tokens, Buffer *out);

#endif
