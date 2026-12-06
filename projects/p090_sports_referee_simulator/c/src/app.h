#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 32
#define MAX_PLAYS 256
#define MAX_FOULS 256
#define MAX_HISTORY 512
#define MAX_NAME 16
#define MAX_TOKENS 8
#define MAX_TOKEN 64
#define MAX_OUT 40
#define MAX_LINE 256

typedef struct {
    char name[MAX_NAME + 1];
    int team;
    int pts;
    int fouls;
    int yellow;
    int ejected;
} Player;

typedef struct {
    int init;
    int sport;
    char teams[2][MAX_NAME + 1];
    int score[2];
    Player players[MAX_PLAYERS];
    int player_count;
    int play_log[MAX_PLAYS];
    int plays;
    int fouls;
} Match;

typedef struct {
    char kind[8];
    char player[MAX_NAME + 1];
    int team;
    int points;
    int ejected;
    int yellow_before;
} Record;

typedef struct {
    char lines[MAX_OUT][MAX_LINE];
    int count;
    int applied;
    Record record;
} Result;

int split_tokens(const char *line, char tokens[][MAX_TOKEN]);
void upper_word(const char *text, char *out);
int is_digits(const char *text);
int parse_int_strict(const char *text, int lo, int hi, int *out);
int valid_name(const char *text);

int sport_index(const char *name);
const char *sport_name(const Match *match);
void new_match(Match *match);
int team_index(const Match *match, const char *name);
int find_player(const Match *match, const char *name);
int add_player(Match *match, const char *name, int team);
int count_ejected(const Match *match);
int play_points(const Match *match);

void result_init(Result *result);
void result_add(Result *result, const char *text);

void do_score(Match *match, const char *team_name, const char *player_name,
              const char *points_text, Result *result);
void do_foul(Match *match, const char *team_name, const char *player_name,
             const char *severity_text, Result *result);

int history_depth(int depth);
int history_push(Record *stack, int depth, const Record *record);
void history_undo(Match *match, Record *stack, int *depth, Result *result);

void state_lines(const Match *match, int undo_depth, Result *result);
void team_lines(const Match *match, const char *name, Result *result);

void rank_lines(const Match *match, const char *text, Result *result);

void stats_lines(const Match *match, Result *result);

void init_command(const char tokens[][MAX_TOKEN], int count, Match *match, Result *result);
void dispatch(const char tokens[][MAX_TOKEN], int count, Match *match,
              Record *stack, int *depth, Result *result);

#endif
