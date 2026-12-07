#ifndef HOTEL_COMMON_H
#define HOTEL_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define REG_MAX 512
#define JRN_MAX 64
#define ID_CAP 16
#define FIELD_MAX 8
#define KEY_CAP 16
#define VAL_CAP 32

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_FULL
} StatusCode;

typedef enum {
    KIND_STANDARD = 0,
    KIND_DELUXE = 1,
    KIND_SUITE = 2
} RoomKind;

typedef enum {
    BOOK_ACTIVE = 1,
    BOOK_COMPLETED = 2,
    BOOK_CANCELLED = 3
} BookingState;

typedef struct {
    char id[ID_CAP];
    RoomKind kind;
    int nights;
    int remaining;
    int guests;
    int64_t rate;
    BookingState status;
} Booking;

typedef struct {
    Booking items[REG_MAX];
    int count;
} Registry;

typedef struct {
    bool initialized;
    int64_t cash;
    int rooms;
    int staff;
    int day;
    int64_t rating;
    int64_t revenue;
    int completed;
    int cancelled;
    Registry registry;
} CoreState;

typedef struct {
    CoreState states[JRN_MAX];
    int head;
    int count;
} Journal;

typedef struct {
    CoreState core;
    Journal journal;
} App;

typedef struct {
    char cmd[KEY_CAP];
    char keys[FIELD_MAX][KEY_CAP];
    char vals[FIELD_MAX][VAL_CAP];
    int count;
} LexLine;

int lex_parse(const char *raw, LexLine *out);
bool lex_int(const char *raw, int64_t low, int64_t high, int64_t *out);
bool lex_id_valid(const char *raw);
StatusCode lex_require(const LexLine *line, const char *const names[],
                       int count, const char **values);
StatusCode lex_no_fields(const LexLine *line);

bool dom_kind_from_name(const char *name, RoomKind *out);
const char *dom_kind_name(RoomKind kind);
int dom_capacity(RoomKind kind);
int dom_inventory(int rooms, RoomKind kind);
int64_t dom_clamp_rating(int64_t value);
StatusCode dom_build(const char *id, RoomKind kind, int nights, int guests,
                     int64_t rate, Booking *out);

Booking *reg_find(Registry *reg, const char *id);
bool reg_contains(Registry *reg, const char *id);
StatusCode reg_append(Registry *reg, const Booking *booking);
int reg_used_rooms(Registry *reg, RoomKind kind);
int reg_active_count(Registry *reg);
int reg_status_count(const Registry *reg, BookingState status);

void jrn_clear(Journal *journal);
void jrn_capture(Journal *journal, const CoreState *state);
bool jrn_rollback(Journal *journal, int steps, CoreState *out);
int jrn_size(const Journal *journal);

int srch_active_rates(Registry *reg, int64_t *rates, int cap);
int srch_ranked(Registry *reg, const Booking **out, int cap);
const char *srch_top_booking(Registry *reg);
int64_t srch_used_rooms(const CoreState *state, RoomKind kind);

int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
StatusCode met_report(const CoreState *state, char *out, size_t cap);

StatusCode ops_initialize(App *app, const LexLine *line, char *out, size_t cap);
StatusCode ops_book(App *app, const LexLine *line, char *out, size_t cap);
StatusCode ops_modify(App *app, const LexLine *line, char *out, size_t cap);
StatusCode ops_cancel(App *app, const LexLine *line, char *out, size_t cap);
StatusCode ops_step(App *app, const LexLine *line, char *out, size_t cap);
StatusCode ops_rollback(App *app, const LexLine *line, char *out, size_t cap);

#endif
