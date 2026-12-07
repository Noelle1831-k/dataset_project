#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
    registry->next_booking = 1;
}

StatusCode reg_add_room(Registry *registry, const Room *room) {
    /* Duplicate and inventory bounds are repository-owned invariants. */
    for (int index = 0; index < registry->room_count; index++) {
        if (strcmp(registry->rooms[index].id, room->id) == 0) {
            return ST_EXISTS;
        }
    }
    if (registry->room_count >= MAX_ROOMS) {
        return ST_LIMIT;
    }
    registry->rooms[registry->room_count] = *room;
    registry->room_count++;
    return ST_OK;
}

StatusCode reg_get_room(const Registry *registry, const char *id, Room *out) {
    for (int index = 0; index < registry->room_count; index++) {
        if (strcmp(registry->rooms[index].id, id) == 0) {
            *out = registry->rooms[index];
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

StatusCode reg_add_booking(Registry *registry, const Booking *booking) {
    /* The visible booking sequence advances only on a committed insertion. */
    if (registry->booking_count >= MAX_BOOKINGS) {
        return ST_LIMIT;
    }
    registry->bookings[registry->booking_count] = *booking;
    registry->booking_count++;
    registry->next_booking++;
    return ST_OK;
}

StatusCode reg_get_booking(const Registry *registry, const char *id, Booking *out) {
    for (int index = 0; index < registry->booking_count; index++) {
        if (strcmp(registry->bookings[index].id, id) == 0) {
            *out = registry->bookings[index];
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

StatusCode reg_remove_booking(Registry *registry, const char *id, Booking *out) {
    for (int index = 0; index < registry->booking_count; index++) {
        if (strcmp(registry->bookings[index].id, id) == 0) {
            *out = registry->bookings[index];
            int remaining = registry->booking_count - index - 1;
            if (remaining > 0) {
                memmove(&registry->bookings[index], &registry->bookings[index + 1],
                        (size_t)remaining * sizeof(Booking));
            }
            registry->booking_count--;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

void reg_next_booking_id(const Registry *registry, char *out, size_t size) {
    snprintf(out, size, "B%" PRId64, registry->next_booking);
}

bool reg_available(const Registry *registry, const char *room, int64_t start, int64_t duration) {
    /* Active reservations are scanned with exact half-open semantics. */
    for (int index = 0; index < registry->booking_count; index++) {
        const Booking *booking = &registry->bookings[index];
        if (strcmp(booking->room, room) == 0 &&
            dom_overlap(start, duration, booking->start, booking->duration)) {
            return false;
        }
    }
    return true;
}

int64_t reg_booked_minutes(const Registry *registry, const char *room, int64_t from, int64_t to) {
    /* Clip each booking to the report window before summing integer minutes. */
    int64_t total = 0;
    for (int index = 0; index < registry->booking_count; index++) {
        const Booking *booking = &registry->bookings[index];
        int64_t left;
        int64_t right;
        if (strcmp(booking->room, room) != 0) {
            continue;
        }
        left = booking->start > from ? booking->start : from;
        right = dom_end(booking) < to ? dom_end(booking) : to;
        if (right > left) {
            total += right - left;
        }
    }
    return total;
}

int64_t reg_booking_count(const Registry *registry, const char *room) {
    int64_t total = 0;
    for (int index = 0; index < registry->booking_count; index++) {
        if (strcmp(registry->bookings[index].room, room) == 0) {
            total++;
        }
    }
    return total;
}

void reg_snapshot(const Registry *registry, Registry *out) {
    /* Value copies prevent journal entries from aliasing live state. */
    *out = *registry;
}

void reg_restore(Registry *registry, const Registry *snapshot) {
    *registry = *snapshot;
}
