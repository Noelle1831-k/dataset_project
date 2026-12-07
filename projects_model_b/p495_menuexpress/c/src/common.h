#ifndef MENUEXPRESS_COMMON_H
#define MENUEXPRESS_COMMON_H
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

#define ME_ID_MAX 17
#define ME_NAME_MAX 25
#define ME_MODE_MAX 9
#define ME_STATUS_MAX 12
#define ME_MAX_MENU_DISHES 8
#define ME_MAX_PAIRS 9
#define ME_VALUE_MAX 160
#define ME_KEY_MAX 24
#define ME_COMMAND_MAX 32
#define ME_LINE_MAX 4096
#define ME_OUT_LINES 64
#define ME_OUT_LEN 256
#define ME_MAX_RESTAURANTS 256
#define ME_MAX_DISHES 2048
#define ME_MAX_MENUS 2048
#define ME_MAX_JOURNAL 2048

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef enum { UNDO_RESTAURANT = 0, UNDO_DISH, UNDO_MENU, UNDO_MENU_UPDATE } UndoKind;

typedef struct {
    char key[ME_KEY_MAX];
    char value[ME_VALUE_MAX];
} Pair;

typedef struct {
    int empty;
    int syntax;
    char command[ME_COMMAND_MAX];
    Pair pairs[ME_MAX_PAIRS];
    int pair_count;
} Line;

typedef struct {
    char lines[ME_OUT_LINES][ME_OUT_LEN];
    int count;
} Output;

typedef struct {
    char rid[ME_ID_MAX];
    char name[ME_NAME_MAX];
    int64_t fee_cents;
    int64_t min_cents;
    int64_t eta_min;
} Restaurant;

typedef struct {
    char did[ME_ID_MAX];
    char rid[ME_ID_MAX];
    char name[ME_NAME_MAX];
    int64_t price_cents;
    int64_t prep_min;
} Dish;

typedef struct {
    char mid[ME_ID_MAX];
    char rid[ME_ID_MAX];
    char dish_ids[ME_MAX_MENU_DISHES][ME_ID_MAX];
    int dish_count;
    char mode[ME_MODE_MAX];
    int64_t subtotal_cents;
    int64_t fee_cents;
    int64_t total_cents;
    int64_t eta_min;
    char status[ME_STATUS_MAX];
    int64_t slot;
} Menu;

typedef struct {
    int64_t subtotal;
    int64_t fee;
    int64_t total;
    int64_t eta;
} Quote;

typedef struct {
    int has_rid;
    int has_mode;
    int has_status;
    char rid[ME_ID_MAX];
    char mode[ME_MODE_MAX];
    char status[ME_STATUS_MAX];
    int64_t min_total;
    int64_t max_total;
    char sort[8];
    int64_t limit;
} Criteria;

typedef struct {
    int64_t restaurants;
    int64_t dishes;
    int64_t menus;
    int64_t active;
    int64_t confirmed;
    int64_t revenue;
    int64_t mean_total;
    int64_t median_total;
    int64_t p90_eta;
    char top_rid[ME_ID_MAX];
    int64_t top_revenue;
} Summary;

typedef struct {
    Restaurant restaurants[ME_MAX_RESTAURANTS];
    int restaurant_count;
    Dish dishes[ME_MAX_DISHES];
    int dish_count;
    Menu menus[ME_MAX_MENUS];
    int menu_count;
} Repository;

typedef struct {
    UndoKind kind;
    char key[ME_ID_MAX];
    Menu previous;
} UndoRecord;

typedef struct {
    UndoRecord entries[ME_MAX_JOURNAL];
    int count;
    int64_t sequence;
} Journal;

void lex_parse(const char *raw, Line *line);
const char *lex_value(const Line *line, const char *key);
StatusCode lex_schema(const Line *line, const char *const *required, int required_count,
                      const char *const *optional, int optional_count);
StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *value);
StatusCode lex_id(const char *text, char out[ME_ID_MAX]);
StatusCode lex_name(const char *text, char out[ME_NAME_MAX]);
StatusCode lex_enum(const char *text, const char *const *allowed, int count,
                    char *out, size_t capacity);
StatusCode lex_csv(const char *text, char ids[][ME_ID_MAX], int limit, int *count);

void dom_make_restaurant(Restaurant *restaurant, const char *rid, const char *name,
                         int64_t fee, int64_t minimum, int64_t eta);
void dom_make_dish(Dish *dish, const char *did, const char *rid, const char *name,
                   int64_t price, int64_t prep);
void dom_make_menu(Menu *menu, const char *mid, const char *rid, const char *const *ids,
                   int id_count, const char *mode, const Quote *quote);
void dom_clone_menu(Menu *target, const Menu *source);
void dom_quote(const Restaurant *restaurant, const Dish *dishes, int count,
               const char *mode, Quote *quote);
int dom_transition_allowed(const char *current, const char *target);

Restaurant *reg_find_restaurant(Repository *repository, const char *rid);
Dish *reg_find_dish(Repository *repository, const char *did);
Menu *reg_find_menu(Repository *repository, const char *mid);
int reg_add_restaurant(Repository *repository, const Restaurant *restaurant);
int reg_add_dish(Repository *repository, const Dish *dish);
int reg_add_menu(Repository *repository, const Menu *menu);
int reg_dish_count_for(const Repository *repository, const char *rid);
void reg_remove_restaurant(Repository *repository, const char *rid);
void reg_remove_dish(Repository *repository, const char *did);
void reg_remove_menu(Repository *repository, const char *mid);
void reg_restore_menu(Repository *repository, const Menu *menu);

void jrn_record_register(Journal *journal, const char *rid);
void jrn_record_dish(Journal *journal, const char *did);
void jrn_record_build(Journal *journal, const char *mid);
void jrn_record_update(Journal *journal, const Menu *menu);
int jrn_depth(const Journal *journal);
int64_t jrn_sequence(const Journal *journal);
int jrn_rollback(Journal *journal, Repository *repository, int steps);

void ops_register(Repository *repository, Journal *journal, const Line *line,
                  Output *output);
void ops_add_dish(Repository *repository, Journal *journal, const Line *line,
                  Output *output);
void ops_build(Repository *repository, Journal *journal, const Line *line,
               Output *output);
void ops_update(Repository *repository, Journal *journal, const Line *line,
                Output *output);

void srch_command(Repository *repository, const Line *line, Output *output);

void out_reset(Output *output);
void out_add(Output *output, const char *format, ...);
void out_error(Output *output, const char *code);
void met_report(Repository *repository, const Line *line, Output *output);

void app_rollback(Journal *journal, Repository *repository, const Line *line,
                  Output *output);
#endif
