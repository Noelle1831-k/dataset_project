#include "common.h"

static i64 blend(i64 lo_value, i64 hi_value, i64 lo_pos, i64 hi_pos, i64 at) {
    return (lo_value * (hi_pos - at) + hi_value * (at - lo_pos)) / (hi_pos - lo_pos);
}

StatusCode ops_define(Registry *registry, Journal *journal, const FieldMap *fields, char *out, size_t size) {
    static const char *const REQUIRED[] = {"id", "type", "angle"};
    StatusCode status = lex_require(fields, REQUIRED, 3);
    if (status != ST_OK) {
        return status;
    }
    char gid[GM_MAX_ID + 1];
    char gtype[8];
    i64 angle = 0;
    status = lex_id(fields, gid, sizeof(gid));
    if (status == ST_OK) {
        status = lex_type(fields, gtype, sizeof(gtype));
    }
    if (status == ST_OK) {
        status = lex_int(fields, "angle", 0, 359, &angle);
    }
    if (status != ST_OK) {
        return status;
    }
    if (reg_get(registry, gid) != NULL) {
        return ST_DUP_ID;
    }
    jrn_record(journal, registry);
    Gradient gradient;
    dom_init(&gradient, gid, gtype, angle);
    (void)reg_add(registry, &gradient);
    snprintf(out, size, "OK DEFINE id=%s type=%s angle=%" PRId64 " stops=0", gid, gtype, angle);
    return ST_OK;
}

StatusCode ops_stop(Registry *registry, Journal *journal, const FieldMap *fields, char *out, size_t size) {
    static const char *const REQUIRED[] = {"id", "at", "color", "alpha"};
    StatusCode status = lex_require(fields, REQUIRED, 4);
    if (status != ST_OK) {
        return status;
    }
    char gid[GM_MAX_ID + 1];
    i64 pos = 0;
    i64 rgb[3] = {0, 0, 0};
    i64 alpha = 0;
    status = lex_id(fields, gid, sizeof(gid));
    if (status == ST_OK) {
        status = lex_int(fields, "at", 0, 10000, &pos);
    }
    if (status == ST_OK) {
        status = lex_color(fields, rgb);
    }
    if (status == ST_OK) {
        status = lex_int(fields, "alpha", 0, 255, &alpha);
    }
    if (status != ST_OK) {
        return status;
    }
    Gradient *gradient = reg_get(registry, gid);
    if (gradient == NULL) {
        return ST_NOT_FOUND;
    }
    if (dom_find(gradient, pos) == NULL && gradient->stop_count >= GM_MAX_STOPS) {
        return ST_LIMIT;
    }
    jrn_record(journal, registry);
    Stop stop;
    stop.pos = pos;
    stop.r = rgb[0];
    stop.g = rgb[1];
    stop.b = rgb[2];
    stop.alpha = alpha;
    (void)dom_put_stop(gradient, &stop);
    snprintf(out, size, "OK STOP id=%s at=%" PRId64 " stops=%d", gid, pos, gradient->stop_count);
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal, const FieldMap *fields, char *out, size_t size) {
    static const char *const REQUIRED[] = {"id"};
    StatusCode status = lex_require(fields, REQUIRED, 1);
    if (status != ST_OK) {
        return status;
    }
    char gid[GM_MAX_ID + 1];
    status = lex_id(fields, gid, sizeof(gid));
    if (status != ST_OK) {
        return status;
    }
    if (!lex_has(fields, "type") && !lex_has(fields, "angle") && !lex_has(fields, "opacity")) {
        return ST_BAD_ARG;
    }
    Gradient *gradient = reg_get(registry, gid);
    if (gradient == NULL) {
        return ST_NOT_FOUND;
    }
    char gtype[8];
    i64 angle = gradient->angle;
    i64 opacity = gradient->opacity;
    snprintf(gtype, sizeof(gtype), "%s", gradient->type);
    if (lex_has(fields, "type")) {
        status = lex_type(fields, gtype, sizeof(gtype));
        if (status != ST_OK) {
            return status;
        }
    }
    if (lex_has(fields, "angle")) {
        status = lex_int(fields, "angle", 0, 359, &angle);
        if (status != ST_OK) {
            return status;
        }
    }
    if (lex_has(fields, "opacity")) {
        status = lex_int(fields, "opacity", 0, 100, &opacity);
        if (status != ST_OK) {
            return status;
        }
    }
    jrn_record(journal, registry);
    snprintf(gradient->type, sizeof(gradient->type), "%s", gtype);
    gradient->angle = angle;
    gradient->opacity = opacity;
    snprintf(out, size, "OK UPDATE id=%s type=%s angle=%" PRId64 " opacity=%" PRId64,
             gid, gtype, angle, opacity);
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, Journal *journal, const FieldMap *fields, char *out, size_t size) {
    static const char *const REQUIRED[] = {"id"};
    StatusCode status = lex_require(fields, REQUIRED, 1);
    if (status != ST_OK) {
        return status;
    }
    char gid[GM_MAX_ID + 1];
    status = lex_id(fields, gid, sizeof(gid));
    if (status != ST_OK) {
        return status;
    }
    if (reg_get(registry, gid) == NULL) {
        return ST_NOT_FOUND;
    }
    jrn_record(journal, registry);
    (void)reg_remove(registry, gid);
    snprintf(out, size, "OK REMOVE id=%s", gid);
    return ST_OK;
}

StatusCode ops_sample(Registry *registry, Journal *journal, const FieldMap *fields, char *out, size_t size) {
    static const char *const REQUIRED[] = {"id", "at"};
    (void)journal;
    StatusCode status = lex_require(fields, REQUIRED, 2);
    if (status != ST_OK) {
        return status;
    }
    char gid[GM_MAX_ID + 1];
    i64 at = 0;
    status = lex_id(fields, gid, sizeof(gid));
    if (status == ST_OK) {
        status = lex_int(fields, "at", 0, 10000, &at);
    }
    if (status != ST_OK) {
        return status;
    }
    Gradient *gradient = reg_get(registry, gid);
    if (gradient == NULL) {
        return ST_NOT_FOUND;
    }
    if (gradient->stop_count == 0) {
        return ST_EMPTY;
    }
    i64 rgb[3] = {0, 0, 0};
    i64 alpha = 0;
    const char *mode = "between";
    const Stop *exact = dom_find_const(gradient, at);
    if (exact != NULL) {
        rgb[0] = exact->r;
        rgb[1] = exact->g;
        rgb[2] = exact->b;
        alpha = exact->alpha;
        mode = "exact";
    } else if (at < gradient->stops[0].pos) {
        rgb[0] = gradient->stops[0].r;
        rgb[1] = gradient->stops[0].g;
        rgb[2] = gradient->stops[0].b;
        alpha = gradient->stops[0].alpha;
        mode = "clamp_lo";
    } else if (at > gradient->stops[gradient->stop_count - 1].pos) {
        int last = gradient->stop_count - 1;
        rgb[0] = gradient->stops[last].r;
        rgb[1] = gradient->stops[last].g;
        rgb[2] = gradient->stops[last].b;
        alpha = gradient->stops[last].alpha;
        mode = "clamp_hi";
    } else {
        int index = 0;
        while (gradient->stops[index].pos <= at) {
            index += 1;
        }
        const Stop *low = &gradient->stops[index - 1];
        const Stop *high = &gradient->stops[index];
        rgb[0] = blend(low->r, high->r, low->pos, high->pos, at);
        rgb[1] = blend(low->g, high->g, low->pos, high->pos, at);
        rgb[2] = blend(low->b, high->b, low->pos, high->pos, at);
        alpha = blend(low->alpha, high->alpha, low->pos, high->pos, at);
    }
    char color[8];
    dom_format_color(rgb, color, sizeof(color));
    snprintf(out, size, "OK SAMPLE id=%s at=%" PRId64 " color=%s alpha=%" PRId64 " mode=%s",
             gid, at, color, alpha, mode);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal, const FieldMap *fields, char *out, size_t size) {
    static const char *const REQUIRED[] = {"n"};
    StatusCode status = lex_require(fields, REQUIRED, 1);
    if (status != ST_OK) {
        return status;
    }
    i64 steps = 0;
    status = lex_int(fields, "n", 1, 1000, &steps);
    if (status != ST_OK) {
        return status;
    }
    i64 applied = jrn_rollback(journal, registry, steps);
    snprintf(out, size, "OK ROLLBACK applied=%" PRId64 " depth=%d", applied, jrn_depth(journal));
    return ST_OK;
}
