#include "common.h"

StatusCode dom_check_room(int64_t capacity, int64_t floor) {
    /* Field bounds are shared by creation and any future inventory updates. */
    if (capacity < MIN_CAPACITY || capacity > MAX_CAPACITY) {
        return ST_RANGE;
    }
    if (floor < MIN_FLOOR || floor > MAX_FLOOR) {
        return ST_RANGE;
    }
    return ST_OK;
}

StatusCode dom_check_window(int64_t start, int64_t duration, bool has_seats, int64_t seats) {
    /* Headless scheduling uses half-open intervals inside one weekly horizon. */
    if (start < 0 || duration < MIN_DURATION || duration > MAX_DURATION) {
        return ST_RANGE;
    }
    if (start > WEEK_MINUTES - duration) {
        return ST_RANGE;
    }
    if (has_seats && (seats < MIN_CAPACITY || seats > MAX_CAPACITY)) {
        return ST_RANGE;
    }
    return ST_OK;
}

StatusCode dom_host(const char *host) {
    /* Host labels stay short and use a whitespace-free identifier alphabet. */
    size_t length = strlen(host);
    size_t index = 0;
    if (length == 0 || length > 16) {
        return ST_BAD_ARG;
    }
    for (index = 0; index < length; index++) {
        unsigned char code = (unsigned char)host[index];
        if (!isalnum(code) && host[index] != '_' && host[index] != '-') {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

Room dom_make_room(const char *id, int64_t capacity, int64_t floor) {
    /* Prevalidated arguments are copied into a value-owned entity. */
    Room room;
    memset(&room, 0, sizeof(room));
    snprintf(room.id, sizeof(room.id), "%s", id);
    room.capacity = capacity;
    room.floor = floor;
    return room;
}

Booking dom_make_booking(const char *id, const char *room, int64_t start,
                         int64_t duration, const char *host) {
    /* Booking identity and interval fields are copied for snapshot safety. */
    Booking booking;
    memset(&booking, 0, sizeof(booking));
    snprintf(booking.id, sizeof(booking.id), "%s", id);
    snprintf(booking.room, sizeof(booking.room), "%s", room);
    snprintf(booking.host, sizeof(booking.host), "%s", host);
    booking.start = start;
    booking.duration = duration;
    return booking;
}

int64_t dom_end(const Booking *booking) {
    return booking->start + booking->duration;
}

bool dom_overlap(int64_t left_start, int64_t left_duration,
                 int64_t right_start, int64_t right_duration) {
    /* Touching endpoints are legal because the interval end is exclusive. */
    return left_start < right_start + right_duration &&
           right_start < left_start + left_duration;
}
