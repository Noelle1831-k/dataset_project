#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GAMES 200
#define MAX_HISTORY 512
#define MAX_TOKENS 16
#define TOKEN_LEN 96
#define LINE_LEN 1024
#define OUT_MAX 8192
#define OUT_LINE_LEN 160

#define ID_BUF 24
#define NAME_BUF 32
#define THEME_BUF 24

#define MAX_ID_LEN 20
#define MAX_NAME_LEN 31
#define MAX_THEME_LEN 20
#define MAX_INT_MAGNITUDE 1000000000

#define MIN_PLAYERS 1
#define MAX_PLAYERS 20
#define MIN_DURATION 5
#define MAX_DURATION 600
#define MIN_COMPLEXITY 1
#define MAX_COMPLEXITY 5
#define MAX_RATING 100

#define F_NAME 1
#define F_MINP 2
#define F_MAXP 3
#define F_DUR 4
#define F_CX 5
#define F_RATING 6
#define F_THEME 7

#define K_ADD 1
#define K_DEL 2
#define K_UPDATE 3
#define K_PREF 4

#define MIN_LIMIT 1
#define MAX_LIMIT 100
#define DURATION_WINDOW 90
#define COMPLEXITY_WINDOW 2

typedef struct {
    char id[ID_BUF];
    char name[NAME_BUF];
    char theme[THEME_BUF];
    int minp;
    int maxp;
    int dur;
    int cx;
    int rating;
} Game;

typedef struct {
    int kind;
    char id[ID_BUF];
    Game snapshot;
    int field;
    int old_int;
    char old_str[NAME_BUF];
    int old_prefs[3];
    char old_theme[THEME_BUF];
} HistRecord;

typedef struct {
    Game games[MAX_GAMES];
    int count;
    int pref_players;
    int pref_dur;
    int pref_cx;
    char pref_theme[THEME_BUF];
    HistRecord hist[MAX_HISTORY];
    int hist_count;
    int adds;
    int undos;
} Store;

typedef struct {
    char lines[OUT_MAX][OUT_LINE_LEN];
    int count;
} Out;

/* parser.c */
int is_space_char(char ch);
int tokenize_line(const char *line, char *buf, size_t buflen, char **toks, int max_tok);
int is_ident(const char *text);
int is_word(const char *text, size_t limit);
int parse_int_strict(const char *text, int *out);
int field_id(const char *token);
int abs_int(int value);

/* store.c */
void store_init(Store *store);
void game_copy(Game *dst, const Game *src);
int index_of(const Store *store, const char *game_id);
Game *find_game(Store *store, const char *game_id);
const Game *find_game_const(const Store *store, const char *game_id);
int insert_game(Store *store, const Game *game);
int remove_game(Store *store, const char *game_id);
int game_count(const Store *store);

/* mutations.c */
int build_game(char **toks, Game *out, const char **problem);
void cmd_add(Store *store, char **toks, int ntok, Out *out);
void cmd_pref(Store *store, char **toks, int ntok, Out *out);
int numeric_ok(int field, int value, const Game *game);
void cmd_update(Store *store, char **toks, int ntok, Out *out);
void cmd_del(Store *store, char **toks, int ntok, Out *out);

/* history.c */
void push_record(Store *store, const HistRecord *record);
void cmd_undo(Store *store, char **toks, int ntok, Out *out);

/* query.c */
int search_matches(const Game *game, int mode, const char *needle, int bound);
void cmd_search(Store *store, char **toks, int ntok, Out *out);

/* ranking.c */
int score_game(const Game *game, const Store *store);
int eligible(const Game *game, const Store *store);
void cmd_rec(Store *store, char **toks, int ntok, Out *out);

/* analytics.c */
void cmd_stats(Store *store, char **toks, int ntok, Out *out);

/* main.c */
void out_reset(Out *out);
void out_add(Out *out, const char *text);
void dispatch(Store *store, char **toks, int ntok, Out *out);

#endif
