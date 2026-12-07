#ifndef COMMON_H
#define COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define WEEK_MINUTES 10080
#define MIN_DURATION 15
#define MAX_DURATION 480
#define MIN_CAPACITY 1
#define MAX_CAPACITY 50
#define MIN_FLOOR 0
#define MAX_FLOOR 50
#define MAX_ROOMS 64
#define MAX_BOOKINGS 512
#define MAX_HISTORY 64
#define MAX_ID 20
#define MAX_ARGS 16
#define KEY_LEN 20
#define VALUE_LEN 256
#define OUT_ROWS 70
#define OUT_WIDTH 160

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EXISTS,
    ST_CONFLICT,
    ST_RANGE,
    ST_STATE,
    ST_UNKNOWN,
    ST_LIMIT
} StatusCode;

typedef struct {
    char id[MAX_ID];
    int64_t capacity;
    int64_t floor;
} Room;

typedef struct {
    char id[MAX_ID];
    char room[MAX_ID];
    int64_t start;
    int64_t duration;
    char host[MAX_ID];
} Booking;

typedef struct {
    char command[MAX_ID];
    int count;
    char keys[MAX_ARGS][KEY_LEN];
    char values[MAX_ARGS][VALUE_LEN];
} ParsedLine;

typedef struct {
    Room rooms[MAX_ROOMS];
    int room_count;
    Booking bookings[MAX_BOOKINGS];
    int booking_count;
    int64_t next_booking;
} Registry;

typedef struct {
    Registry snapshots[MAX_HISTORY];
    int count;
} Journal;

typedef struct {
    Room room;
    int64_t count;
    int64_t minutes;
    int64_t util_bp;
} RoomMetrics;

typedef struct {
    char id[MAX_ID];
    int64_t minutes;
    int64_t util_bp;
} RankRow;

typedef struct {
    char rows[OUT_ROWS][OUT_WIDTH];
    int count;
} OutLines;

StatusCode lex_parse(const char *line, ParsedLine *out, bool *blank);
int64_t lex_int(const char *text, StatusCode *status);
StatusCode lex_id(const char *text, size_t maximum, char *out);
const char *lex_get(const ParsedLine *line, const char *key);
StatusCode lex_require(const ParsedLine *line, const char *const required[], int required_count,
                       const char *const optional[], int optional_count);

StatusCode dom_check_room(int64_t capacity, int64_t floor);
StatusCode dom_check_window(int64_t start, int64_t duration, bool has_seats, int64_t seats);
StatusCode dom_host(const char *host);
Room dom_make_room(const char *id, int64_t capacity, int64_t floor);
Booking dom_make_booking(const char *id, const char *room, int64_t start,
                         int64_t duration, const char *host);
int64_t dom_end(const Booking *booking);
bool dom_overlap(int64_t left_start, int64_t left_duration,
                 int64_t right_start, int64_t right_duration);

void reg_init(Registry *registry);
StatusCode reg_add_room(Registry *registry, const Room *room);
StatusCode reg_get_room(const Registry *registry, const char *id, Room *out);
StatusCode reg_add_booking(Registry *registry, const Booking *booking);
StatusCode reg_get_booking(const Registry *registry, const char *id, Booking *out);
StatusCode reg_remove_booking(Registry *registry, const char *id, Booking *out);
void reg_next_booking_id(const Registry *registry, char *out, size_t size);
bool reg_available(const Registry *registry, const char *room, int64_t start, int64_t duration);
int64_t reg_booked_minutes(const Registry *registry, const char *room, int64_t from, int64_t to);
int64_t reg_booking_count(const Registry *registry, const char *room);
void reg_snapshot(const Registry *registry, Registry *out);
void reg_restore(Registry *registry, const Registry *snapshot);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const Registry *registry);
StatusCode jrn_rollback(Journal *journal, int64_t steps, Registry *registry);

StatusCode ops_add_room(Registry *registry, Journal *journal, const ParsedLine *line, OutLines *out);
StatusCode ops_book(Registry *registry, Journal *journal, const ParsedLine *line, OutLines *out);
StatusCode ops_cancel(Registry *registry, Journal *journal, const ParsedLine *line, OutLines *out);
StatusCode ops_rollback(Registry *registry, Journal *journal, const ParsedLine *line, OutLines *out);

StatusCode srch_available(const Registry *registry, int64_t start, int64_t duration,
                          int64_t seats, bool has_floor, int64_t floor,
                          Room rooms[MAX_ROOMS], int *count);
StatusCode srch_leaderboard(const Registry *registry, int64_t limit, int64_t from, int64_t to,
                            RankRow rows[MAX_ROOMS], int *count);

int64_t met_bp(int64_t minutes, int64_t window_minutes);
StatusCode met_room(const Registry *registry, const char *room, RoomMetrics *out);
int64_t met_average_minutes(const Registry *registry);
StatusCode met_render_room(const RoomMetrics *metrics, char *out, size_t size);
StatusCode met_render_find(const Room *room, char *out, size_t size);
StatusCode met_render_rank(int64_t position, const RankRow *row, char *out, size_t size);
const char *met_error(StatusCode status);
void out_add(OutLines *out, const char *text);

#endif
