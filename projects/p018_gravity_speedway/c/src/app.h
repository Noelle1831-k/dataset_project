#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VEHICLES 128
#define MAX_HAZARDS 256
#define UNDO_LIMIT 64
#define SPEED_CAP 5000
#define RANK_LIMIT 1000
#define ID_MAX 16
#define TOKEN_MAX 64
#define TOKEN_COUNT 12
#define LINE_MAX_LEN 256
#define LINE_COUNT 160

typedef struct Vehicle {
    char id[24];
    int accel;
    int handling;
    int mass;
    int pos;
    int speed;
    int energy;
    int spins;
    int finish_tick;
    char status[16];
} Vehicle;

typedef struct Snapshot {
    char label[16];
    int track_len;
    int base_energy;
    int tick;
    int total_steps;
    Vehicle vehicles[MAX_VEHICLES];
    int vehicle_count;
    int hazard_sector[MAX_HAZARDS];
    int hazard_level[MAX_HAZARDS];
    int hazard_count;
} Snapshot;

typedef struct RaceState {
    bool initialized;
    int track_len;
    int base_energy;
    int tick;
    int total_steps;
    Vehicle vehicles[MAX_VEHICLES];
    int vehicle_count;
    int hazard_sector[MAX_HAZARDS];
    int hazard_level[MAX_HAZARDS];
    int hazard_count;
    Snapshot undo[UNDO_LIMIT];
    int undo_count;
} RaceState;

typedef struct Lines {
    char rows[LINE_COUNT][LINE_MAX_LEN];
    int count;
} Lines;

typedef struct RankRow {
    int score;
    int pos;
    int speed;
    char id[24];
} RankRow;

int tokenize_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
bool parse_int(const char *tok, int *out);
bool parse_id(const char *tok, char *out);
bool arity_ok(int count, int want);
int read_bounded(const char *tok, int lo, int hi, int *out, const char **err);
void emit_line(const char *text);
void lines_clear(Lines *out);
bool push_line(Lines *out, const char *text);

void reset_state(RaceState *state, int track_len, int energy);
int add_vehicle(RaceState *state, const char *vid, int accel, int handling, int mass);
Vehicle *find_vehicle(RaceState *state, const char *vid);
const Vehicle *find_vehicle_const(const RaceState *state, const char *vid);
int hazard_level(const RaceState *state, int sector);
void set_hazard(RaceState *state, int sector, int level);
void capture(RaceState *state, const char *label);
const char *restore(RaceState *state);
int sorted_ids(const RaceState *state, int ids[MAX_VEHICLES]);
int vehicle_score(const Vehicle *veh, int track_len);
int vehicle_count(const RaceState *state);
int hazard_count(const RaceState *state);

void apply_add(RaceState *state, int count, char tokens[][TOKEN_MAX], Lines *out);
void apply_hazard(RaceState *state, int count, char tokens[][TOKEN_MAX], Lines *out);
void apply_step(RaceState *state, int count, char tokens[][TOKEN_MAX], Lines *out);
void apply_score(RaceState *state, int count, char tokens[][TOKEN_MAX], Lines *out);

void record(RaceState *state, const char *label);
bool discard(RaceState *state);
int undo_depth(const RaceState *state);
void apply_undo(RaceState *state, int count, char tokens[][TOKEN_MAX], Lines *out);
const char *replay_label(const RaceState *state, int index);

void apply_query(RaceState *state, int count, char tokens[][TOKEN_MAX], Lines *out);
void list_rows(RaceState *state, Lines *out);
void apply_list(RaceState *state, int count, char tokens[][TOKEN_MAX], Lines *out);
void apply_track(RaceState *state, int count, char tokens[][TOKEN_MAX], Lines *out);

int ordered_rows(const RaceState *state, RankRow rows[MAX_VEHICLES]);
const char *leader_id(const RaceState *state);
void apply_rank(RaceState *state, int count, char tokens[][TOKEN_MAX], Lines *out);

int lower_median(const int *values, int count);
int mean_of(int total, int count);
int finished_count(const RaceState *state);
void apply_stats(RaceState *state, int count, char tokens[][TOKEN_MAX], Lines *out);

void do_init(RaceState *state, int count, char tokens[][TOKEN_MAX], Lines *out);
bool dispatch(RaceState *state, const char *line, Lines *out);

#endif
