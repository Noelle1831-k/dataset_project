#include "common.h"

void out_add(OutLines *out, const char *text) {
    if (out->count >= OUT_ROWS) {
        return;
    }
    snprintf(out->rows[out->count], OUT_WIDTH, "%s", text);
    out->count++;
}

int64_t met_bp(int64_t minutes, int64_t window_minutes) {
    /* Explicit non-negative floor division avoids platform rounding differences. */
    if (window_minutes <= 0) {
        return 0;
    }
    return (minutes * 10000) / window_minutes;
}

StatusCode met_room(const Registry *registry, const char *room, RoomMetrics *out) {
    /* Roll up one room without exposing repository internals to formatters. */
    StatusCode status = reg_get_room(registry, room, &out->room);
    if (status != ST_OK) {
        return status;
    }
    out->count = reg_booking_count(registry, room);
    out->minutes = reg_booked_minutes(registry, room, 0, WEEK_MINUTES);
    out->util_bp = met_bp(out->minutes, WEEK_MINUTES);
    return ST_OK;
}

int64_t met_average_minutes(const Registry *registry) {
    int64_t total = 0;
    int64_t count = 0;
    for (int index = 0; index < registry->booking_count; index++) {
        total += registry->bookings[index].duration;
        count++;
    }
    if (count == 0) {
        return 0;
    }
    return total / count;
}

StatusCode met_render_room(const RoomMetrics *metrics, char *out, size_t size) {
    snprintf(out, size,
             "OK ROOM %s capacity=%" PRId64 " floor=%" PRId64
             " bookings=%" PRId64 " minutes=%" PRId64 " util_bp=%" PRId64,
             metrics->room.id, metrics->room.capacity, metrics->room.floor,
             metrics->count, metrics->minutes, metrics->util_bp);
    return ST_OK;
}

StatusCode met_render_find(const Room *room, char *out, size_t size) {
    snprintf(out, size, "ROOM %s floor=%" PRId64 " capacity=%" PRId64,
             room->id, room->floor, room->capacity);
    return ST_OK;
}

StatusCode met_render_rank(int64_t position, const RankRow *row, char *out, size_t size) {
    snprintf(out, size, "RANK %" PRId64 " %s minutes=%" PRId64 " util_bp=%" PRId64,
             position, row->id, row->minutes, row->util_bp);
    return ST_OK;
}

const char *met_error(StatusCode status) {
    switch (status) {
    case ST_SYNTAX: return "SYNTAX";
    case ST_BAD_ARG: return "ARG";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EXISTS: return "EXISTS";
    case ST_CONFLICT: return "CONFLICT";
    case ST_RANGE: return "RANGE";
    case ST_STATE: return "STATE";
    case ST_UNKNOWN: return "UNKNOWN";
    case ST_LIMIT: return "LIMIT";
    default: return "STATE";
    }
}
