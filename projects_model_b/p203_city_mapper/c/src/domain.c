#include "common.h"

bool dom_valid_id(const char *value) {
    size_t length;
    size_t index;
    if (value == NULL) return false;
    length = strlen(value);
    if (length == 0 || length >= DOM_ID_CAP) return false;
    if (!isalnum((unsigned char)value[0])) return false;
    for (index = 0; index < length; index++) {
        unsigned char ch = (unsigned char)value[index];
        if (!(isalnum(ch) || ch == '_' || ch == '-')) return false;
    }
    return true;
}

StatusCode dom_check_int(int64_t value, int64_t low, int64_t high, int64_t *out) {
    if (value < low || value > high) return ST_BAD_ARG;
    *out = value;
    return ST_OK;
}

StatusCode dom_mode(const char *value, char *out) {
    if (value == NULL) return ST_BAD_ARG;
    if (strcmp(value, "walk") != 0 && strcmp(value, "cycle") != 0 &&
        strcmp(value, "bus") != 0 && strcmp(value, "rail") != 0) {
        return ST_BAD_ARG;
    }
    snprintf(out, DOM_MODE_CAP, "%s", value);
    return ST_OK;
}

StatusCode dom_status(const char *value, char *out) {
    if (value == NULL) return ST_BAD_ARG;
    if (strcmp(value, "open") != 0 && strcmp(value, "closed") != 0) return ST_BAD_ARG;
    snprintf(out, DOM_STATUS_CAP, "%s", value);
    return ST_OK;
}

StatusCode dom_build_station(const Line *line, Station *out) {
    const char *id = lex_text(line, "id");
    int64_t value;
    StatusCode status;
    if (!dom_valid_id(id)) return ST_BAD_ARG;
    memset(out, 0, sizeof(*out));
    snprintf(out->id, sizeof(out->id), "%s", id);
    status = lex_int(line, "zone", true, 0, &value);
    if (status != ST_OK || dom_check_int(value, 1, 10, &out->zone) != ST_OK) {
        return ST_BAD_ARG;
    }
    status = lex_int(line, "hub", true, 0, &value);
    if (status != ST_OK || dom_check_int(value, 0, 1, &out->hub) != ST_OK) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode dom_build_route(const Line *line, Route *out) {
    const char *id = lex_text(line, "id");
    const char *from = lex_text(line, "from");
    const char *to = lex_text(line, "to");
    int64_t value;
    StatusCode status;
    if (!dom_valid_id(id) || !dom_valid_id(from) || !dom_valid_id(to)) return ST_BAD_ARG;
    if (strcmp(from, to) == 0) return ST_BAD_ARG;
    memset(out, 0, sizeof(*out));
    snprintf(out->id, sizeof(out->id), "%s", id);
    snprintf(out->from, sizeof(out->from), "%s", from);
    snprintf(out->to, sizeof(out->to), "%s", to);
    if (dom_mode(lex_text(line, "mode"), out->mode) != ST_OK) return ST_BAD_ARG;
    status = lex_int(line, "minutes", true, 0, &value);
    if (status != ST_OK || dom_check_int(value, 1, 1440, &out->minutes) != ST_OK) {
        return ST_BAD_ARG;
    }
    status = lex_int(line, "distance", true, 0, &value);
    if (status != ST_OK || dom_check_int(value, 1, 100000, &out->distance) != ST_OK) {
        return ST_BAD_ARG;
    }
    status = lex_int(line, "fare", true, 0, &value);
    if (status != ST_OK || dom_check_int(value, 0, 100000, &out->fare) != ST_OK) {
        return ST_BAD_ARG;
    }
    status = lex_int(line, "emission", true, 0, &value);
    if (status != ST_OK || dom_check_int(value, 0, 100000, &out->emission) != ST_OK) {
        return ST_BAD_ARG;
    }
    status = lex_int(line, "traffic", false, 0, &value);
    if (status != ST_OK || dom_check_int(value, 0, 5000, &out->traffic) != ST_OK) {
        return ST_BAD_ARG;
    }
    snprintf(out->status, sizeof(out->status), "open");
    return ST_OK;
}

int64_t dom_effective_minutes(const Route *route) {
    return (route->minutes * (10000 + route->traffic) + 9999) / 10000;
}
