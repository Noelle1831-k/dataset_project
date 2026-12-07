#include "common.h"

static StatusCode handle_find(const Registry *registry, const ParsedLine *line, OutLines *out) {
    static const char *required[] = {"start", "duration", "seats"};
    static const char *optional[] = {"floor"};
    StatusCode status;
    int64_t start;
    int64_t duration;
    int64_t seats;
    int64_t floor = 0;
    bool has_floor;
    Room rooms[MAX_ROOMS];
    int count = 0;
    char text[OUT_WIDTH];
    status = lex_require(line, required, 3, optional, 1);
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
    seats = lex_int(lex_get(line, "seats"), &status);
    if (status != ST_OK) {
        return status;
    }
    status = dom_check_window(start, duration, true, seats);
    if (status != ST_OK) {
        return status;
    }
    has_floor = lex_get(line, "floor") != NULL;
    if (has_floor) {
        floor = lex_int(lex_get(line, "floor"), &status);
        if (status != ST_OK) {
            return status;
        }
    }
    status = srch_available(registry, start, duration, seats, has_floor, floor, rooms, &count);
    if (status != ST_OK) {
        return status;
    }
    snprintf(text, sizeof(text), "OK FIND count=%d", count);
    out_add(out, text);
    for (int index = 0; index < count; index++) {
        if (out->count >= OUT_ROWS) {
            break;
        }
        met_render_find(&rooms[index], out->rows[out->count], OUT_WIDTH);
        out->count++;
    }
    return ST_OK;
}

static StatusCode handle_inspect(const Registry *registry, const ParsedLine *line, OutLines *out) {
    static const char *required[] = {"room"};
    StatusCode status;
    char room_id[MAX_ID];
    RoomMetrics metrics;
    status = lex_require(line, required, 1, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    status = lex_id(lex_get(line, "room"), 12, room_id);
    if (status != ST_OK) {
        return status;
    }
    status = met_room(registry, room_id, &metrics);
    if (status != ST_OK) {
        return status;
    }
    met_render_room(&metrics, out->rows[out->count], OUT_WIDTH);
    out->count++;
    return ST_OK;
}

static StatusCode handle_leaderboard(const Registry *registry, const ParsedLine *line, OutLines *out) {
    static const char *required[] = {"k"};
    static const char *optional[] = {"from", "to"};
    StatusCode status;
    int64_t limit;
    int64_t from = 0;
    int64_t to = WEEK_MINUTES;
    RankRow rows[MAX_ROOMS];
    int count = 0;
    char text[OUT_WIDTH];
    status = lex_require(line, required, 1, optional, 2);
    if (status != ST_OK) {
        return status;
    }
    limit = lex_int(lex_get(line, "k"), &status);
    if (status != ST_OK) {
        return status;
    }
    if (lex_get(line, "from") != NULL) {
        from = lex_int(lex_get(line, "from"), &status);
        if (status != ST_OK) {
            return status;
        }
    }
    if (lex_get(line, "to") != NULL) {
        to = lex_int(lex_get(line, "to"), &status);
        if (status != ST_OK) {
            return status;
        }
    }
    status = srch_leaderboard(registry, limit, from, to, rows, &count);
    if (status != ST_OK) {
        return status;
    }
    snprintf(text, sizeof(text), "OK LEADERBOARD n=%d", count);
    out_add(out, text);
    for (int index = 0; index < count; index++) {
        if (out->count >= OUT_ROWS) {
            break;
        }
        met_render_rank((int64_t)index + 1, &rows[index], out->rows[out->count], OUT_WIDTH);
        out->count++;
    }
    return ST_OK;
}

static StatusCode dispatch(Registry *registry, Journal *journal, const char *line,
                           OutLines *out, bool *stop) {
    ParsedLine parsed;
    bool blank = false;
    StatusCode status = lex_parse(line, &parsed, &blank);
    *stop = false;
    if (status != ST_OK || blank) {
        return status;
    }
    if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
        if (parsed.count != 0) {
            return ST_SYNTAX;
        }
        *stop = true;
        return ST_OK;
    }
    if (strcmp(parsed.command, "ADD_ROOM") == 0) {
        return ops_add_room(registry, journal, &parsed, out);
    }
    if (strcmp(parsed.command, "BOOK") == 0) {
        return ops_book(registry, journal, &parsed, out);
    }
    if (strcmp(parsed.command, "CANCEL") == 0) {
        return ops_cancel(registry, journal, &parsed, out);
    }
    if (strcmp(parsed.command, "ROLLBACK") == 0) {
        return ops_rollback(registry, journal, &parsed, out);
    }
    if (strcmp(parsed.command, "FIND") == 0) {
        return handle_find(registry, &parsed, out);
    }
    if (strcmp(parsed.command, "INSPECT") == 0) {
        return handle_inspect(registry, &parsed, out);
    }
    if (strcmp(parsed.command, "LEADERBOARD") == 0) {
        return handle_leaderboard(registry, &parsed, out);
    }
    return ST_UNKNOWN;
}

int main(void) {
    /* The stdin loop keeps protocol errors recoverable and always exits zero. */
    Registry registry;
    static Journal journal;
    char line[1024];
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        OutLines out;
        bool stop = false;
        memset(&out, 0, sizeof(out));
        StatusCode status = dispatch(&registry, &journal, line, &out, &stop);
        if (status != ST_OK) {
            printf("ERR %s\n", met_error(status));
            continue;
        }
        for (int index = 0; index < out.count; index++) {
            printf("%s\n", out.rows[index]);
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
