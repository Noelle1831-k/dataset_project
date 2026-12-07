#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN 64
#define MAX_TERRITORIES 256
#define MAX_HISTORY 4096
#define MAX_TOKENS 16
#define OUT_LEN 256

typedef struct {
    int ok;
    int value;
} ParseInt;

typedef struct {
    char id[NAME_LEN];
    char owner[NAME_LEN];
    char terrain[16];
    int troops;
    int gold;
    int power;
    int turn;
} Territory;

typedef struct {
    Territory items[MAX_TERRITORIES];
    int count;
    int turn;
} World;

typedef struct {
    char name[16];
    World *snap;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int depth;
} History;

typedef struct {
    char tok[MAX_TOKENS][NAME_LEN];
    int n;
} Tokens;

typedef struct {
    int count;
    int owners;
    int troops;
    int gold;
    int power;
} Totals;

void tokenize(const char *line, Tokens *out);
void to_upper(char *s);
ParseInt parse_integer(const char *tok);
ParseInt parse_nonneg(const char *tok);
int terrain_mul(const char *name);
int terrain_cost(const char *name);
int unit_mul(const char *name);
bool is_terrain(const char *name);
bool is_unit(const char *name);

void w_init(World *w);
void w_reset(World *w);
Territory *w_find(World *w, const char *id);
void w_put(World *w, const Territory *rec);
int w_count(const World *w);
int w_sorted(World *w, Territory **out);
int w_owners(World *w, char out[][NAME_LEN]);
void w_snapshot(World *dst, const World *src);
void w_restore(World *dst, const World *src);
Territory make_record(const char *owner, const char *terrain, int troops, int gold, int turn);
int compute_power(const Territory *rec);
void recompute_power(Territory *rec);

void history_init(History *h);
int history_depth(const History *h);
void history_push(History *h, const char *name, const World *w);
void do_undo(World *w, History *h, char *out);

void do_init(World *w, History *h, Tokens *t, char *out);
void do_recruit(World *w, History *h, Tokens *t, char *out);
void do_move(World *w, History *h, Tokens *t, char *out);
void do_attack(World *w, History *h, Tokens *t, char *out);

void do_state(World *w, Tokens *t, char *out);
void do_query(World *w, Tokens *t, char *out);
bool owned_by(const Territory *rec, const char *owner);
int territory_total_power(const Territory *rec);

int top_territories(World *w, Territory **out, int limit);
int compare_power(const Territory *left, const Territory *right);
int strongest_owner(World *w, char *owner);

void compute_totals(World *w, Totals *out);
void do_stats(World *w, char *out);
int average_power(World *w);
void report_owner(World *w, const char *owner, int *out);

int run_engine(void);

#endif
