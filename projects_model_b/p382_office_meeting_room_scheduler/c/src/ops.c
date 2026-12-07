#include "common.h"

StatusCode ops_add_room(Registry *registry, Journal *journal, const ParsedLine *line, OutLines *out) {
    static const char *required[] = {"room", "capacity", "floor"};
    char id[MAX_ID];
    StatusCode status;
    int64_t capacity;
    int64_t floor;
    Room room;
    Registry pending;
    status = lex_require(line, required, 3, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    status = lex_id(lex_get(line, "room"), 12, id);
    if (status != ST_OK) {
        return status;
    }
    capacity = lex_int(lex_get(line, "capacity"), &status);
    if (status != ST_OK) {
        return status;
    }
    floor = lex_int(lex_get(line, "floor"), &status);
    if (status != ST_OK) {
        return status;
    }
    status = dom_check_room(capacity, floor);
    if (status != ST_OK) {
        return status;
    }
    room = dom_make_room(id, capacity, floor);
    reg_snapshot(registry, &pending);
    status = reg_add_room(registry, &room);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(journal, &pending);
    snprintf(out->rows[out->count++], OUT_WIDTH,
             "OK ROOM %s capacity=%" PRId64 " floor=%" PRId64, id, capacity, floor);
    return ST_OK;
}

StatusCode ops_book(Registry *registry, Journal *journal, const ParsedLine *line, OutLines *out) {
    static const char *required[] = {"room", "start", "duration", "host"};
    char room_id[MAX_ID];
    char host[MAX_ID];
    char booking_id[MAX_ID];
    StatusCode status;
    int64_t start;
    int64_t duration;
    Room room;
    Booking booking;
    Registry pending;
    status = lex_require(line, required, 4, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    status = lex_id(lex_get(line, "room"), 12, room_id);
    if (status != ST_OK) {
        return status;
    }
    start = lex_int(lex_get(line, "start"), &status);
    if (status != ST_OK) {
        return status;
    }
    duration = lex_int(lex_get(line, "duration"), &status);
    if (status != ST_OK) {
        return status;
    }
    status = lex_id(lex_get(line, "host"), 16, host);
    if (status != ST_OK) {
        return status;
    }
    status = dom_host(host);
    if (status != ST_OK) {
        return status;
    }
    status = dom_check_window(start, duration, false, 0);
    if (status != ST_OK) {
        return status;
    }
    status = reg_get_room(registry, room_id, &room);
    if (status != ST_OK) {
        return status;
    }
    if (!reg_available(registry, room_id, start, duration)) {
        return ST_CONFLICT;
    }
    reg_next_booking_id(registry, booking_id, sizeof(booking_id));
    booking = dom_make_booking(booking_id, room_id, start, duration, host);
    reg_snapshot(registry, &pending);
    status = reg_add_booking(registry, &booking);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(journal, &pending);
    snprintf(out->rows[out->count++], OUT_WIDTH,
             "OK BOOK %s room=%s start=%" PRId64 " end=%" PRId64 " host=%s",
             booking_id, room_id, start, dom_end(&booking), host);
    return ST_OK;
}

StatusCode ops_cancel(Registry *registry, Journal *journal, const ParsedLine *line, OutLines *out) {
    static const char *required[] = {"booking"};
    char booking_id[MAX_ID];
    StatusCode status;
    Booking booking;
    Registry pending;
    status = lex_require(line, required, 1, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    status = lex_id(lex_get(line, "booking"), 12, booking_id);
    if (status != ST_OK) {
        return status;
    }
    status = reg_get_booking(registry, booking_id, &booking);
    if (status != ST_OK) {
        return status;
    }
    reg_snapshot(registry, &pending);
    status = reg_remove_booking(registry, booking_id, &booking);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(journal, &pending);
    snprintf(out->rows[out->count++], OUT_WIDTH, "OK CANCEL %s room=%s", booking_id, booking.room);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal, const ParsedLine *line, OutLines *out) {
    static const char *required[] = {"steps"};
    StatusCode status;
    int64_t steps;
    status = lex_require(line, required, 1, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    steps = lex_int(lex_get(line, "steps"), &status);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_rollback(journal, steps, registry);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out->rows[out->count++], OUT_WIDTH,
             "OK ROLLBACK steps=%" PRId64 " applied=%" PRId64, steps, steps);
    return ST_OK;
}
