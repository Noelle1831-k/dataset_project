#include "common.h"

static const char *INIT_KEYS[] = {"cash", "rooms", "staff"};
static const char *BOOK_KEYS[] = {"id", "type", "nights", "guests", "rate"};
static const char *MODIFY_KEYS[] = {"id", "nights", "guests", "rate"};
static const char *CANCEL_KEYS[] = {"id"};
static const char *STEP_KEYS[] = {"days"};
static const char *ROLLBACK_KEYS[] = {"steps"};

static void copy_error(char *out, size_t cap, const char *text) {
    snprintf(out, cap, "%s", text);
}

StatusCode ops_initialize(App *app, const LexLine *line, char *out, size_t cap) {
    const char *values[3];
    int64_t cash;
    int64_t rooms;
    int64_t staff;
    if (lex_require(line, INIT_KEYS, 3, values) != ST_OK
        || !lex_int(values[0], 0, 1000000000, &cash)
        || !lex_int(values[1], 1, 500, &rooms)
        || !lex_int(values[2], 1, 200, &staff)) {
        copy_error(out, cap, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    memset(&app->core, 0, sizeof(app->core));
    app->core.initialized = true;
    app->core.cash = cash;
    app->core.rooms = (int)rooms;
    app->core.staff = (int)staff;
    app->core.rating = 7000;
    jrn_clear(&app->journal);
    snprintf(out, cap, "OK hotel=open cash=%" PRId64 " rooms=%d staff=%d",
             cash, (int)rooms, (int)staff);
    return ST_OK;
}

StatusCode ops_book(App *app, const LexLine *line, char *out, size_t cap) {
    if (!app->core.initialized) {
        copy_error(out, cap, "ERR EMPTY");
        return ST_EMPTY;
    }
    const char *values[5];
    RoomKind kind;
    int64_t nights;
    int64_t guests;
    int64_t rate;
    if (lex_require(line, BOOK_KEYS, 5, values) != ST_OK
        || !lex_id_valid(values[0])
        || !dom_kind_from_name(values[1], &kind)
        || !lex_int(values[2], 1, 30, &nights)
        || !lex_int(values[3], 1, 4, &guests)
        || !lex_int(values[4], 1, 1000000, &rate)) {
        copy_error(out, cap, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    Registry *reg = &app->core.registry;
    if (reg_contains(reg, values[0])) {
        copy_error(out, cap, "ERR DUPLICATE");
        return ST_DUPLICATE;
    }
    if ((int)guests > dom_capacity(kind)) {
        copy_error(out, cap, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    if (reg_used_rooms(reg, kind) >= dom_inventory(app->core.rooms, kind)) {
        copy_error(out, cap, "ERR FULL");
        return ST_FULL;
    }
    Booking booking;
    if (dom_build(values[0], kind, (int)nights, (int)guests, rate,
                  &booking) != ST_OK) {
        copy_error(out, cap, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    jrn_capture(&app->journal, &app->core);
    if (reg_append(reg, &booking) != ST_OK) {
        copy_error(out, cap, "ERR FULL");
        return ST_FULL;
    }
    snprintf(out, cap, "OK booking=%s type=%s nights=%d guests=%d rate=%" PRId64,
             booking.id, dom_kind_name(kind), (int)nights, (int)guests, rate);
    return ST_OK;
}

StatusCode ops_modify(App *app, const LexLine *line, char *out, size_t cap) {
    if (!app->core.initialized) {
        copy_error(out, cap, "ERR EMPTY");
        return ST_EMPTY;
    }
    const char *values[4];
    int64_t nights;
    int64_t guests;
    int64_t rate;
    if (lex_require(line, MODIFY_KEYS, 4, values) != ST_OK
        || !lex_id_valid(values[0])
        || !lex_int(values[1], 1, 30, &nights)
        || !lex_int(values[2], 1, 4, &guests)
        || !lex_int(values[3], 1, 1000000, &rate)) {
        copy_error(out, cap, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    Booking *record = reg_find(&app->core.registry, values[0]);
    if (record == NULL) {
        copy_error(out, cap, "ERR NOT_FOUND");
        return ST_NOT_FOUND;
    }
    if (record->status != BOOK_ACTIVE) {
        copy_error(out, cap, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    int consumed = record->nights - record->remaining;
    int next_remaining = (int)nights - consumed;
    if (next_remaining <= 0 || (int)guests > dom_capacity(record->kind)) {
        copy_error(out, cap, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    jrn_capture(&app->journal, &app->core);
    record->nights = (int)nights;
    record->remaining = next_remaining;
    record->guests = (int)guests;
    record->rate = rate;
    snprintf(out, cap, "OK booking=%s nights=%d guests=%d rate=%" PRId64,
             values[0], (int)nights, (int)guests, rate);
    return ST_OK;
}

StatusCode ops_cancel(App *app, const LexLine *line, char *out, size_t cap) {
    if (!app->core.initialized) {
        copy_error(out, cap, "ERR EMPTY");
        return ST_EMPTY;
    }
    const char *values[1];
    if (lex_require(line, CANCEL_KEYS, 1, values) != ST_OK
        || !lex_id_valid(values[0])) {
        copy_error(out, cap, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    Booking *record = reg_find(&app->core.registry, values[0]);
    if (record == NULL) {
        copy_error(out, cap, "ERR NOT_FOUND");
        return ST_NOT_FOUND;
    }
    if (record->status != BOOK_ACTIVE) {
        copy_error(out, cap, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    int64_t fee = record->rate * record->remaining / 4;
    jrn_capture(&app->journal, &app->core);
    record->status = BOOK_CANCELLED;
    ++app->core.cancelled;
    app->core.cash += fee;
    app->core.revenue += fee;
    app->core.rating = dom_clamp_rating(app->core.rating - 200);
    snprintf(out, cap, "OK booking=%s fee=%" PRId64, values[0], fee);
    return ST_OK;
}

StatusCode ops_step(App *app, const LexLine *line, char *out, size_t cap) {
    if (!app->core.initialized) {
        copy_error(out, cap, "ERR EMPTY");
        return ST_EMPTY;
    }
    const char *values[1];
    int64_t days;
    if (lex_require(line, STEP_KEYS, 1, values) != ST_OK
        || !lex_int(values[0], 1, 30, &days)) {
        copy_error(out, cap, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    jrn_capture(&app->journal, &app->core);
    int64_t earned = 0;
    int finished = 0;
    int64_t service_limit = (int64_t)app->core.staff * 8;
    for (int day_index = 0; day_index < (int)days; ++day_index) {
        for (int i = 0; i < app->core.registry.count; ++i) {
            Booking *record = &app->core.registry.items[i];
            if (record->status != BOOK_ACTIVE) {
                continue;
            }
            earned += record->rate;
            app->core.cash += record->rate;
            app->core.revenue += record->rate;
            --record->remaining;
            if (record->remaining == 0) {
                record->status = BOOK_COMPLETED;
                ++app->core.completed;
                ++finished;
            }
        }
        int64_t load = 0;
        for (int i = 0; i < app->core.registry.count; ++i) {
            Booking *record = &app->core.registry.items[i];
            if (record->status == BOOK_ACTIVE) {
                load += record->guests;
            }
        }
        if (load > 0 && load <= service_limit) {
            app->core.rating = dom_clamp_rating(app->core.rating + 20);
        } else if (load > service_limit) {
            int64_t raw_penalty = (load - service_limit) * 100 / service_limit;
            int64_t penalty = raw_penalty > 500 ? 500 : raw_penalty;
            app->core.rating = dom_clamp_rating(app->core.rating - penalty);
        }
        ++app->core.day;
    }
    snprintf(out, cap,
             "OK day=%d revenue=%" PRId64 " completed=%d rating=%" PRId64,
             app->core.day, earned, finished, app->core.rating);
    return ST_OK;
}

StatusCode ops_rollback(App *app, const LexLine *line, char *out, size_t cap) {
    if (!app->core.initialized) {
        copy_error(out, cap, "ERR EMPTY");
        return ST_EMPTY;
    }
    const char *values[1];
    int64_t steps;
    if (lex_require(line, ROLLBACK_KEYS, 1, values) != ST_OK
        || !lex_int(values[0], 1, 64, &steps)) {
        copy_error(out, cap, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    CoreState restored;
    if (!jrn_rollback(&app->journal, (int)steps, &restored)) {
        copy_error(out, cap, "ERR EMPTY");
        return ST_EMPTY;
    }
    app->core = restored;
    snprintf(out, cap, "OK day=%d active=%d journal=%d",
             app->core.day, reg_active_count(&app->core.registry),
             jrn_size(&app->journal));
    return ST_OK;
}
