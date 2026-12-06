#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 256
#define MAX_LISTINGS 512
#define MAX_HISTORY 1024
#define MAX_TOKEN_LEN 128
#define MAX_TOKENS 32
#define WORD_LEN 64

typedef long long ll;

typedef struct {
    char pid[WORD_LEN + 1];
    ll gold;
    ll revenue;
    ll spent;
    ll trades;
    ll rating_sum;
    ll rating_count;
} Player;

typedef struct {
    char item_id[WORD_LEN + 1];
    char owner[WORD_LEN + 1];
    char name[WORD_LEN + 1];
    char category[WORD_LEN + 1];
    ll price;
    ll qty;
} Listing;

typedef struct {
    Player players[MAX_PLAYERS];
    int player_count;
    Listing listings[MAX_LISTINGS];
    int listing_count;
    ll next_trade;
    ll trade_count;
    ll volume;
} GameState;

typedef struct {
    Player *players;
    Listing *listings;
    int player_count;
    int listing_count;
    ll next_trade;
    ll trade_count;
    ll volume;
} Snapshot;

typedef struct {
    Snapshot items[MAX_HISTORY];
    int depth;
} History;

typedef struct {
    ll start_gold;
    GameState state;
    History history;
} Board;

int tokenize_line(const char *line, char tokens[][MAX_TOKEN_LEN],
                  int max_tokens);
bool parse_int(const char *token, ll *value);
bool bounded_int(const char *token, ll low, ll high, ll *value);
bool valid_word(const char *token);
void lower_ascii(const char *source, char *target);
void copy_word(char *target, const char *source);
void output_set(char *output, size_t capacity, const char *text);
void output_append(char *output, size_t capacity, const char *text);

void player_init(Player *player, const char *pid, ll gold);
ll player_avg_x100(const Player *player);
void listing_init(Listing *listing, const char *item_id, const char *owner,
                  const char *name, const char *category, ll price, ll qty);
bool listing_active(const Listing *listing);
void game_reset(GameState *state);
Player *game_ensure_player(GameState *state, const char *pid, ll gold);
Listing *game_find_listing(GameState *state, const char *item_id);
bool game_add_listing(GameState *state, const Listing *listing);
bool game_remove_listing(GameState *state, const char *item_id);
void board_init(Board *board);
void board_reset(Board *board, ll gold);
void board_clear(Board *board);

void history_init(History *history);
void history_clear(History *history);
void history_record(History *history, const GameState *state);
bool snapshot_capture(Snapshot *snap, const GameState *state);
void snapshot_free(Snapshot *snap);
void state_restore(GameState *state, const Snapshot *snap);
void cmd_undo(Board *board, char tokens[][MAX_TOKEN_LEN], int argc,
              char *out, size_t cap);

void cmd_add(Board *board, char tokens[][MAX_TOKEN_LEN], int argc,
             char *out, size_t cap);
void cmd_update(Board *board, char tokens[][MAX_TOKEN_LEN], int argc,
                char *out, size_t cap);
void cmd_delete(Board *board, char tokens[][MAX_TOKEN_LEN], int argc,
                char *out, size_t cap);
void cmd_buy(Board *board, char tokens[][MAX_TOKEN_LEN], int argc,
             char *out, size_t cap);
void cmd_rate(Board *board, char tokens[][MAX_TOKEN_LEN], int argc,
              char *out, size_t cap);

void cmd_search(Board *board, char tokens[][MAX_TOKEN_LEN], int argc,
                char *out, size_t cap);
void cmd_rank(Board *board, char tokens[][MAX_TOKEN_LEN], int argc,
              char *out, size_t cap);
void cmd_stats(Board *board, char tokens[][MAX_TOKEN_LEN], int argc,
               char *out, size_t cap);
void dispatch(Board *board, char tokens[][MAX_TOKEN_LEN], int argc,
              char *out, size_t cap);

#endif
