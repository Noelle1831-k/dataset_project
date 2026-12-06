#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRICE 100000000LL
#define MAX_STOCK 1000000LL
#define MAX_RATING 10000
#define MAX_STARS 5
#define MAX_TOKENS 64

typedef struct Offer {
    char *retailer;
    long long price;
} Offer;

typedef struct Product {
    char *id;
    char *name;
    char *category;
    long long price;
    int rating;
    int stock;
    int reviews;
    int review_sum;
    Offer *offers;
    int offer_count;
    int offer_capacity;
} Product;

typedef struct Snapshot {
    char *action;
    char *id;
    Product *product;
} Snapshot;

typedef struct State {
    Product **items;
    int count;
    int capacity;
    Snapshot *history;
    int history_count;
    int history_capacity;
} State;

typedef struct OfferRow {
    char *retailer;
    long long price;
} OfferRow;

typedef struct Stats {
    long long count;
    long long min_price;
    long long max_price;
    long long avg_price;
    long long median_price;
    long long avg_rating;
    long long offers;
} Stats;

char *copy_text(const char *text);
int split_tokens(char *line, char **tokens, int max_tokens);
int parse_integer(const char *text, long long *value);
long long parse_bounded(const char *text, long long low, long long high, const char **error);
int parse_stars(const char *text, int *value, const char **error);
int require_arity(char **tokens, int count, int wanted);

State *create_state(void);
Product *make_product(const char *id, const char *name, const char *category,
                      long long price, int rating, int stock);
int has_product(State *state, const char *id);
Product *get_product(State *state, const char *id);
void put_product(State *state, Product *product);
int drop_product(State *state, const char *id);
void set_offer_price(Product *product, const char *retailer, long long price);
Product *clone_product(const Product *source);
long long best_price(const Product *product);
long long worst_price(const Product *product);
int offer_count(const Product *product);
long long review_avg_bp(const Product *product);
long long effective_rating(const Product *product);

void record_action(State *state, const char *action, const char *id, const Product *snapshot);
int undo_action(State *state, Snapshot *entry);

void apply_add(State *state, char **tokens, int count, char *out, size_t cap);
void apply_review(State *state, char **tokens, int count, char *out, size_t cap);
void apply_offer(State *state, char **tokens, int count, char *out, size_t cap);
void apply_update(State *state, char **tokens, int count, char *out, size_t cap);
void apply_delete(State *state, char **tokens, int count, char *out, size_t cap);

int in_category(const Product *product, const char *category);
int is_visible(const Product *product);
int collect_eligible(State *state, const char *category, Product **pool, int max);
int collect_search(State *state, const char *keyword, Product **pool, int max);
int collect_filter(State *state, const char *category, long long min_price, long long max_price,
                   long long min_rating, Product **pool, int max);
int collect_offers(const Product *product, OfferRow *rows, int max);
long long total_offers(State *state, const char *category);

long long composite_score(const Product *product);
void search_order(Product **pool, int count);
void filter_order(Product **pool, int count);
int top_products(State *state, long long limit, const char *category, Product **out, int max);

Stats summarize(State *state, const char *category);
void stats_line(State *state, const char *category, char *out, size_t cap);

void dispatch(State *state, char **tokens, int count);
int run_engine(void);

#endif
