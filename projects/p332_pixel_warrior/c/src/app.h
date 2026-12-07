#ifndef P332_APP_H
#define P332_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENEMIES 200
#define MAX_LEVEL 5
#define MAX_WAVES 20
#define HISTORY_LIMIT 1024
#define START_ATK 5
#define START_COINS 200
#define MAX_TOKENS 10
#define TOKEN_LEN 64
#define VERB_LEN 12

typedef struct {
    char id[32];
    char type[8];
    int hp;
    int max_hp;
    int atk;
    int wave;
} Enemy;

typedef struct {
    int wave;
    int hp;
    int atk;
    int score;
    int coins;
    Enemy enemies[MAX_ENEMIES];
    int enemy_count;
    int weapons[3];
} Snapshot;

typedef struct {
    Snapshot snapshot;
    char verb[VERB_LEN];
} HistoryFrame;

typedef struct {
    bool started;
    int wave;
    int max_waves;
    int hp;
    int max_hp;
    int atk;
    int score;
    int coins;
    Enemy enemies[MAX_ENEMIES];
    int enemy_count;
    int weapons[3];
} Game;

typedef struct {
    HistoryFrame *frames;
    int count;
    int capacity;
} UndoLog;

typedef struct {
    int count;
    char items[MAX_TOKENS][TOKEN_LEN];
} Tokens;

void tokenize_line(const char *line, Tokens *tokens);
bool parse_int(const char *text, int *value);
bool in_range(int value, int low, int high);
bool valid_id(const char *text);

void game_clear(Game *game);
void game_init(Game *game, int max_waves, int hp);
const char *game_mode(const Game *game);
bool is_known_type(const char *type);
int type_base(const char *type);
int weapon_index(const char *name);
int find_index(const Game *game, const char *id);
Enemy *find_enemy(Game *game, const char *id);
bool add_enemy(Game *game, const Enemy *enemy);
bool remove_enemy_at(Game *game, int index);
void capture_state(const Game *game, Snapshot *snap);
void restore_state(Game *game, const Snapshot *snap);

void history_push(UndoLog *log, const Snapshot *snap, const char *verb);
bool history_pop(UndoLog *log, Snapshot *snap, char *verb);
int history_depth(const UndoLog *log);
void history_clear(UndoLog *log);
void history_free(UndoLog *log);

const char *spawn_enemy(Game *game, const Tokens *tokens);
const char *strike_enemy(Game *game, const Tokens *tokens);
const char *upgrade_weapon(Game *game, const Tokens *tokens);
const char *advance_wave(Game *game, const Tokens *tokens);

int collect_enemies(const Game *game, int wave, Enemy *out, int limit);
void order_for_listing(Enemy *units, int count);
const char *list_enemies(const Game *game, const Tokens *tokens);

int threat_of(const Enemy *enemy);
bool rank_before(const Enemy *left, const Enemy *right);
const char *top_enemies(const Game *game, const Tokens *tokens);

int total_hp(const Game *game);
int total_atk(const Game *game);
int max_threat(const Game *game);
int median_hp(const Game *game);
int weapon_total(const Game *game);
void print_state(const Game *game, int depth);
void print_stats(const Game *game, int depth);

#endif
