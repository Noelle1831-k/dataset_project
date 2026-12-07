#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long ll;

#define SLOT_COUNT 12
#define MAX_DRAW 5000
#define MIN_FEE 1
#define MAX_FEE 100000
#define MAX_PRICE 100000
#define MAX_BUDGET 1000000000LL
#define INT32_MAX_VALUE 2147483647LL
#define CAPACITY 20000
#define HISTORY_LIMIT 128
#define MAX_TOKENS 16
#define MAX_TOKEN_LEN 96
#define MAX_OUT_LINES 48
#define MAX_LINE_TEXT 320
#define GENRE_COUNT 8

typedef struct {
    bool ok;
    ll value;
} OptInt;

typedef struct {
    char id[32];
    char genre[16];
    ll fee;
    ll draw;
    ll slot;
} Booking;

typedef struct {
    int initialized;
    ll budget;
    ll price_cents;
    ll reputation;
    ll day;
    ll tickets;
    ll revenue_cents;
    ll spent;
    int count;
    Booking bookings[SLOT_COUNT];
} Festival;

typedef struct {
    ll day;
    ll budget;
    ll price_cents;
    ll reputation;
    ll tickets;
    ll revenue_cents;
    ll spent;
    int count;
    Booking bookings[SLOT_COUNT];
} Snapshot;

typedef struct {
    Snapshot frames[HISTORY_LIMIT];
    int count;
} History;

typedef struct {
    int weather;
    ll tickets;
    ll revenue;
    ll delta;
} DayMetrics;

typedef struct {
    char lines[MAX_OUT_LINES][MAX_LINE_TEXT];
    int count;
} Out;

extern const char *WEATHER_NAMES[5];
extern const ll WEATHER_BP[5];
extern const char *GENRES[GENRE_COUNT];

int tokenize_line(char *line, char tokens[MAX_TOKENS][MAX_TOKEN_LEN], int cap);
bool parse_int(const char *text, ll *value);
bool valid_id(const char *text);
bool valid_genre(const char *text);
void upper_text(const char *src, char *dst, int cap);

void festival_reset(Festival *state, ll budget);
int festival_find(const Festival *state, const char *ident);
int festival_slot_owner(const Festival *state, ll slot);
int booking_value(const Booking *booking);
void take_snapshot(const Festival *state, Snapshot *snap);
void restore_snapshot(Festival *state, const Snapshot *snap);

void history_clear(History *hist);
void history_record(History *hist, const Snapshot *snap);
void history_undo(History *hist, Festival *state, char *line, int cap);

const char *book_artist(Festival *state, History *hist, const char *ident,
                        const char *genre, OptInt fee, OptInt draw, OptInt slot);
const char *cancel_artist(Festival *state, History *hist, const char *ident);
const char *set_price(Festival *state, History *hist, OptInt cents);
ll demand_bp(ll price);
DayMetrics simulate_day(Festival *state);
void step_days(Festival *state, History *hist, OptInt days, Out *out);

void list_lines(Festival *state, const char *genre, Out *out);
void state_line(Festival *state, char *line, int cap);
int free_slot_count(Festival *state);

void ranked_copy(const Festival *state, Booking *rows, int *count);
int rank_compare(const void *left, const void *right);
void top_lines(Festival *state, ll limit, Out *out);

void out_reset(Out *out);
void out_add(Out *out, const char *fmt, ...);
ll integer_mean(const ll *values, int count);
ll median_value(const ll *values, int count);
const char *top_genre(const Festival *state);
void format_day(const DayMetrics *metrics, ll day, char *line, int cap);
void stats_lines(Festival *state, Out *out);

#endif
