#ifndef P161_COMMON_H
#define P161_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <stdarg.h>

#define P161_TOKEN_MAX 64
#define P161_MAX_TOKENS 16
#define P161_LINE_MAX 2048
#define P161_MAX_PLAYERS 64
#define P161_MAX_LISTINGS 128
#define P161_MAX_JOURNAL 256
#define P161_INITIAL_BALANCE 100000LL
#define P161_FEE_BPS 250LL
#define P161_MAX_QTY 1000LL
#define P161_MAX_PRICE 100000000LL
#define P161_RATING_MIN 1LL
#define P161_RATING_MAX 5LL
#define P161_FILTER_DEFAULT_LIMIT 5LL
#define P161_FILTER_MAX_LIMIT 50LL

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char id[16];
    char flair[16];
    int64_t balance;
    int64_t rating_sum;
    int rating_count;
} Player;

typedef struct {
    char id[16];
    char seller[16];
    char item[16];
    char cat[16];
    int64_t qty;
    int64_t price;
} Listing;

typedef struct {
    int64_t posted;
    int64_t removed;
    int64_t trades;
    int64_t gmv;
    int64_t fees;
} Counter;

typedef struct {
    Player players[P161_MAX_PLAYERS];
    int player_count;
    Listing listings[P161_MAX_LISTINGS];
    int listing_count;
    Counter counter;
} Registry;

typedef struct {
    Registry **snaps;
    int count;
    int capacity;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} Engine;

typedef struct {
    Listing listing;
    int64_t rating;
} SearchRow;

typedef struct {
    char *text;
    size_t len;
    size_t cap;
} OutBuf;

int lex_tokenize(char *line, char tokens[][P161_TOKEN_MAX], int max_tokens);
bool lex_valid_id(const char *tok);
StatusCode lex_decode_uint(const char *tok, int64_t low, int64_t high,
                          int64_t *out);
void lex_upper(const char *tok, char *out, size_t cap);

Player dom_make_player(const char *pid, const char *flair);
Listing dom_make_listing(const char *lid, const char *seller,
                         const char *item, const char *cat,
                         int64_t qty, int64_t price);
int64_t dom_trade_cost(int64_t price, int64_t qty);
int64_t dom_trade_fee(int64_t cost);
bool dom_category_matches(const char *wanted, const char *actual);

Player *reg_find_player(Registry *reg, const char *pid);
Listing *reg_find_listing(Registry *reg, const char *lid);
bool reg_add_player(Registry *reg, const Player *player);
bool reg_add_listing(Registry *reg, const Listing *listing);
bool reg_drop_listing(Registry *reg, const char *lid);
int64_t reg_mean_bps(const Registry *reg, const char *pid);

void jrn_init(Journal *journal);
void jrn_destroy(Journal *journal);
void jrn_capture(Journal *journal, const Registry *registry);
int jrn_depth(const Journal *journal);
bool jrn_can_replay(const Journal *journal, int64_t steps);
int jrn_rollback(Journal *journal, Registry *registry, int64_t steps,
                 bool *ok);

void out_init(OutBuf *buf, char *storage, size_t cap);
void out_line(OutBuf *buf, const char *fmt, ...);
int64_t met_rating_bps(int64_t total, int count);
void met_render_filter(OutBuf *buf, const SearchRow *rows, int count,
                       int64_t total);
void met_render_trade(OutBuf *buf, const char *lid, int64_t qty, int64_t cost,
                      int64_t fee, int64_t net, int64_t balance, int64_t left);
void met_render_remove(OutBuf *buf, const char *lid, int64_t qty);
void met_render_rate(OutBuf *buf, const char *pid, int64_t score, int count,
                     int64_t mean);

int srch_query(Registry *reg, const char *cat, int64_t max_price, int64_t limit,
               SearchRow *out, int64_t *total);

void ops_register(Engine *eng, char tokens[][P161_TOKEN_MAX], int argc,
                  OutBuf *out);
void ops_post(Engine *eng, char tokens[][P161_TOKEN_MAX], int argc,
              OutBuf *out);
void ops_buy(Engine *eng, char tokens[][P161_TOKEN_MAX], int argc,
             OutBuf *out);
void ops_remove(Engine *eng, char tokens[][P161_TOKEN_MAX], int argc,
                OutBuf *out);
void ops_rate(Engine *eng, char tokens[][P161_TOKEN_MAX], int argc,
              OutBuf *out);
void ops_filter(Engine *eng, char tokens[][P161_TOKEN_MAX], int argc,
                OutBuf *out);
void ops_rollback(Engine *eng, char tokens[][P161_TOKEN_MAX], int argc,
                  OutBuf *out);

#endif
