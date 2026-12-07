#ifndef BATTLEZONE_APP_H
#define BATTLEZONE_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TANKS 200
#define MAX_POWERS 100
#define MAX_HISTORY 512
#define MIN_DIM 2
#define MAX_DIM 80
#define TOKEN_MAX 64
#define MAX_ARGS 9
#define ACTION_MAX 96
#define OUTPUT_MAX 16384

typedef struct {
    char id[25];
    char team[3];
    char type[3];
    int x;
    int y;
    int hp;
    int maxhp;
    int attack;
    int armor;
    int range;
    int ammo;
    int shield;
    int kills;
    int damage;
} Tank;

typedef struct {
    char id[25];
    int x;
    int y;
    char kind[6];
} Power;

typedef struct {
    int w;
    int h;
    int initialized;
    int tank_count;
    int power_count;
    int destroyed;
    int team_kills[2];
    int team_damage[2];
    Tank tanks[MAX_TANKS];
    Power powers[MAX_POWERS];
} World;

typedef struct {
    int len;
    World states[MAX_HISTORY];
    char actions[MAX_HISTORY][ACTION_MAX];
} History;

typedef struct {
    char command[16];
    int argc;
    char args[MAX_ARGS][TOKEN_MAX];
    int overflow;
} ParsedCommand;

typedef struct {
    int ok;
    char code[16];
    char text[OUTPUT_MAX];
} Result;

void copy_upper(const char *source, char *target, size_t cap);
int valid_id(const char *text);
int parse_bounded(const char *token, int low, int high, int *value);
int valid_team(const char *token);
int valid_type(const char *token);
int valid_kind(const char *token);
void parse_line(const char *line, ParsedCommand *parsed);
Result result_error(const char *code);
Result result_text(const char *text);

void world_init(World *state);
void world_reset(World *state, int width, int height);
int ensure_ready(const World *state);
int team_index(const char *team);
void make_tank(Tank *tank, const char *id, const char *team, int x, int y,
               const char *type);
void add_tank(World *state, const Tank *tank);
Tank *find_tank(World *state, const char *id);
void remove_tank(World *state, const char *id);
void add_power(World *state, const Power *power);
Power *find_power(World *state, const char *id);
void remove_power(World *state, const char *id);
Tank *tank_at(World *state, int x, int y, const char *ignore_id);
Power *power_at(World *state, int x, int y);
int team_alive(const World *state, const char *team);
int team_hp_total(const World *state);

Result init_arena(World *state, const ParsedCommand *command);
Result deploy(World *state, const ParsedCommand *command);
Result drop_power(World *state, const ParsedCommand *command);
void resolve_power(Tank *tank, const Power *power, char *suffix, size_t cap);
Result move_tank(World *state, const ParsedCommand *command);
Result fire_shot(World *state, const ParsedCommand *command);

void history_init(History *history);
void history_clear(History *history);
void history_record(History *history, const World *snapshot,
                    const char *action);
int history_replay(History *history, World *state, char *action, size_t cap);
int history_size(const History *history);

Result query_tank(World *state, const ParsedCommand *command);
int select_tanks(World *state, const char *team, const char *type,
                 Tank **chosen);

int parse_choice(const char *token, const char *const *choices, int count,
                 char *value);
int compare_tanks(const void *left, const void *right);
Result rank_tanks(World *state, const ParsedCommand *command);

const char *pick_top_team(const World *state);
Result arena_stats(World *state, const ParsedCommand *command);

void action_label(char *buffer, size_t cap, const char *command,
                  const ParsedCommand *parsed);
int handle_line(World *state, History *history, const char *line);

#endif
