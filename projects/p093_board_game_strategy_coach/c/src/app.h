#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>

#define MAX_PLAYERS 8
#define MAX_HISTORY 400
#define MAX_LINE 600
#define MAX_TOKENS 8
#define MAX_TOKEN 24
#define MAX_PID 16
#define MAX_OUT_LINES 32
#define MAX_OUT_TEXT 200

typedef struct {
    char pid[MAX_PID];
    int coins;
    int wood;
    int stone;
    int vp;
} Player;

typedef struct {
    int kind;
    char pid[MAX_PID];
    int coins;
    int wood;
    int stone;
    int vp;
} UndoEntry;

typedef struct {
    int ready;
    int count;
    Player players[MAX_PLAYERS];
    UndoEntry history[MAX_HISTORY];
    int history_len;
    long long moves;
    long long undos;
    long long sets;
    int action_counts[4];
} Game;

typedef struct {
    char lines[MAX_OUT_LINES][MAX_OUT_TEXT];
    int count;
} Out;

void out_add(Out *out, const char *text);
void out_format(Out *out, const char *format, ...);

int split_line(char *line, char *tokens[], int max_tokens);
int is_digit_text(const char *text);
int parse_int(const char *token, int low, int high, int *out);
int parse_pid(const char *token, char *out);
void upper_token(char *token);
void lower_token(char *token);
int arity(int ntok, int expected);

void game_reset(Game *game);
void game_begin(Game *game, int count);
Player *game_find(Game *game, const char *pid);
void game_record(Game *game, const UndoEntry *entry);
int score_of(const Player *player);
int player_field(const Player *player, const char *field, int *out);
const char *action_name(int index);
int action_index(const char *name);
int is_field(const char *name);
int is_action(const char *name);

void cmd_init(Game *game, char *tokens[], int ntok, Out *out);
void cmd_set(Game *game, char *tokens[], int ntok, Out *out);
void cmd_move(Game *game, char *tokens[], int ntok, Out *out);
int affordable(const Player *player, const char *action);
int can_pay(const Player *player, const char *action, int amount);
void apply_action(Player *player, const char *action, int amount);

int history_depth(const Game *game);
int replay_one(Game *game);
void cmd_undo(Game *game, char *tokens[], int ntok, Out *out);

int numeric_key(const Player *player);
int compare_int(int left, const char *op, int right);
void cmd_query(Game *game, char *tokens[], int ntok, Out *out);

int rank_less(const Player *left, const Player *right);
int ranked_order(const Game *game, int *order);
void cmd_state(Game *game, char *tokens[], int ntok, Out *out);

int project_delta(const char *action, int amount);
void best_plan(const Player *player, int cap, char *action_out, int *amount, int *delta);
int median_value(int *values, int count);
void cmd_eval(Game *game, char *tokens[], int ntok, Out *out);
void cmd_stats(Game *game, char *tokens[], int ntok, Out *out);

#endif
