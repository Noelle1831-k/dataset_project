#include "app.h"

void room_line(const Room *room, char *buf) {
    const char *state = "free";
    if (room->state == ROOM_OCC) {
        state = "occupied";
    }
    snprintf(buf, OUT_LINE_LEN, "ROOM %s %s %lld %s", room->id, room->klass,
             room->base, state);
}

void booking_line(const Booking *booking, char *buf) {
    const char *state = "pending";
    if (booking->state == BOOK_OPEN) {
        state = "open";
    } else if (booking->state == BOOK_CLOSED) {
        state = "closed";
    }
    snprintf(buf, OUT_LINE_LEN, "BOOKING %s %s %lld %s %s %lld", booking->id,
             booking->room, booking->nights, booking->guest, state, booking->rating);
}

void staff_line(const Staff *member, char *buf) {
    snprintf(buf, OUT_LINE_LEN, "STAFF %s %lld", member->name, member->wage);
}

long long open_booking_count(const HotelState *hotel) {
    long long total = 0;
    for (int i = 0; i < hotel->bookingCount; ++i) {
        if (hotel->bookings[i].state == BOOK_OPEN) {
            total += 1;
        }
    }
    return total;
}

long long pending_booking_count(const HotelState *hotel) {
    long long total = 0;
    for (int i = 0; i < hotel->bookingCount; ++i) {
        if (hotel->bookings[i].state == BOOK_PEND) {
            total += 1;
        }
    }
    return total;
}

long long closed_booking_count(const HotelState *hotel) {
    long long total = 0;
    for (int i = 0; i < hotel->bookingCount; ++i) {
        if (hotel->bookings[i].state == BOOK_CLOSED) {
            total += 1;
        }
    }
    return total;
}

static void query_rooms(const HotelState *hotel, Out *out) {
    char buf[OUT_LINE_LEN];
    snprintf(buf, sizeof(buf), "ROOMS %d", hotel->roomCount);
    out_add(out, buf);
    for (int i = 0; i < hotel->roomCount; ++i) {
        room_line(&hotel->rooms[i], buf);
        out_add(out, buf);
    }
}

static void query_bookings(const HotelState *hotel, Out *out) {
    char buf[OUT_LINE_LEN];
    snprintf(buf, sizeof(buf), "BOOKINGS %d", hotel->bookingCount);
    out_add(out, buf);
    for (int i = 0; i < hotel->bookingCount; ++i) {
        booking_line(&hotel->bookings[i], buf);
        out_add(out, buf);
    }
}

static void query_staff(const HotelState *hotel, Out *out) {
    char buf[OUT_LINE_LEN];
    snprintf(buf, sizeof(buf), "STAFFS %d", hotel->staffCount);
    out_add(out, buf);
    for (int i = 0; i < hotel->staffCount; ++i) {
        staff_line(&hotel->staff[i], buf);
        out_add(out, buf);
    }
}

static void query_occupied(const HotelState *hotel, Out *out) {
    char buf[OUT_LINE_LEN];
    long long total = 0;
    for (int i = 0; i < hotel->roomCount; ++i) {
        if (hotel->rooms[i].state == ROOM_OCC) {
            total += 1;
        }
    }
    snprintf(buf, sizeof(buf), "OCCUPIED %lld", total);
    out_add(out, buf);
    for (int i = 0; i < hotel->roomCount; ++i) {
        if (hotel->rooms[i].state != ROOM_OCC) {
            continue;
        }
        room_line(&hotel->rooms[i], buf);
        out_add(out, buf);
    }
}

static void query_active(HotelState *hotel, Out *out) {
    char buf[OUT_LINE_LEN];
    const Booking *busy[MAX_BOOKINGS];
    int count = 0;
    for (int i = 0; i < hotel->bookingCount; ++i) {
        if (hotel->bookings[i].state == BOOK_OPEN) {
            busy[count] = &hotel->bookings[i];
            count += 1;
        }
    }
    for (int i = 1; i < count; ++i) {
        const Booking *key = busy[i];
        int j = i;
        while (j > 0 && strcmp(busy[j - 1]->id, key->id) > 0) {
            busy[j] = busy[j - 1];
            j -= 1;
        }
        busy[j] = key;
    }
    snprintf(buf, sizeof(buf), "ACTIVE %d", count);
    out_add(out, buf);
    for (int i = 0; i < count; ++i) {
        booking_line(busy[i], buf);
        out_add(out, buf);
    }
}

void do_query(HotelState *hotel, Token *tokens, int ntok, Out *out) {
    char buf[OUT_LINE_LEN];
    if (ntok == 2 && strcmp(tokens[1], "rooms") == 0) {
        query_rooms(hotel, out);
        return;
    }
    if (ntok == 2 && strcmp(tokens[1], "bookings") == 0) {
        query_bookings(hotel, out);
        return;
    }
    if (ntok == 2 && strcmp(tokens[1], "staff") == 0) {
        query_staff(hotel, out);
        return;
    }
    if (ntok == 2 && strcmp(tokens[1], "occupied") == 0) {
        query_occupied(hotel, out);
        return;
    }
    if (ntok == 2 && strcmp(tokens[1], "active") == 0) {
        query_active(hotel, out);
        return;
    }
    if (ntok == 3 && strcmp(tokens[1], "room") == 0) {
        Room *room = find_room(hotel, tokens[2]);
        if (room == NULL) {
            out_add(out, "ERR ROOM");
            return;
        }
        room_line(room, buf);
        out_add(out, buf);
        return;
    }
    if (ntok == 3 && strcmp(tokens[1], "booking") == 0) {
        Booking *booking = find_booking(hotel, tokens[2]);
        if (booking == NULL) {
            out_add(out, "ERR BOOKING");
            return;
        }
        booking_line(booking, buf);
        out_add(out, buf);
        return;
    }
    if (ntok == 3 && strcmp(tokens[1], "staff") == 0) {
        Staff *member = find_staff(hotel, tokens[2]);
        if (member == NULL) {
            out_add(out, "ERR STAFF");
            return;
        }
        staff_line(member, buf);
        out_add(out, buf);
        return;
    }
    out_add(out, "ERR ARG");
}
