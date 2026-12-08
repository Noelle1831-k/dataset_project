#include "common.h"

static StatusCode ops_decode_id(const char *token, char *vid) {
    return lex_parse_word(token, 1, 24, vid, ID_MAX);
}

StatusCode ops_register(Registry *reg, Journal *log, char (*args)[LEX_TOKEN_MAX],
                        int argc, Out *out) {
    char vid[ID_MAX];
    char route[ROUTE_MAX];
    int64_t capacity = 0;
    Vehicle vehicle;
    StatusCode st;
    if (argc != 4) {
        return ST_SYNTAX;
    }
    st = ops_decode_id(args[0], vid);
    if (st != ST_OK) {
        return st;
    }
    if (dom_mode_index(args[1]) < 0) {
        return ST_BAD_ARG;
    }
    st = lex_parse_word(args[2], 1, 16, route, ROUTE_MAX);
    if (st != ST_OK) {
        return st;
    }
    st = lex_parse_int(args[3], CAP_MIN, CAP_MAX, &capacity);
    if (st != ST_OK) {
        return st;
    }
    if (reg_find(reg, vid) >= 0) {
        return ST_EXISTS;
    }
    st = jrn_record(log, vid, NULL);
    if (st != ST_OK) {
        return st;
    }
    vehicle = dom_make_vehicle(vid, args[1], route, capacity);
    st = reg_add(reg, &vehicle);
    if (st != ST_OK) {
        log->len--;
        return st;
    }
    met_out_init(out);
    met_add(out, "OK REGISTER %s", vid);
    return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *log, char (*args)[LEX_TOKEN_MAX],
                      int argc, Out *out) {
    char vid[ID_MAX];
    int64_t stop = 0;
    int64_t delay = 0;
    int64_t passengers = 0;
    Vehicle snapshot;
    Vehicle *vehicle;
    int idx;
    StatusCode st;
    if (argc != 4) {
        return ST_SYNTAX;
    }
    st = ops_decode_id(args[0], vid);
    if (st != ST_OK) {
        return st;
    }
    idx = reg_find(reg, vid);
    if (idx < 0) {
        return ST_NOT_FOUND;
    }
    vehicle = &reg->items[idx];
    st = lex_parse_int(args[1], MIN_STOP_INDEX, MAX_STOP_INDEX, &stop);
    if (st != ST_OK) {
        return st;
    }
    st = lex_parse_int(args[2], MIN_DELAY_SEC, MAX_DELAY_SEC, &delay);
    if (st != ST_OK) {
        return st;
    }
    st = lex_parse_int(args[3], 0, vehicle->capacity, &passengers);
    if (st != ST_OK) {
        return st;
    }
    if (!dom_passengers_fit(vehicle, passengers)) {
        return ST_BAD_ARG;
    }
    snapshot = *vehicle;
    st = jrn_record(log, vid, &snapshot);
    if (st != ST_OK) {
        return st;
    }
    vehicle->stop_index = stop;
    vehicle->delay_sec = delay;
    vehicle->passengers = passengers;
    met_out_init(out);
    met_add(out, "OK UPDATE %s %s %" PRId64, vid, dom_status_of(vehicle),
            dom_score_of(vehicle));
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *log, char (*args)[LEX_TOKEN_MAX],
                      int argc, Out *out) {
    char vid[ID_MAX];
    Vehicle snapshot;
    int idx;
    StatusCode st;
    if (argc != 1) {
        return ST_SYNTAX;
    }
    st = ops_decode_id(args[0], vid);
    if (st != ST_OK) {
        return st;
    }
    idx = reg_find(reg, vid);
    if (idx < 0) {
        return ST_NOT_FOUND;
    }
    snapshot = reg->items[idx];
    st = jrn_record(log, vid, &snapshot);
    if (st != ST_OK) {
        return st;
    }
    reg_drop(reg, vid);
    met_out_init(out);
    met_add(out, "OK REMOVE %s", vid);
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *log, char (*args)[LEX_TOKEN_MAX],
                        int argc, Out *out) {
    int64_t count = 0;
    int64_t pending;
    int64_t restored;
    StatusCode st;
    if (argc != 1) {
        return ST_SYNTAX;
    }
    st = lex_parse_int(args[0], 1, MAX_ROLLBACK, &count);
    if (st != ST_OK) {
        return st;
    }
    pending = jrn_remaining(log);
    if (pending == 0) {
        return ST_EMPTY;
    }
    if (count > pending) {
        return ST_RANGE;
    }
    restored = jrn_replay(log, reg, count);
    met_out_init(out);
    met_add(out, "OK ROLLBACK %" PRId64 " %" PRId64, restored,
            jrn_remaining(log));
    return ST_OK;
}
