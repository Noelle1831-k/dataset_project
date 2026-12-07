#ifndef FANTASY_PET_APP_H
#define FANTASY_PET_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PETS 100
#define MAX_HISTORY 100
#define MAX_TOKEN 64
#define MAX_TOKENS 12
#define MAX_LINE 256

typedef struct Pet {
    char pet_id[17];
    char species[12];
    int power;
    int speed;
    int wisdom;
    int fly;
    int race;
    int battle;
    int energy;
    int wins;
    int losses;
} Pet;

typedef struct Snapshot {
    Pet pets[MAX_PETS];
    int count;
} Snapshot;

typedef struct Game {
    Pet pets[MAX_PETS];
    int count;
    Snapshot history[MAX_HISTORY];
    int history_count;
} Game;

int tokenize_line(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
int parse_id(const char *token, char *value);
int parse_integer(const char *token, int low, int high, int *value);
int parse_species(const char *token, bool allow_all, char *value);
int parse_skill(const char *token, char *value);
void command_upper(const char *token, char *value, size_t capacity);

void game_init(Game *game);
Pet *game_find(Game *game, const char *pet_id);
bool game_has_room(const Game *game);
Pet *game_new(Game *game);
int game_collect(Game *game, Pet **items);
int game_capture(const Game *game, Snapshot *snapshot);
void game_restore(Game *game, const Snapshot *snapshot);

int overall_score(const Pet *pet);
int contest_score(const Pet *pet, const char *mode);
void rank_pets(Pet **items, int count);
void contest_winner(const Pet *first, const Pet *second, const char *mode,
                    char *winner_id, char *loser_id,
                    int *first_score, int *second_score);

int history_available(const Game *game);
int history_record(Game *game);
bool history_can_undo(const Game *game, int steps);
bool history_undo(Game *game, int steps);

void format_pet(const Pet *pet, char *out, size_t capacity);
int select_pets(Game *game, const char *species, int minimum,
                bool use_minimum, Pet **chosen);
int run_query(Game *game, char args[][MAX_TOKEN], int nargs,
              char out[][MAX_LINE], int max_lines);

void add_pet(Game *game, char args[][MAX_TOKEN], int nargs,
             char *out, size_t capacity);
void train_pet(Game *game, char args[][MAX_TOKEN], int nargs,
               char *out, size_t capacity);
void run_contest(Game *game, char args[][MAX_TOKEN], int nargs,
                 char *out, size_t capacity);
void run_tournament(Game *game, char args[][MAX_TOKEN], int nargs,
                    char *out, size_t capacity);

int median_value(int *values, int count);
void summarize(Pet **pets, int count, char *out, size_t capacity);
int run_stats(Game *game, char args[][MAX_TOKEN], int nargs,
              char out[][MAX_LINE], int max_lines);

#endif
