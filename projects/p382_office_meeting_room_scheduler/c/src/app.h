#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_ROOMS 1024
#define MAX_BOOKINGS 4096
#define MAX_HISTORY 1000
#define MAX_TOKENS 16
#define LINE_SIZE 1024

typedef struct {
    long long room_id;
    long long capacity;
    long long rate;
} Room;

typedef struct {
    long long booking_id;
    long long room_id;
    long long start;
    long long end;
    long long attendees;
    long long price;
} Booking;

typedef struct {
    Room rooms[MAX_ROOMS];
    int room_count;
    Booking bookings[MAX_BOOKINGS];
    int booking_count;
} Store;

enum {
    HISTORY_ROOM = 1,
    HISTORY_BOOK = 2,
    HISTORY_CANCEL = 3,
    HISTORY_MOVE = 4
};

typedef struct {
    int action;
    int room_existed;
    int booking_existed;
    Room room_before;
    Booking booking_before;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int count;
} History;

typedef struct {
    const char *error;
    const char *action;
    char line[160];
} MutationResult;

typedef struct {
    long long minutes;
    long long revenue;
    long long bookings;
} UsageRow;

typedef struct {
    long long room_id;
    long long minutes;
    long long revenue;
    long long bookings;
} RankRow;

typedef struct {
    long long rooms;
    long long bookings;
    long long minutes;
    long long revenue;
    long long average;
    long long median;
    long long busiest;
    long long utilization;
} StatsRow;

int parser_tokenize(char *line, char **tokens, int maximum);
char *parser_command(char *token);
int parse_uint(const char *token, long long *value);
int parse_uint_args(char **tokens, int token_count, int count, int offset,
                    long long *values);

Room *store_room(Store *store, long long room_id);
Booking *store_booking(Store *store, long long booking_id);
int store_put_room(Store *store, const Room *room);
int store_put_booking(Store *store, const Booking *booking);
int store_remove_booking(Store *store, long long booking_id);
int store_remove_room(Store *store, long long room_id);
long long store_room_count(const Store *store);
long long store_booking_count(const Store *store);

const char *validate_interval(long long start, long long end);
long long price_for(long long rate, long long duration);
long long overlapping_booking(const Store *store, long long room_id,
                              long long start, long long end,
                              long long ignore_id);
MutationResult room_command(Store *store, long long room_id, long long capacity,
                            long long rate);
MutationResult book_command(Store *store, long long booking_id, long long room_id,
                            long long start, long long end, long long attendees);
MutationResult cancel_command(Store *store, long long booking_id);
MutationResult move_command(Store *store, long long booking_id, long long room_id,
                            long long start, long long end);

void history_capture_room(History *history, const Store *store, long long room_id);
void history_capture_book(History *history, const Store *store, long long booking_id);
void history_capture_cancel(History *history, const Store *store, long long booking_id);
void history_capture_move(History *history, const Store *store, long long booking_id);
void history_discard(History *history);
const char *history_undo(History *history, Store *store);

UsageRow room_usage(const Store *store, long long room_id);
void query_print(const Store *store, long long room_id, long long start, long long end);

void ranking_print(const Store *store, long long limit);
long long ranking_busiest(const Store *store);

StatsRow collect_stats(const Store *store);
void analytics_print(const Store *store);

#endif
