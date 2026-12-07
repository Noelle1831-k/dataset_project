#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TERRITORIES 64
#define HISTORY_LIMIT 64
#define MAX_TOKENS 16
#define TOKEN_LEN 32
#define OUT_SIZE 8192
#define RECRUIT_COST 5
#define DEVELOP_BASE 40
#define MAX_LEVEL 3
#define ATTACK_POWER 3
#define DEFENCE_POWER 2
#define FORTIFICATION 10
#define NEUTRAL_GROWTH 2

typedef struct {
    int owner;
    int garrison;
    int level;
    int value;
} Territory;

typedef struct {
    int gold;
    int turn;
    char name[TOKEN_LEN];
    Territory cells[MAX_TERRITORIES];
} Snapshot;

typedef struct {
    int n;
    int gold;
    int turn;
    Territory terr[MAX_TERRITORIES];
    int hist_count;
    Snapshot hist[HISTORY_LIMIT];
} Game;

typedef struct {
    int count;
    char words[MAX_TOKENS][TOKEN_LEN];
} Tokens;

void tokenize(const char *line, Tokens *tokens);
bool parse_int_strict(const char *token, int *out);
bool arg_numbers(const Tokens *tokens, int count, int *out, const char **code);
void error_line(const char *code, char *out);

Territory make_territory(int index);
void init_game(Game *game, int count, int gold);
bool valid_tid(const Game *game, int tid);
bool adjacent(const Game *game, int left, int right);
void snapshot_of(const Game *game, const char *name, Snapshot *out);
void restore(Game *game, const Snapshot *saved);
int owned_count(const Game *game);
int owned_sum(const Game *game, int field);

void record(Game *game, const char *name);
int depth(const Game *game);
bool undo(Game *game, char *name);
void clear_history(Game *game);

void recruit(Game *game, int tid, int units, char *out);
void develop(Game *game, int tid, char *out);
void move_army(Game *game, int src, int dst, int units, char *out);
void attack(Game *game, int src, int dst, int units, char *out);
void step(Game *game, char *out);

void state_text(const Game *game, int tid, char *out);
void owner_lines(const Game *game, int owner, char *out);
int territory_score(const Territory *territory);
void rank_lines(const Game *game, int limit, char *out);
int income_of(const Game *game);
void stats_text(const Game *game, char *out);
int score_value(const Game *game);
void score_line(const Game *game, char *out);

#endif
