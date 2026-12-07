#include "app.h"

const char *validate_interval(long long start, long long end) {
    if (start < 0 || end < 0 || start >= end || end > 1440) {
        return "TIME";
    }
    return NULL;
}

long long price_for(long long rate, long long duration) {
    return (rate * duration) / 60;
}

long long overlapping_booking(const Store *store, long long room_id,
                              long long start, long long end,
                              long long ignore_id) {
    int index = 0;
    while (index < store->booking_count) {
        const Booking *booking = &store->bookings[index];
        if (booking->room_id == room_id && booking->booking_id != ignore_id) {
            if (booking->start < end && start < booking->end) {
                return booking->booking_id;
            }
        }
        index += 1;
    }
    return -1;
}

static MutationResult make_error(const char *code) {
    MutationResult result;
    result.error = code;
    result.action = NULL;
    result.line[0] = '\0';
    return result;
}

MutationResult room_command(Store *store, long long room_id, long long capacity,
                            long long rate) {
    if (room_id <= 0 || capacity < 1 || capacity > 1000) {
        return make_error("RANGE");
    }
    if (rate < 0 || rate > 100000) {
        return make_error("RANGE");
    }
    Room *existing = store_room(store, room_id);
    const char *kind = "NEW";
    if (existing != NULL) {
        int index = 0;
        while (index < store->booking_count) {
            const Booking *booking = &store->bookings[index];
            if (booking->room_id == room_id && booking->attendees > capacity) {
                return make_error("CAPACITY");
            }
            index += 1;
        }
        existing->capacity = capacity;
        existing->rate = rate;
        kind = "UPDATE";
    } else {
        Room room;
        room.room_id = room_id;
        room.capacity = capacity;
        room.rate = rate;
        if (!store_put_room(store, &room)) {
            return make_error("RANGE");
        }
    }
    MutationResult result;
    result.error = NULL;
    result.action = "ROOM";
    snprintf(result.line, sizeof(result.line), "OK ROOM %lld %lld %lld %s",
             room_id, capacity, rate, kind);
    return result;
}

MutationResult book_command(Store *store, long long booking_id, long long room_id,
                            long long start, long long end, long long attendees) {
    if (booking_id <= 0 || attendees <= 0) {
        return make_error("RANGE");
    }
    if (store_booking(store, booking_id) != NULL) {
        return make_error("DUP_BOOKING");
    }
    Room *room = store_room(store, room_id);
    if (room == NULL) {
        return make_error("ROOM_NOT_FOUND");
    }
    const char *time_error = validate_interval(start, end);
    if (time_error != NULL) {
        return make_error(time_error);
    }
    if (attendees > room->capacity) {
        return make_error("CAPACITY");
    }
    if (overlapping_booking(store, room_id, start, end, -1) >= 0) {
        return make_error("OVERLAP");
    }
    Booking booking;
    booking.booking_id = booking_id;
    booking.room_id = room_id;
    booking.start = start;
    booking.end = end;
    booking.attendees = attendees;
    booking.price = price_for(room->rate, end - start);
    if (!store_put_booking(store, &booking)) {
        return make_error("RANGE");
    }
    MutationResult result;
    result.error = NULL;
    result.action = "BOOK";
    snprintf(result.line, sizeof(result.line), "OK BOOK %lld %lld %lld %lld %lld",
             booking_id, room_id, start, end, booking.price);
    return result;
}

MutationResult cancel_command(Store *store, long long booking_id) {
    if (booking_id <= 0) {
        return make_error("RANGE");
    }
    if (store_booking(store, booking_id) == NULL) {
        return make_error("BOOKING_NOT_FOUND");
    }
    if (!store_remove_booking(store, booking_id)) {
        return make_error("BOOKING_NOT_FOUND");
    }
    MutationResult result;
    result.error = NULL;
    result.action = "CANCEL";
    snprintf(result.line, sizeof(result.line), "OK CANCEL %lld", booking_id);
    return result;
}

MutationResult move_command(Store *store, long long booking_id, long long room_id,
                            long long start, long long end) {
    if (booking_id <= 0) {
        return make_error("RANGE");
    }
    Booking *booking = store_booking(store, booking_id);
    if (booking == NULL) {
        return make_error("BOOKING_NOT_FOUND");
    }
    Room *room = store_room(store, room_id);
    if (room == NULL) {
        return make_error("ROOM_NOT_FOUND");
    }
    const char *time_error = validate_interval(start, end);
    if (time_error != NULL) {
        return make_error(time_error);
    }
    if (booking->attendees > room->capacity) {
        return make_error("CAPACITY");
    }
    if (overlapping_booking(store, room_id, start, end, booking_id) >= 0) {
        return make_error("OVERLAP");
    }
    booking->room_id = room_id;
    booking->start = start;
    booking->end = end;
    booking->price = price_for(room->rate, end - start);
    MutationResult result;
    result.error = NULL;
    result.action = "MOVE";
    snprintf(result.line, sizeof(result.line), "OK MOVE %lld %lld %lld %lld %lld",
             booking_id, room_id, start, end, booking->price);
    return result;
}
