#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ZONE_COUNT 24
#define MAX_SURVIVORS 64
#define SNAP_LIMIT 32
#define MAX_ID_LEN 16
#define MAX_TOKENS 16
#define OUT_CAP 8192

typedef struct Survivor {
    char sid[MAX_ID_LEN + 1];
    char char_name[8];
    int zone;
    int hp;
    int max_hp;
    int stam;
    int max_stam;
    int atk;
    int deff;
    int supply;
    int score;
    int alive;
} Survivor;

typedef struct Snapshot {
    int tick;
    int escaped;
    int threat[ZONE_COUNT];
    int count;
    Survivor rows[MAX_SURVIVORS];
} Snapshot;

typedef struct World {
    int tick;
    int escaped;
    int count;
    Survivor survivors[MAX_SURVIVORS];
    int threat[ZONE_COUNT];
    Snapshot snaps[SNAP_LIMIT];
    int snap_count;
} World;

typedef struct Buffer {
    char data[OUT_CAP];
    size_t len;
} Buffer;

/* parser.c: tokenizing, output buffering and strict argument parsing. */
void buffer_init(Buffer *b);
int buffer_add(Buffer *b, const char *text);
int buffer_add_int(Buffer *b, int value);
int tokenize_line(char *line, char **tokens, int max_tokens);
void to_upper(const char *src, char *dst);
int parse_int(const char *token, int *out, const char **err);
int parse_zone(const char *token, int *out, const char **err);
int parse_id(const char *token, char *out, const char **err);
int parse_action(const char *token, char *out, const char **err);
int require_tokens(int count, int expected, const char **err);

/* store.c: survivor templates, entity lookup and world lifecycle. */
int lookup_char(const char *name, int stats[4]);
void world_init(World *w);
int world_alive_count(const World *w);
int world_total_score(const World *w);
Survivor *world_create(World *w, const char *sid, const char *kind, int zone,
                       const char **err);
Survivor *world_find(World *w, const char *sid, const char **err);
int world_remove(World *w, const char *sid, Survivor *removed, const char **err);
const char *survivor_status(const Survivor *s);
int survivor_take_damage(Survivor *s, int amount);
void survivor_heal(Survivor *s, int amount);
int survivor_spend(Survivor *s, int amount, const char **err);
void survivor_regen(Survivor *s, int amount);

/* mutations.c: state transitions for INIT, MOVE, ACT, STEP, EXTRACT. */
int cmd_init(World *w, char **tok, int n, Buffer *out, const char **err);
int cmd_move(World *w, char **tok, int n, Buffer *out, const char **err);
int cmd_act(World *w, char **tok, int n, Buffer *out, const char **err);
int cmd_step(World *w, char **tok, int n, Buffer *out, const char **err);
int cmd_extract(World *w, char **tok, int n, Buffer *out, const char **err);

/* history.c: snapshot stack and inverse replay. */
void snapshot_push(World *w);
void snapshot_discard(World *w);
int cmd_undo(World *w, char **tok, int n, Buffer *out, const char **err);

/* query.c: state inspection and zone scans. */
int cmd_state(World *w, char **tok, int n, Buffer *out, const char **err);
int cmd_query(World *w, char **tok, int n, Buffer *out, const char **err);

/* ranking.c: deterministic leaderboard selection. */
int rank_compare(const Survivor *a, const Survivor *b);
int cmd_rank(World *w, char **tok, int n, Buffer *out, const char **err);

/* analytics.c: aggregates and report line. */
int median_score(int *scores, int n);
int busiest_zone(const int *zones);
int cmd_stats(World *w, char **tok, int n, Buffer *out, const char **err);

#endif
