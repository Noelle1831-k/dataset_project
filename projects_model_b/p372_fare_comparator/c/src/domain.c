#include "common.h"

bool dom_mode_ok(const char *mode) {
    if (strcmp(mode, "bus") == 0) {
        return true;
    }
    if (strcmp(mode, "rail") == 0) {
        return true;
    }
    if (strcmp(mode, "taxi") == 0) {
        return true;
    }
    return strcmp(mode, "rideshare") == 0;
}

int64_t dom_fare(const Provider *provider, int64_t distance_m, int64_t duration_s) {
    int64_t subtotal = provider->base;
    subtotal += (provider->per_km * distance_m) / 1000;
    subtotal += (provider->per_min * duration_s) / 60;
    return subtotal - (subtotal * provider->discount_bp) / 10000;
}

StatusCode dom_registration(const Args *args, Provider *out) {
    static const char *keys[] = {"provider", "mode", "base", "km", "min"};
    StatusCode status;
    status = lex_require(args, keys, 5);
    if (status != ST_OK) {
        return status;
    }
    status = lex_text(args, "provider", 16, out->ident, sizeof out->ident);
    if (status != ST_OK) {
        return status;
    }
    status = lex_text(args, "mode", 15, out->mode, sizeof out->mode);
    if (status != ST_OK || !dom_mode_ok(out->mode)) {
        return ST_BAD_ARG;
    }
    status = lex_int(args, "base", 0, 100000000, &out->base);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(args, "km", 0, 10000, &out->per_km);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(args, "min", 0, 10000, &out->per_min);
    if (status != ST_OK) {
        return status;
    }
    out->discount_bp = 0;
    return ST_OK;
}

StatusCode dom_update_request(const Args *args, char *ident, size_t cap,
                              int64_t *discount) {
    static const char *keys[] = {"provider", "discount"};
    StatusCode status = lex_require(args, keys, 2);
    if (status != ST_OK) {
        return status;
    }
    status = lex_text(args, "provider", 16, ident, cap);
    if (status != ST_OK) {
        return status;
    }
    return lex_int(args, "discount", 0, 9000, discount);
}

StatusCode dom_quote_request(const Args *args, char *route, size_t cap,
                             int64_t *distance, int64_t *duration) {
    static const char *keys[] = {"route", "distance_m", "duration_s"};
    StatusCode status = lex_require(args, keys, 3);
    if (status != ST_OK) {
        return status;
    }
    status = lex_text(args, "route", 24, route, cap);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(args, "distance_m", 1, 1000000, distance);
    if (status != ST_OK) {
        return status;
    }
    return lex_int(args, "duration_s", 1, 86400, duration);
}

StatusCode dom_filter_request(const Args *args, char *mode, size_t cap,
                              int64_t *maximum) {
    static const char *keys[] = {"mode", "max_fare"};
    StatusCode status = lex_require(args, keys, 2);
    if (status != ST_OK) {
        return status;
    }
    status = lex_text(args, "mode", 15, mode, cap);
    if (status != ST_OK || !dom_mode_ok(mode)) {
        return ST_BAD_ARG;
    }
    return lex_int(args, "max_fare", 0, 100000000, maximum);
}

StatusCode dom_k_request(const Args *args, int *limit) {
    static const char *keys[] = {"k"};
    int64_t value = 0;
    StatusCode status = lex_require(args, keys, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(args, "k", 1, 20, &value);
    if (status == ST_OK) {
        *limit = (int)value;
    }
    return status;
}

StatusCode dom_steps_request(const Args *args, int *steps) {
    static const char *keys[] = {"steps"};
    int64_t value = 0;
    StatusCode status = lex_require(args, keys, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(args, "steps", 1, 1000, &value);
    if (status == ST_OK) {
        *steps = (int)value;
    }
    return status;
}
