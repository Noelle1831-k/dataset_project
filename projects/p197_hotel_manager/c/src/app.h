#ifndef P197_APP_H
#define P197_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 40
#define MAX_BOOKINGS 200
#define MAX_STAFF 20
#define MAX_HISTORY 400
#define TOKEN_LEN 128
#define MAX_TOKENS 8
#define OUT_MAX_LINES 256
#define OUT_LINE_LEN 160
#define NAME_LEN 26
#define ID_LEN 8
#define LABEL_LEN 40

#define ROOM_FREE 0
#define ROOM_OCC 1
#define BOOK_PEND 0
#define BOOK_OPEN 1
#define BOOK_CLOSED 2

typedef char Token[TOKEN_LEN];

typedef struct {
    char id[ID_LEN];
    char klass[8];
    long long base;
    int state;
    char booking[ID_LEN];
} Room;

typedef struct {
    char id[ID_LEN];
    char room[ID_LEN];
    char guest[NAME_LEN];
    long long nights;
    long long price;
    long long rating;
    int state;
} Booking;

typedef struct {
    char name[NAME_LEN];
    long long wage;
} Staff;

typedef struct {
    long long capital;
    long long revenue;
    long long guests;
    long long nextBooking;
    int roomCount;
    int bookingCount;
    int staffCount;
    Room rooms[MAX_ROOMS];
    Booking bookings[MAX_BOOKINGS];
    Staff staff[MAX_STAFF];
} HotelState;

typedef HotelState Snapshot;

typedef struct {
    char label[LABEL_LEN];
    Snapshot snap;
} Frame;

typedef struct {
    Frame frames[MAX_HISTORY];
    int head;
    int count;
    long long dropped;
} History;

typedef struct {
    char lines[OUT_MAX_LINES][OUT_LINE_LEN];
    int count;
} Out;

/* parser.c */
int tokenize(const char *line, Token *tokens, int maxTokens);
void out_add(Out *out, const char *text);
bool parse_uint(const char *text, long long *out);
bool parse_range(const char *text, long long low, long long high, long long *out);
bool parse_class(const char *text, char *out);
bool parse_name(const char *text, char *out);
void next_room_id(int roomCount, char *buf);

/* store.c */
void hotel_reset(HotelState *hotel, long long roomCount, long long capital);
Room *find_room(HotelState *hotel, const char *rid);
Booking *find_booking(HotelState *hotel, const char *bid);
Staff *find_staff(HotelState *hotel, const char *name);
long long occupied_count(const HotelState *hotel);
long long free_room_count(const HotelState *hotel);
long long nightly_price(const HotelState *hotel, const Room *room);

/* mutations.c */
void do_init(HotelState *hotel, History *history, Token *tokens, int ntok, Out *out);
void do_addroom(HotelState *hotel, History *history, Token *tokens, int ntok, Out *out);
void do_book(HotelState *hotel, History *history, Token *tokens, int ntok, Out *out);
void do_checkin(HotelState *hotel, History *history, Token *tokens, int ntok, Out *out);
void do_checkout(HotelState *hotel, History *history, Token *tokens, int ntok, Out *out);
void do_price(HotelState *hotel, History *history, Token *tokens, int ntok, Out *out);
void do_staff(HotelState *hotel, History *history, Token *tokens, int ntok, Out *out);

/* history.c */
void history_clear(History *history);
int history_depth(const History *history);
const char *history_last(const History *history);
void history_record(HotelState *hotel, History *history, const char *label);
int history_undo(HotelState *hotel, History *history, char *label);

/* query.c */
void room_line(const Room *room, char *buf);
void booking_line(const Booking *booking, char *buf);
void staff_line(const Staff *member, char *buf);
void do_query(HotelState *hotel, Token *tokens, int ntok, Out *out);
long long open_booking_count(const HotelState *hotel);
long long pending_booking_count(const HotelState *hotel);
long long closed_booking_count(const HotelState *hotel);

/* ranking.c */
long long room_revenue(const HotelState *hotel, const Room *room);
long long room_nights(const HotelState *hotel, const Room *room);
long long room_rating(const HotelState *hotel, const Room *room);
long long room_number(const char *rid);
void do_rank(HotelState *hotel, Token *tokens, int ntok, Out *out);

/* analytics.c */
long long total_wages(const HotelState *hotel);
long long average_rating_x100(const HotelState *hotel);
long long median_rating_x100(const HotelState *hotel);
long long occupancy_pct(const HotelState *hotel);
long long total_nights(const HotelState *hotel);
void do_stats(HotelState *hotel, Out *out);
void do_state(HotelState *hotel, History *history, Out *out);

/* main.c */
void dispatch(HotelState *hotel, History *history, Token *tokens, int ntok, Out *out);

#endif
