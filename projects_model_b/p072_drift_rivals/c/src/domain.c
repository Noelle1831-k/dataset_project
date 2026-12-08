#include "common.h"

static const char *const DOMAIN_KEYS[] = {"id", "car", "power", "control"};
static const char *const RUN_KEYS[] = {"id", "points", "combo", "clean"};
static const char *const UPDATE_KEYS[] = {"id", "field", "value"};

bool dom_is_car(const char *car) {
    return strcmp(car, "AE86") == 0 || strcmp(car, "S15") == 0 ||
           strcmp(car, "RX7") == 0 || strcmp(car, "GT86") == 0 ||
           strcmp(car, "SUPRA") == 0;
}

StatusCode dom_make_rival(const ParsedLine *line, Rival *out) {
    const char *value;
    StatusCode status;
    status = lex_require_exact(line, DOMAIN_KEYS, 4);
    if (status != ST_OK) {
        return status;
    }
    memset(out, 0, sizeof(*out));
    status = lex_identifier(lex_value(line, "id"), out->id);
    if (status != ST_OK) {
        return status;
    }
    value = lex_value(line, "car");
    if (strlen(value) >= sizeof(out->car)) {
        return ST_RANGE;
    }
    strcpy(out->car, value);
    for (size_t i = 0; out->car[i] != '\0'; ++i) {
        out->car[i] = (char)toupper((unsigned char)out->car[i]);
    }
    if (!dom_is_car(out->car)) {
        return ST_RANGE;
    }
    status = lex_i64(lex_value(line, "power"), 1, 600, &out->power);
    if (status != ST_OK) {
        return status;
    }
    return lex_i64(lex_value(line, "control"), 1, 100, &out->control);
}

StatusCode dom_parse_run(const ParsedLine *line, RunArgs *out) {
    StatusCode status = lex_require_exact(line, RUN_KEYS, 4);
    if (status != ST_OK) {
        return status;
    }
    memset(out, 0, sizeof(*out));
    status = lex_identifier(lex_value(line, "id"), out->id);
    if (status != ST_OK) {
        return status;
    }
    status = lex_i64(lex_value(line, "points"), 0, 10000, &out->points);
    if (status != ST_OK) {
        return status;
    }
    status = lex_i64(lex_value(line, "combo"), 0, 200, &out->combo);
    if (status != ST_OK) {
        return status;
    }
    return lex_flag(lex_value(line, "clean"), &out->clean);
}

StatusCode dom_parse_update(const ParsedLine *line, UpdateArgs *out) {
    StatusCode status = lex_require_exact(line, UPDATE_KEYS, 3);
    const char *field;
    if (status != ST_OK) {
        return status;
    }
    memset(out, 0, sizeof(*out));
    status = lex_identifier(lex_value(line, "id"), out->id);
    if (status != ST_OK) {
        return status;
    }
    field = lex_value(line, "field");
    if (strcmp(field, "power") != 0 && strcmp(field, "control") != 0) {
        return ST_RANGE;
    }
    strcpy(out->field, field);
    status = lex_i64(lex_value(line, "value"), 1, 600, &out->value);
    if (status != ST_OK) {
        return status;
    }
    if (strcmp(field, "control") == 0) {
        status = lex_i64(lex_value(line, "value"), 1, 100, &out->value);
    }
    return status;
}

int64_t dom_score_run(int64_t points, int64_t combo, int64_t control, bool clean) {
    int64_t multiplier = 100 + combo + control / 10 + (clean ? 20 : 0);
    return points * multiplier / 100;
}

int64_t dom_note_run(Rival *rival, int64_t points, int64_t combo, bool clean) {
    int64_t score = dom_score_run(points, combo, rival->control, clean);
    rival->runs += 1;
    rival->total += score;
    rival->last = score;
    if (score > rival->best) {
        rival->best = score;
    }
    return score;
}
