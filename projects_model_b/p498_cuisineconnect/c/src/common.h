#ifndef CUISINE_COMMON_H
#define CUISINE_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_CAP 17
#define MODE_CAP 10
#define NOTE_CAP 25
#define TAG_CAP 16
#define MAX_TAGS 6
#define ARG_CAP 80
#define MAX_ARGS 12
#define DISH_CAP 400
#define ORDER_CAP 800
#define JRN_CAP 50
#define MAX_RESULTS 50
#define MAX_LINES 80
#define LINE_CAP 180
#define ERR_CAP 32

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef enum { ORDER_ACTIVE = 0, ORDER_CANCELLED = 1 } OrderStatus;

typedef struct { char key[20]; char value[ARG_CAP]; } Arg;
typedef struct { char name[16]; Arg args[MAX_ARGS]; int count; } Command;
typedef struct {
    char did[ID_CAP]; char rest[ID_CAP];
    int64_t price; int64_t prep;
    char tags[MAX_TAGS][TAG_CAP]; int tag_count;
} Dish;
typedef struct {
    char oid[ID_CAP]; char did[ID_CAP]; char mode[MODE_CAP]; char note[NOTE_CAP];
    int64_t qty; int64_t slot; OrderStatus status;
} Order;
typedef struct {
    Dish dishes[DISH_CAP]; int dish_count;
    Order orders[ORDER_CAP]; int order_count;
} Registry;
typedef struct {
    Dish dishes[DISH_CAP]; int dish_count;
    Order orders[ORDER_CAP]; int order_count;
} RegistryState;
typedef struct { Order order; int64_t total; } OrderHit;
typedef struct {
    int count; char labels[JRN_CAP][32]; RegistryState states[JRN_CAP];
} Journal;
typedef struct { char lines[MAX_LINES][LINE_CAP]; int count; } Lines;

int lex_tokenize(const char *line, Command *command, char err[ERR_CAP]);
const char *lex_arg(const Command *command, const char *key, const char *fallback);
int lex_int(const Command *command, const char *key, int64_t minimum, int64_t maximum,
            int required, int64_t fallback, int64_t *value, char err[ERR_CAP]);
int lex_choice(const Command *command, const char *key, const char *const choices[], int choice_count,
               const char *fallback, char *value, char err[ERR_CAP]);
int lex_tags(const Command *command, const char *key, char out[MAX_TAGS][TAG_CAP], int *count,
             char err[ERR_CAP]);
int lex_reject(const Command *command, const char *const allowed[], char err[ERR_CAP]);
void lex_lower(char *value);

int dom_validate_id(const char *value, char out[ID_CAP], char err[ERR_CAP]);
int dom_make_dish(const char *did, const char *rest, int64_t price, int64_t prep,
                  char tags[MAX_TAGS][TAG_CAP], int tag_count, Dish *out, char err[ERR_CAP]);
int dom_make_order(const char *oid, const Dish *dish, int64_t qty, const char *mode,
                   int64_t slot, const char *note, Order *out, char err[ERR_CAP]);
int dom_modify_order(const Order *order, const Dish *dish, int64_t qty, const char *mode,
                     int64_t slot, const char *note, Order *out, char err[ERR_CAP]);
int64_t dom_total(const Order *order, const Dish *dish);
const char *dom_status(OrderStatus status);

void reg_init(Registry *registry);
int reg_add_dish(Registry *registry, const Dish *dish, char err[ERR_CAP]);
int reg_add_order(Registry *registry, const Order *order, char err[ERR_CAP]);
int reg_get_dish(Registry *registry, const char *did, Dish **out, char err[ERR_CAP]);
int reg_get_order(Registry *registry, const char *oid, Order **out, char err[ERR_CAP]);
int reg_put_order(Registry *registry, const Order *order, char err[ERR_CAP]);
void reg_state_save(const Registry *registry, RegistryState *state);
void reg_state_load(Registry *registry, const RegistryState *state);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const char *label, const Registry *registry);
int jrn_rollback(Journal *journal, int64_t steps, RegistryState *state, char err[ERR_CAP]);

int ops_register(Registry *registry, Journal *journal, const Command *command, Lines *out, char err[ERR_CAP]);
int ops_order(Registry *registry, Journal *journal, const Command *command, Lines *out, char err[ERR_CAP]);
int ops_modify(Registry *registry, Journal *journal, const Command *command, Lines *out, char err[ERR_CAP]);
int ops_cancel(Registry *registry, Journal *journal, const Command *command, Lines *out, char err[ERR_CAP]);
int ops_rollback(Registry *registry, Journal *journal, const Command *command, Lines *out, char err[ERR_CAP]);

int srch_dishes(Registry *registry, const Command *command, Dish rows[MAX_RESULTS], int *count,
                char err[ERR_CAP]);
int srch_orders(Registry *registry, const Command *command, OrderHit rows[MAX_RESULTS], int *count,
                char err[ERR_CAP]);
int met_report(Registry *registry, int64_t top, Lines *out);
void met_render_dish(const Dish *dish, char line[LINE_CAP]);
void met_render_order(const OrderHit *hit, const Dish *dish, char line[LINE_CAP]);
#endif
