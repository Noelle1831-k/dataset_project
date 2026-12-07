#ifndef MEALBOX_COMMON_H
#define MEALBOX_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define CODE_LEN 12
#define MAX_USERS 64
#define MAX_ITEMS 64
#define MAX_SELECTIONS 12
#define MAX_JOURNAL 4096
#define MAX_TOKENS 8
#define TOKEN_LEN 128
#define LINE_LEN 192
#define MAX_RESULT_LINES 8

typedef enum { ST_OK = 0, ST_SYNTAX, ST_ARG, ST_PLAN, ST_RANGE, ST_EXISTS,
               ST_NOT_FOUND, ST_EMPTY, ST_LIMIT, ST_BUDGET } StatusCode;

typedef enum { PLAN_BASIC = 0, PLAN_PLUS, PLAN_FAMILY } Plan;

typedef struct {
    int count;
    char tok[MAX_TOKENS][TOKEN_LEN];
} TokenList;

typedef struct {
    char item_id[CODE_LEN];
    char restaurant[CODE_LEN];
    int64_t price;
    int64_t prep;
    int64_t slots;
} MenuItem;

typedef struct {
    char uid[CODE_LEN];
    Plan plan;
    int64_t zipcode;
    int64_t version;
    int64_t day;
    int64_t window;
    bool active;
    int sel_count;
    int item_index[MAX_SELECTIONS];
    int64_t quantity[MAX_SELECTIONS];
} Subscriber;

typedef struct {
    char uid[CODE_LEN];
    int64_t version;
    int64_t day;
    int64_t window;
    int sel_count;
    int item_index[MAX_SELECTIONS];
    int64_t quantity[MAX_SELECTIONS];
} JournalEntry;

typedef struct {
    Subscriber users[MAX_USERS];
    int user_count;
    MenuItem items[MAX_ITEMS];
    int item_count;
} Registry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} JournalLog;

typedef struct {
    char restaurant[CODE_LEN];
    int64_t qty;
    int64_t revenue;
} RestaurantScore;

typedef struct {
    int64_t count;
    int64_t total;
    int64_t average;
    int64_t median;
} MenuStats;

typedef struct {
    StatusCode status;
    int line_count;
    char lines[MAX_RESULT_LINES][LINE_LEN];
} CommandResult;

/* lexer */
StatusCode lex_tokenize(const char *line, TokenList *out);
StatusCode lex_expect(const TokenList *tokens, int count);
StatusCode lex_parse_code(const char *raw, char out[CODE_LEN]);
StatusCode lex_parse_i64(const char *raw, int64_t low, int64_t high, int64_t *out);
StatusCode lex_parse_plan(const char *raw, Plan *out);
StatusCode lex_parse_qty(const char *raw, int64_t *out);

/* domain */
const char *dom_status_text(StatusCode status);
const char *dom_plan_name(Plan plan);
int64_t dom_plan_capacity(Plan plan);
int64_t dom_plan_budget(Plan plan);
int64_t dom_plan_fee(Plan plan);
void dom_new_subscriber(Subscriber *user, const char *uid, Plan plan, int64_t zipcode);
void dom_new_item(MenuItem *item, const char *item_id, const char *restaurant, int64_t price, int64_t prep, int64_t slots);
int dom_find_selection(const Subscriber *user, int item_index);
void dom_put_selection(Subscriber *user, int item_index, int64_t qty);
void dom_remove_selection(Subscriber *user, int item_index);
void dom_basket(const Subscriber *user, const MenuItem *items, int item_count, int64_t *meals, int64_t *subtotal);

/* registry */
void reg_init(Registry *registry);
StatusCode reg_add_user(Registry *registry, const Subscriber *user);
Subscriber *reg_get_user(Registry *registry, const char *uid);
int reg_find_item(const Registry *registry, const char *item_id);
StatusCode reg_add_item(Registry *registry, const MenuItem *item);
MenuItem *reg_get_item(Registry *registry, int index);
void reg_basket(const Registry *registry, const Subscriber *user, int64_t *meals, int64_t *subtotal);

/* journal */
void jrn_init(JournalLog *journal);
void jrn_capture(JournalLog *journal, const Subscriber *user);
StatusCode jrn_restore(JournalLog *journal, Subscriber *user);
int jrn_depth(const JournalLog *journal, const char *uid);

/* operations */
void ops_register(Registry *registry, const char *uid, Plan plan, int64_t zipcode, CommandResult *result);
void ops_catalog(Registry *registry, const char *item_id, const char *restaurant, int64_t price, int64_t prep, int64_t slots, CommandResult *result);
void ops_select(Registry *registry, JournalLog *journal, const char *uid, const char *item_id, int64_t qty, CommandResult *result);
void ops_cancel(Registry *registry, JournalLog *journal, const char *uid, const char *item_id, CommandResult *result);
void ops_schedule(Registry *registry, JournalLog *journal, const char *uid, int64_t day, int64_t window, CommandResult *result);
void ops_rollback(Registry *registry, JournalLog *journal, const char *uid, CommandResult *result);

/* search */
int srch_rank(const Registry *registry, RestaurantScore *rows, int capacity);
int srch_filter_items(const Registry *registry, int64_t max_price, int64_t min_prep, MenuItem *out, int capacity);
void srch_leaderboard(const Registry *registry, int64_t k, CommandResult *result);

/* metrics */
void met_init_result(CommandResult *result);
void met_error_result(CommandResult *result, StatusCode status);
void met_add_line(CommandResult *result, const char *line);
void met_menu_stats(int64_t *prices, int count, MenuStats *stats);
void met_render_register(char *line, const Subscriber *user);
void met_render_item(char *line, const MenuItem *item);
void met_render_basket(char *line, const char *verb, const Subscriber *user, const char *item_id, int64_t qty, int64_t meals, int64_t subtotal);
void met_render_schedule(char *line, const Subscriber *user, int64_t fee, int64_t subtotal);
void met_render_rollback(char *line, const Subscriber *user, int64_t meals, int64_t subtotal);
void met_render_leaderboard(CommandResult *result, const RestaurantScore *rows, int count, const MenuStats *stats);

#endif
