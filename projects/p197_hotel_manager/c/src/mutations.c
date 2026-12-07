#include "app.h"

void do_init(HotelState *hotel, History *history, Token *tokens, int ntok, Out *out) {
    if (ntok != 3) {
        out_add(out, "ERR ARG");
        return;
    }
    long long rooms = 0;
    long long capital = 0;
    if (!parse_range(tokens[1], 0, MAX_ROOMS, &rooms)) {
        out_add(out, "ERR ARG");
        return;
    }
    if (!parse_range(tokens[2], 0, 1000000, &capital)) {
        out_add(out, "ERR ARG");
        return;
    }
    hotel_reset(hotel, rooms, capital);
    history_clear(history);
    char buf[OUT_LINE_LEN];
    snprintf(buf, sizeof(buf), "OK init rooms=%lld capital=%lld", rooms, capital);
    out_add(out, buf);
}

void do_addroom(HotelState *hotel, History *history, Token *tokens, int ntok, Out *out) {
    if (ntok != 3) {
        out_add(out, "ERR ARG");
        return;
    }
    char klass[8] = "";
    long long base = 0;
    bool classOk = parse_class(tokens[1], klass);
    bool baseOk = parse_range(tokens[2], 10, 500, &base);
    if (!classOk) {
        out_add(out, "ERR CLASS");
        return;
    }
    if (!baseOk) {
        out_add(out, "ERR ARG");
        return;
    }
    if (hotel->roomCount >= MAX_ROOMS) {
        out_add(out, "ERR LIMIT");
        return;
    }
    if (hotel->capital < 50) {
        out_add(out, "ERR FUNDS");
        return;
    }
    char rid[ID_LEN];
    next_room_id(hotel->roomCount, rid);
    char label[LABEL_LEN];
    snprintf(label, sizeof(label), "ADDROOM %s", rid);
    history_record(hotel, history, label);
    hotel->capital -= 50;
    Room *room = &hotel->rooms[hotel->roomCount];
    strcpy(room->id, rid);
    strcpy(room->klass, klass);
    room->base = base;
    room->state = ROOM_FREE;
    room->booking[0] = '\0';
    hotel->roomCount += 1;
    char buf[OUT_LINE_LEN];
    snprintf(buf, sizeof(buf), "OK room %s %s %lld", rid, klass, base);
    out_add(out, buf);
}

void do_book(HotelState *hotel, History *history, Token *tokens, int ntok, Out *out) {
    if (ntok != 4) {
        out_add(out, "ERR ARG");
        return;
    }
    long long nights = 0;
    char guest[NAME_LEN] = "";
    bool nightsOk = parse_range(tokens[2], 1, 30, &nights);
    bool guestOk = parse_name(tokens[3], guest);
    if (!nightsOk || !guestOk) {
        out_add(out, "ERR ARG");
        return;
    }
    Room *room = find_room(hotel, tokens[1]);
    if (room == NULL) {
        out_add(out, "ERR ROOM");
        return;
    }
    if (room->booking[0] != '\0' || room->state == ROOM_OCC) {
        out_add(out, "ERR BUSY");
        return;
    }
    if (hotel->bookingCount >= MAX_BOOKINGS) {
        out_add(out, "ERR LIMIT");
        return;
    }
    char bid[ID_LEN];
    snprintf(bid, ID_LEN, "B%lld", hotel->nextBooking);
    long long price = nightly_price(hotel, room);
    char label[LABEL_LEN];
    snprintf(label, sizeof(label), "BOOK %s", bid);
    history_record(hotel, history, label);
    hotel->nextBooking += 1;
    strcpy(room->booking, bid);
    Booking *booking = &hotel->bookings[hotel->bookingCount];
    strcpy(booking->id, bid);
    strcpy(booking->room, tokens[1]);
    strcpy(booking->guest, guest);
    booking->nights = nights;
    booking->price = price;
    booking->rating = 0;
    booking->state = BOOK_PEND;
    hotel->bookingCount += 1;
    char buf[OUT_LINE_LEN];
    snprintf(buf, sizeof(buf), "OK booking %s room %s price %lld", bid, tokens[1], price);
    out_add(out, buf);
}

void do_checkin(HotelState *hotel, History *history, Token *tokens, int ntok, Out *out) {
    if (ntok != 2) {
        out_add(out, "ERR ARG");
        return;
    }
    Booking *booking = find_booking(hotel, tokens[1]);
    if (booking == NULL) {
        out_add(out, "ERR BOOKING");
        return;
    }
    if (booking->state != BOOK_PEND) {
        out_add(out, "ERR STATE");
        return;
    }
    Room *room = find_room(hotel, booking->room);
    if (room == NULL) {
        out_add(out, "ERR ROOM");
        return;
    }
    char label[LABEL_LEN];
    snprintf(label, sizeof(label), "CHECKIN %s", booking->id);
    history_record(hotel, history, label);
    booking->state = BOOK_OPEN;
    room->state = ROOM_OCC;
    hotel->guests += 1;
    char buf[OUT_LINE_LEN];
    snprintf(buf, sizeof(buf), "OK checkin %s room %s", booking->id, booking->room);
    out_add(out, buf);
}

void do_checkout(HotelState *hotel, History *history, Token *tokens, int ntok, Out *out) {
    if (ntok != 3) {
        out_add(out, "ERR ARG");
        return;
    }
    Booking *booking = find_booking(hotel, tokens[1]);
    long long rating = 0;
    bool ratingOk = parse_range(tokens[2], 1, 5, &rating);
    if (booking == NULL) {
        out_add(out, "ERR BOOKING");
        return;
    }
    if (!ratingOk) {
        out_add(out, "ERR RATING");
        return;
    }
    if (booking->state != BOOK_OPEN) {
        out_add(out, "ERR STATE");
        return;
    }
    Room *room = find_room(hotel, booking->room);
    long long amount = booking->nights * booking->price;
    char label[LABEL_LEN];
    snprintf(label, sizeof(label), "CHECKOUT %s", booking->id);
    history_record(hotel, history, label);
    booking->state = BOOK_CLOSED;
    booking->rating = rating;
    hotel->revenue += amount;
    if (room != NULL) {
        room->state = ROOM_FREE;
        room->booking[0] = '\0';
    }
    char buf[OUT_LINE_LEN];
    snprintf(buf, sizeof(buf), "OK checkout %s amount %lld", booking->id, amount);
    out_add(out, buf);
}

void do_price(HotelState *hotel, History *history, Token *tokens, int ntok, Out *out) {
    if (ntok != 3) {
        out_add(out, "ERR ARG");
        return;
    }
    Room *room = find_room(hotel, tokens[1]);
    long long base = 0;
    bool baseOk = parse_range(tokens[2], 10, 500, &base);
    if (room == NULL) {
        out_add(out, "ERR ROOM");
        return;
    }
    if (!baseOk) {
        out_add(out, "ERR ARG");
        return;
    }
    char label[LABEL_LEN];
    snprintf(label, sizeof(label), "PRICE %s", room->id);
    history_record(hotel, history, label);
    room->base = base;
    char buf[OUT_LINE_LEN];
    snprintf(buf, sizeof(buf), "OK price %s %lld", room->id, base);
    out_add(out, buf);
}

void do_staff(HotelState *hotel, History *history, Token *tokens, int ntok, Out *out) {
    if (ntok != 3) {
        out_add(out, "ERR ARG");
        return;
    }
    char name[NAME_LEN] = "";
    long long wage = 0;
    bool nameOk = parse_name(tokens[1], name);
    bool wageOk = parse_range(tokens[2], 10, 400, &wage);
    if (!nameOk || !wageOk) {
        out_add(out, "ERR ARG");
        return;
    }
    if (find_staff(hotel, name) != NULL) {
        out_add(out, "ERR DUP");
        return;
    }
    if (hotel->staffCount >= MAX_STAFF) {
        out_add(out, "ERR LIMIT");
        return;
    }
    char label[LABEL_LEN];
    snprintf(label, sizeof(label), "STAFF %s", name);
    history_record(hotel, history, label);
    Staff *member = &hotel->staff[hotel->staffCount];
    strcpy(member->name, name);
    member->wage = wage;
    hotel->staffCount += 1;
    hotel->capital -= wage;
    char buf[OUT_LINE_LEN];
    snprintf(buf, sizeof(buf), "OK staff %s %lld", name, wage);
    out_add(out, buf);
}
