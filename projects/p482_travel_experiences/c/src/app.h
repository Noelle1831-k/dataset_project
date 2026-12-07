#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EXP 256
#define MAX_BOOK 1024
#define MAX_HIST 128
#define MAX_TOKENS 16
#define TOKEN_LEN 64

enum {
    UNDO_ADD = 0,
    UNDO_UPD,
    UNDO_DEL,
    UNDO_BOOK,
    UNDO_CANCEL,
    UNDO_REVIEW,
    UNDO_PREF
};

typedef struct {
    char eid[32];
    char name[32];
    char cat[24];
    char loc[32];
    long long dur;
    long long cost;
    int seats;
    int rating;
    int reviews;
    int booked;
    int active;
} Experience;

typedef struct {
    char bid[32];
    char eid[32];
    long long cost;
    int qty;
    int active;
} Booking;

typedef struct {
    int kind;
    char eid[32];
    char bid[32];
    char cat[24];
    Experience snap;
    Booking bsnap;
    int old_rating;
    int old_reviews;
    int old_weight;
} UndoRec;

typedef struct {
    Experience exps[MAX_EXP];
    int exp_count;
    Booking books[MAX_BOOK];
    int book_count;
    int next_book;
    int prefs[5];
} Store;

typedef struct {
    UndoRec items[MAX_HIST];
    int count;
} History;

typedef struct {
    char tok[MAX_TOKENS][TOKEN_LEN];
    int count;
} Tokens;

extern const char *CATEGORY_NAMES[5];

void tokenize_line(const char *line, Tokens *out);
int parse_int(const char *tok, long long lo, long long hi, long long *out);
int valid_token(const char *tok);
int valid_category(const char *tok);
int valid_field(const char *tok);
int category_index(const char *tok);

void store_init(Store *store);
Experience *store_find(Store *store, const char *eid);
Booking *store_find_booking(Store *store, const char *bid);
Booking *store_find_booking_any(Store *store, const char *bid);
int store_free_exp_slot(const Store *store);
int store_put(Store *store, const Experience *exp);
int store_add_booking(Store *store, const Booking *book);

void history_init(History *hist);
void history_push(History *hist, const UndoRec *rec);
int history_pop(History *hist, UndoRec *out);

void cmd_add(Store *store, History *hist, const Tokens *tokens);
void cmd_update(Store *store, History *hist, const Tokens *tokens);
void cmd_delete(Store *store, History *hist, const Tokens *tokens);
void cmd_book(Store *store, History *hist, const Tokens *tokens);
void cmd_cancel(Store *store, History *hist, const Tokens *tokens);
void cmd_review(Store *store, History *hist, const Tokens *tokens);
void cmd_pref(Store *store, History *hist, const Tokens *tokens);
void cmd_find(Store *store, History *hist, const Tokens *tokens);
void cmd_recommend(Store *store, History *hist, const Tokens *tokens);
void cmd_stats(Store *store, History *hist, const Tokens *tokens);
void cmd_undo(Store *store, History *hist);

#endif
