#ifndef PRICE_ASSISTANT_COMMON_H
#define PRICE_ASSISTANT_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_TOKENS 32
#define LEX_ARRAY_TOKENS 33
#define LEX_TOKEN_MAX 64
#define OFFER_ID_MAX 24
#define PRODUCT_ID_MAX 24
#define RETAILER_MAX 16

#define PRICE_MIN INT64_C(1)
#define PRICE_MAX INT64_C(100000000)
#define SHIP_MIN INT64_C(0)
#define SHIP_MAX INT64_C(1000000)
#define STOCK_MIN INT64_C(0)
#define STOCK_MAX INT64_C(1000000)
#define RATING_MIN INT64_C(0)
#define RATING_MAX INT64_C(10000)

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUP,
    ST_SYNTAX,
    ST_HISTORY,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char offer_id[OFFER_ID_MAX + 1];
    char product_id[PRODUCT_ID_MAX + 1];
    char retailer[RETAILER_MAX + 1];
    int64_t price;
    int64_t shipping;
    int64_t stock;
    int64_t rating;
    int64_t rev;
} Offer;

typedef struct {
    Offer *items;
    size_t len;
    size_t cap;
} Registry;

typedef struct {
    Offer *items;
    size_t len;
} Snapshot;

typedef struct {
    Snapshot *items;
    size_t len;
    size_t cap;
} Journal;

typedef struct {
    size_t products;
    size_t retailers;
} Counts;

typedef enum {
    SORT_LANDED = 0,
    SORT_SCORE,
    SORT_RATING,
    SORT_STOCK
} SortMode;

typedef struct {
    bool has_retailer;
    char retailer[RETAILER_MAX + 1];
    bool has_max_landed;
    int64_t max_landed;
    bool has_min_rating;
    int64_t min_rating;
    int in_stock;
    SortMode sort_mode;
    bool desc;
} FilterOptions;

/* lexer.c */
size_t lex_tokenize(const char *line, char tokens[][LEX_TOKEN_MAX], size_t max_tokens);
bool lex_parse_int(const char *raw, int64_t *value);
bool lex_split_pair(const char *token, char *key, size_t key_cap,
                    char *value, size_t value_cap);
bool lex_valid_ident(const char *raw, size_t max_len);
void lex_upper(char *text);

/* domain.c */
StatusCode dom_parse_bounded(const char *raw, int64_t low, int64_t high,
                             int64_t *value);
StatusCode dom_build_offer(char tokens[][LEX_TOKEN_MAX], size_t count, Offer *offer);
int64_t dom_landed(const Offer *offer);
int64_t dom_score(const Offer *offer);
const char *dom_code(StatusCode status);
void dom_format_offer(const Offer *offer, char *buffer, size_t cap);

/* registry.c */
void reg_init(Registry *reg);
void reg_free(Registry *reg);
bool reg_has(const Registry *reg, const char *offer_id);
Offer *reg_find(Registry *reg, const char *offer_id);
bool reg_add(Registry *reg, const Offer *offer);
bool reg_save(Registry *reg, const Offer *offer);
bool reg_remove(Registry *reg, const char *offer_id);
size_t reg_size(const Registry *reg);
size_t reg_all(const Registry *reg, Offer **out);
size_t reg_for_product(const Registry *reg, const char *product_id, Offer **out);
Snapshot reg_snapshot(const Registry *reg);
void reg_restore(Registry *reg, const Snapshot *snapshot);
Counts reg_counts(const Offer *offers, size_t count);
void reg_free_offers(Offer *offers);

/* journal.c */
void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_capture(Journal *journal, const Registry *reg);
size_t jrn_count(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t steps,
                        size_t *remaining);

/* ops.c */
StatusCode ops_register(Registry *reg, Journal *journal,
                        char tokens[][LEX_TOKEN_MAX], size_t count);
StatusCode ops_update(Registry *reg, Journal *journal,
                      char tokens[][LEX_TOKEN_MAX], size_t count);
StatusCode ops_remove(Registry *reg, Journal *journal,
                      char tokens[][LEX_TOKEN_MAX], size_t count);
StatusCode ops_rollback(Registry *reg, Journal *journal,
                        char tokens[][LEX_TOKEN_MAX], size_t count);

/* search.c */
StatusCode srch_filter(const Registry *reg, char tokens[][LEX_TOKEN_MAX], size_t count);
StatusCode srch_compare(const Registry *reg, char tokens[][LEX_TOKEN_MAX], size_t count);

/* metrics.c */
StatusCode met_report(const Registry *reg, char tokens[][LEX_TOKEN_MAX], size_t count);
int64_t met_mean(const int64_t *values, size_t count);
int64_t met_median(const int64_t *values, size_t count);
int64_t met_p90(const int64_t *values, size_t count);
int64_t met_average_rating(const Offer *offers, size_t count);
int64_t met_outliers(const int64_t *values, size_t count);

#endif
