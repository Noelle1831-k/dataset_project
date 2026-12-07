#ifndef APP_H
#define APP_H

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 64
#define MAX_HISTORY 128
#define ID_LEN 16
#define LABEL_LEN 16
#define OUT_CAP 8192

typedef struct {
    char id[ID_LEN + 1];
    char team;
    int hp;
    int atk;
    int def;
    int spd;
} Character;

typedef struct {
    Character chars[MAX_CHARS];
    int count;
    int turn;
} Battle;

typedef struct {
    Battle battle;
    char label[LABEL_LEN];
} Snapshot;

typedef struct {
    Snapshot entries[MAX_HISTORY];
    int count;
} History;

typedef struct {
    char id[ID_LEN + 1];
    char team;
    int hp;
    int atk;
    int def;
    int spd;
} AddArgs;

typedef struct {
    char id[ID_LEN + 1];
    char field[8];
    int is_team;
    int number;
    char team;
} UpdateArgs;

typedef struct {
    char team[4];
    char status[8];
} QueryArgs;

int tokenize_line(char *line, char **tokens, int max_tokens);
int valid_id(const char *text);
int parse_int_strict(const char *text, int low, int high, int *out);
int parse_team(const char *text, int allow_all, char *out);
int parse_status(const char *text, char *out);
const char *parse_add_args(char **tokens, int count, AddArgs *out);
const char *parse_update_args(char **tokens, int count, UpdateArgs *out);
const char *parse_query_args(char **tokens, int count, QueryArgs *out);
const char *parse_rank_args(char **tokens, int count, int *out);
const char *parse_stats_args(char **tokens, int count, char *out);

void battle_init(Battle *battle);
int battle_find(const Battle *battle, const char *id);
int battle_add(Battle *battle, const Character *unit);
void battle_remove(Battle *battle, int index);
int battle_living(const Battle *battle, char team);
void battle_clone(Battle *dest, const Battle *source);
void battle_restore(Battle *battle, const Battle *snapshot);
int character_power(const Character *unit);

void history_init(History *history);
void history_record(History *history, const Battle *battle, const char *label);
int history_pop(History *history, Snapshot *out);

const char *add_character(Battle *battle, History *history,
                          char **tokens, int count, char *out, size_t cap);
const char *update_character(Battle *battle, History *history,
                             char **tokens, int count, char *out, size_t cap);
const char *delete_character(Battle *battle, History *history,
                             char **tokens, int count, char *out, size_t cap);
const char *step_battle(Battle *battle, History *history,
                        char **tokens, int count, char *out, size_t cap);
const char *undo_command(Battle *battle, History *history,
                         char **tokens, int count, char *out, size_t cap);
const char *run_query(const Battle *battle, char **tokens, int count,
                      char *out, size_t cap);
const char *run_rank(const Battle *battle, char **tokens, int count,
                     char *out, size_t cap);
const char *run_stats(const Battle *battle, char **tokens, int count,
                      char *out, size_t cap);

#endif
