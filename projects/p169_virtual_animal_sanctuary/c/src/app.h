#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ANIMALS 50
#define MAX_HISTORY 16
#define MAX_TOKEN 32
#define MAX_TOKENS 8
#define OUTPUT_CAP 8192

typedef struct {
    char id[MAX_TOKEN];
    char species[16];
    char zone;
    int age;
    int health;
    int food;
} Animal;

typedef struct {
    Animal animals[MAX_ANIMALS];
    int count;
    int food;
    int released;
    int steps;
    char label[32];
} Snapshot;

typedef struct {
    Animal animals[MAX_ANIMALS];
    int count;
    int capacity;
    int food;
    int released;
    int steps;
    int initialized;
    int history_count;
    Snapshot history[MAX_HISTORY];
} State;

typedef struct {
    int score;
    char id[MAX_TOKEN];
} Ranked;

void buf_reset(char *out);
void buf_add(char *out, size_t cap, const char *text);
void buf_add_int(char *out, size_t cap, int value);

int tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
int parse_int(const char *token, int *value);
int parse_range(const char *token, int low, int high, int *value);
int valid_id(const char *token);
int parse_species(const char *token);
const char *species_name(int index);
int species_count(void);
int parse_zone(const char *token);

State new_state(void);
State init_state(int capacity, int food);
int find_index(const State *state, const char *animal_id);
Animal *find_animal(State *state, const char *animal_id);
int add_animal(State *state, const Animal *animal);
int remove_animal(State *state, int index, Animal *removed);
Snapshot snapshot(const State *state);
void restore(State *state, const Snapshot *record);
int count_animals(const State *state);

void record(State *state, const char *label);
void undo(State *state, char *out, size_t cap);
int depth(const State *state);
const char *last_label(const State *state);

int clamp_value(int value, int low, int high);
void rescue(State *state, char tokens[][MAX_TOKEN], int ntok, char *out, size_t cap);
void care(State *state, char tokens[][MAX_TOKEN], int ntok, char *out, size_t cap);
void move_animal(State *state, char tokens[][MAX_TOKEN], int ntok, char *out, size_t cap);
void release_animal(State *state, char tokens[][MAX_TOKEN], int ntok, char *out, size_t cap);

int matches_zone(const Animal *animal, char zone);
int collect(const State *state, char zone, int *indexes);
void list_animals(State *state, char tokens[][MAX_TOKEN], int ntok, char *out, size_t cap);
int zone_count(const State *state, char zone);
int healthy_count(const State *state, int threshold);
int population(const State *state);

int wellness(const Animal *animal);
int score_all(const State *state, Ranked *ranked);
void top(State *state, char tokens[][MAX_TOKEN], int ntok, char *out, size_t cap);

int average(int total, int count);
char dominant_zone(const State *state);
void stats(State *state, char tokens[][MAX_TOKEN], int ntok, char *out, size_t cap);

#endif
