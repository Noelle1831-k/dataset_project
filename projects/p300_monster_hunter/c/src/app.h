#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CAPACITY 128
#define MAX_UNDO 128
#define MAX_TOKENS 32
#define MAX_TOKEN_LEN 32
#define MAX_ID 1000000LL
#define STATUS_ACTIVE 0
#define STATUS_HUNTED 1
#define STATUS_ESCAPED 2

typedef struct {
    int id;
    int zone;
    int threat;
    int hp;
    int reward;
    int status;
    int tracked;
} Monster;

typedef struct {
    Monster roster[MAX_CAPACITY];
    int count;
    long long total_reward;
    long long total_damage;
    int tracks;
    int hunted;
    int escaped;
} Snapshot;

typedef struct {
    bool inited;
    int capacity;
    Monster roster[MAX_CAPACITY];
    int count;
    long long total_reward;
    long long total_damage;
    int tracks;
    int hunted;
    int escaped;
    int undos;
    Snapshot history[MAX_UNDO];
    int hist_count;
} World;

typedef struct {
    int id;
    int threat;
    long long bounty;
} RankRow;

int split_line(char *line, char **tokens, int max_tokens);
int parse_integer(const char *token, long long *out);
int parse_args(char **tokens, int ntok, int count, long long *out);
bool in_range(long long value, long long low, long long high);
void print_err(const char *code);

void init_world(World *w);
void reset_world(World *w, int capacity);
Monster *find_monster(World *w, int monster_id);
bool remove_monster(World *w, int monster_id);
int active_count(const World *w);
long long active_hp_total(const World *w);
int max_active_threat(const World *w);

void capture_state(const World *w, Snapshot *snap);
void restore_state(World *w, const Snapshot *snap);
void record_state(World *w);
int rollback(World *w, int steps);

void handle_add(World *w, char **tokens, int ntok);
void handle_track(World *w, char **tokens, int ntok);
void handle_strike(World *w, char **tokens, int ntok);
void handle_escape(World *w, char **tokens, int ntok);

int active_matches(const World *w, int zone, int min_threat, Monster *out);
void sort_query_rows(Monster *rows, int count);
void handle_query(World *w, char **tokens, int ntok);
int hunted_roster(const World *w, Monster *out);

long long bounty_of(const Monster *mon);
int rank_rows(const World *w, int limit, RankRow *out);
void handle_rank(World *w, char **tokens, int ntok);

long long integer_median(long long *values, int count);
int hunted_bounties(const World *w, long long *out);
long long mean_active_hp(const World *w);
void print_stats(const World *w);
void handle_stats(World *w, char **tokens, int ntok);

void handle_init(World *w, char **tokens, int ntok);
void handle_undo(World *w, char **tokens, int ntok);
void dispatch(World *w, char **tokens, int ntok);
int run_lines(FILE *input);

#endif
