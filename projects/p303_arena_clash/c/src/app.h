#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAPACITY 64
#define UNDO_LIMIT 128
#define FLAG_ZONE 4
#define MAX_HP 9999
#define MAX_TOKENS 8
#define TOKEN_LEN 48
#define LINE_LEN 128
#define OUT_MAX 1024

typedef struct {
    int id;
    char team[8];
    int maxhp;
    int hp;
    int atk;
    int armor;
    int speed;
    int zone;
    int score;
    int elims;
    int guards;
} Fighter;

typedef struct {
    char mode[8];
    int tick;
    int budget;
    int flag;
    int red_caps;
    int blue_caps;
    int total_dmg;
    Fighter fighters[CAPACITY];
    int count;
} ArenaState;

typedef struct {
    ArenaState states[UNDO_LIMIT];
    int depth;
} History;

typedef struct {
    bool ok;
    int value;
} ParseResult;

typedef struct {
    bool ok;
    char value[8];
} WordResult;

typedef struct {
    int count;
    char items[MAX_TOKENS][TOKEN_LEN];
} Tokens;

int tokenize(const char *line, Tokens *out);
ParseResult parse_int(const char *text, int low, int high);
ParseResult parse_id(const char *text);
WordResult parse_team(const char *text);
WordResult parse_mode(const char *text);
void upper_word(char *out, size_t size, const char *in);
void fmt_line(char *out, const char *fmt, ...);

void store_reset(ArenaState *st);
Fighter *store_find(ArenaState *st, int fid);
bool store_append(ArenaState *st, const Fighter *unit);
int store_alive_count(const ArenaState *st, const char *team);
int store_team_score(const ArenaState *st, const char *team);
bool store_has_team(const ArenaState *st, const char *team);

void history_push(History *hist, const ArenaState *st);
bool history_pop(History *hist, ArenaState *out);
void history_record(History *hist, const ArenaState *st);
bool history_can_undo(const History *hist);

int do_init(ArenaState *st, History *hist, const Tokens *toks, char (*out)[LINE_LEN], int max_out);
int do_add(ArenaState *st, History *hist, const Tokens *toks, char (*out)[LINE_LEN], int max_out);
int do_act(ArenaState *st, History *hist, const Tokens *toks, char (*out)[LINE_LEN], int max_out);
int do_tick(ArenaState *st, History *hist, const Tokens *toks, char (*out)[LINE_LEN], int max_out);
int do_undo(ArenaState *st, History *hist, const Tokens *toks, char (*out)[LINE_LEN], int max_out);
int do_query(ArenaState *st, const Tokens *toks, char (*out)[LINE_LEN], int max_out);
int do_state(ArenaState *st, const Tokens *toks, char (*out)[LINE_LEN], int max_out);
int do_rank(ArenaState *st, const Tokens *toks, char (*out)[LINE_LEN], int max_out);
int do_stats(ArenaState *st, const Tokens *toks, char (*out)[LINE_LEN], int max_out);
int dispatch(ArenaState *st, History *hist, const Tokens *toks, char (*out)[LINE_LEN], int max_out);

#endif
