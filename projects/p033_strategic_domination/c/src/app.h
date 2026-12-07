#ifndef APP_H
#define APP_H
#include <ctype.h>
#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    MAX_PROV = 200,
    MAX_HISTORY = 100,
    MAX_TOKEN = 64,
    MAX_TOKENS = 8,
    MAX_OUTPUT = 16384
};

typedef struct Province {
    int pid;
    char owner;
    int terrain;
    int garrison;
    int fort;
    int value;
} Province;

typedef struct GameState {
    int n;
    int gold;
    int manpower;
    int turns;
    Province provinces[MAX_PROV];
} GameState;

typedef struct History {
    GameState frames[MAX_HISTORY];
    int size;
} History;

extern const int ATK[3];
extern const int DEF[3];
extern const char *TERRAIN_NAMES[3];

int tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
int parse_uint(const char *text, int *value);
int require_arity(int count, int expected);
void uppercase(char *text);

int province_score(const Province *province);
char owner_name(const char *token);
int terrain_index(const char *token);
void make_province(Province *province, int pid);
void new_game(GameState *state, int n);
int valid_id(const GameState *state, int pid);
Province *get_province(GameState *state, int pid);

void recruit(GameState *state, History *history, int pid, int units,
             char *out, size_t cap);
void attack(GameState *state, History *history, int source_id, int target_id,
            int units, char *out, size_t cap);
void fortify(GameState *state, History *history, int pid, int points,
             char *out, size_t cap);

void clear_history(History *history);
void record_history(History *history, const GameState *state);
int undo_history(History *history, GameState *state);

void query_id(const GameState *state, int pid, char *out, size_t cap);
void dispatch_query(const GameState *state, char tokens[][MAX_TOKEN],
                    int count, char *out, size_t cap);

void rank_command(const GameState *state, int k, char *out, size_t cap);
void stats_command(const GameState *state, char *out, size_t cap);
void handle_command(GameState *state, History *history, const char *command,
                    char tokens[][MAX_TOKEN], int count, char *out, size_t cap);
int main(void);

#endif
