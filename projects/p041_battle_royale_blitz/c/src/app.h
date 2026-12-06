#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 8
#define TOKEN_LEN 64
#define MAX_ID 33
#define MAX_PLAYERS 1024
#define HIST_LIMIT 2000

typedef struct {
    char id[MAX_ID];
    char squad[MAX_ID];
    int x;
    int y;
    int hp;
    int kills;
    int weapon;
    int vest;
} Player;

typedef struct {
    Player *players;
    int count;
    int zw;
    int zh;
    int kills;
    int turns;
} Snapshot;

typedef struct {
    int n;
    int zw;
    int zh;
    Player players[MAX_PLAYERS];
    int count;
    Snapshot hist[HIST_LIMIT];
    int hist_count;
    int kills;
    int turns;
} Arena;

int split_line(const char *line, char tokens[][TOKEN_LEN], int max_tokens);
bool parse_int(const char *tok, int *out);
bool parse_id(const char *tok, char *out);
void to_upper(char *text);

void player_init(Player *p, const char *id, int x, int y, int hp, const char *squad);
Arena *arena_create(int n);
void arena_destroy(Arena *a);
bool in_bounds(const Arena *a, int x, int y);
bool in_zone(const Arena *a, int x, int y);
int clamp_int(int v, int lo, int hi);
Player *find_player(Arena *a, const char *id);
int count_alive(const Arena *a);
bool remove_player(Arena *a, const char *id);
int chebyshev(const Player *p, const Player *q);
int zone_damage(Arena *a, int dmg);

void record_state(Arena *a);
int history_depth(const Arena *a);
void do_undo(Arena *a, char tokens[][TOKEN_LEN], int ntok);

void do_spawn(Arena *a, char tokens[][TOKEN_LEN], int ntok);
void do_loot(Arena *a, char tokens[][TOKEN_LEN], int ntok);
void do_move(Arena *a, char tokens[][TOKEN_LEN], int ntok);
void do_zone(Arena *a, char tokens[][TOKEN_LEN], int ntok);
void do_attack(Arena *a, char tokens[][TOKEN_LEN], int ntok);
void do_squad(Arena *a, char tokens[][TOKEN_LEN], int ntok);

int collect_alive(const Arena *a, Player *out, int max);
int count_in_zone(const Arena *a);
int distinct_squads(const Player *players, int n);
int max_weapon(const Player *players, int n);

void do_rank(Arena *a, char tokens[][TOKEN_LEN], int ntok);
void do_stats(Arena *a);
void handle_init(Arena **arena_ptr, char tokens[][TOKEN_LEN], int ntok);
void route(Arena **arena_ptr, const char *name, char tokens[][TOKEN_LEN], int ntok);

#endif
