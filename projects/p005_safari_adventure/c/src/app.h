#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ANIMALS 64
#define MAX_HISTORY 128
#define MAX_TOKENS 8
#define MAX_TOKEN_LEN 64

typedef struct Animal {
    char id[32];
    char species[32];
    char habitat[16];
    int rarity;
    int points;
    int tracked;
    int distance;
    int photos;
    int best_quality;
    int score;
} Animal;

typedef struct Snapshot {
    char terrain[16];
    int day;
    int water;
    int supplies;
    int animal_count;
    Animal animals[MAX_ANIMALS];
} Snapshot;

typedef struct Engine {
    int initialized;
    char terrain[16];
    int day;
    int water;
    int supplies;
    int animal_count;
    Animal animals[MAX_ANIMALS];
    int history_count;
    Snapshot history[MAX_HISTORY];
} Engine;

void init_engine(Engine *engine);
void reset_state(Engine *engine);
Animal *find_animal(Engine *engine, const char *id);
const Animal *find_const_animal(const Engine *engine, const char *id);
void add_animal(Engine *engine, const Animal *animal);
int remove_animal(Engine *engine, const char *id);
int sorted_animals(const Engine *engine, Animal *out, int cap);
int tracked_count(const Engine *engine);
int total_score(const Engine *engine);
void clone_snapshot(const Engine *engine, Snapshot *snap);
void restore_snapshot(Engine *engine, const Snapshot *snap);

int tokenize(const char *line, char tokens[][MAX_TOKEN_LEN], int max_tokens);
bool parse_int(const char *token, int *value);
bool in_range(int value, int low, int high);
bool valid_terrain(const char *token);
bool valid_word(const char *token, int max_len, bool dash);
void copy_text(char *dest, size_t cap, const char *source);

void cmd_init(Engine *engine, char tokens[][MAX_TOKEN_LEN], int count);
void cmd_add(Engine *engine, char tokens[][MAX_TOKEN_LEN], int count);
void cmd_track(Engine *engine, char tokens[][MAX_TOKEN_LEN], int count);
void cmd_photo(Engine *engine, char tokens[][MAX_TOKEN_LEN], int count);
void cmd_remove(Engine *engine, char tokens[][MAX_TOKEN_LEN], int count);

void push_snapshot(Engine *engine);
int history_depth(const Engine *engine);
void cmd_undo(Engine *engine, char tokens[][MAX_TOKEN_LEN], int count);

void print_animal(const Animal *animal);
void query_state(const Engine *engine);
void query_list(const Engine *engine, const char *habitat, const char *mode);
void query_rank(const Engine *engine, int limit);
void cmd_query(Engine *engine, char tokens[][MAX_TOKEN_LEN], int count);

int rank_animals(const Engine *engine, Animal *out, int limit);
int best_score(const Engine *engine);

int median_value(int *scores, int count);
const char *common_habitat(const Engine *engine);
void cmd_stats(const Engine *engine);

#endif
