#include "common.h"

const char *dom_kind_name(ShapeKind kind) {
    if (kind == KIND_CIRCLE) {
        return "circle";
    }
    if (kind == KIND_POLYGON) {
        return "polygon";
    }
    return "rect";
}

int64_t dom_nominal_area(const Shape *shape) {
    if (shape->kind == KIND_RECT) {
        return shape->w * shape->h;
    }
    if (shape->kind == KIND_CIRCLE) {
        return (314 * shape->r * shape->r) / 100;
    }
    return (shape->w * shape->h * shape->sides) / 4;
}

int64_t dom_area(const Shape *shape) {
    int64_t numerator = dom_nominal_area(shape) * shape->scale;
    int skew = shape->skew < 0 ? -shape->skew : shape->skew;
    numerator *= 100 + skew;
    numerator *= 100 - shape->distort;
    return numerator / 1000000;
}

const char *dom_status(const Shape *shape) {
    const int64_t value = dom_area(shape);
    if (value < 100) {
        return "tiny";
    }
    if (value > 2000000) {
        return "large";
    }
    return "normal";
}

static bool dom_valid_ident(const char *value) {
    const size_t length = strlen(value);
    if (length < 1 || length > 16) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        if (!isalnum((unsigned char)value[i]) && value[i] != '_') {
            return false;
        }
    }
    return true;
}

StatusCode dom_build_shape(const Command *cmd, Shape *out, char error[8]) {
    if (!lex_has_arg(cmd, "id") || !lex_has_arg(cmd, "type")) {
        strcpy(error, "ARG");
        return ST_BAD_ARG;
    }
    const char *ident = lex_arg(cmd, "id");
    const char *type = lex_arg(cmd, "type");
    if (!dom_valid_ident(ident)) {
        strcpy(error, "ARG");
        return ST_BAD_ARG;
    }
    ShapeKind kind;
    if (strcmp(type, "rect") == 0) {
        kind = KIND_RECT;
    } else if (strcmp(type, "circle") == 0) {
        kind = KIND_CIRCLE;
    } else if (strcmp(type, "polygon") == 0) {
        kind = KIND_POLYGON;
    } else {
        strcpy(error, "TYPE");
        return ST_BAD_ARG;
    }
    const char *allowed[7];
    int allowed_n = 0;
    allowed[allowed_n++] = "id";
    allowed[allowed_n++] = "type";
    allowed[allowed_n++] = "x";
    allowed[allowed_n++] = "y";
    if (kind == KIND_CIRCLE) {
        allowed[allowed_n++] = "r";
    } else {
        allowed[allowed_n++] = "w";
        allowed[allowed_n++] = "h";
        if (kind == KIND_POLYGON) {
            allowed[allowed_n++] = "sides";
        }
    }
    if (allowed_n > 7) {
        strcpy(error, "ARG");
        return ST_BAD_ARG;
    }
    if (lex_require_keys(cmd, allowed, allowed_n, NULL, 0, error) != ST_OK) {
        return ST_BAD_ARG;
    }
    int64_t x = 0;
    int64_t y = 0;
    if (lex_has_arg(cmd, "x") &&
        lex_parse_int(lex_arg(cmd, "x"), -10000, 10000, &x) != ST_OK) {
        strcpy(error, "ARG");
        return ST_BAD_ARG;
    }
    if (lex_has_arg(cmd, "y") &&
        lex_parse_int(lex_arg(cmd, "y"), -10000, 10000, &y) != ST_OK) {
        strcpy(error, "ARG");
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(*out));
    strcpy(out->ident, ident);
    out->kind = kind;
    out->x = x;
    out->y = y;
    out->scale = 100;
    if (kind == KIND_CIRCLE) {
        int64_t radius = 0;
        if (!lex_has_arg(cmd, "r") ||
            lex_parse_int(lex_arg(cmd, "r"), 1, 10000, &radius) != ST_OK) {
            strcpy(error, "ARG");
            return ST_BAD_ARG;
        }
        out->r = radius;
        return ST_OK;
    }
    int64_t width = 0;
    int64_t height = 0;
    if (!lex_has_arg(cmd, "w") ||
        lex_parse_int(lex_arg(cmd, "w"), 1, 10000, &width) != ST_OK ||
        !lex_has_arg(cmd, "h") ||
        lex_parse_int(lex_arg(cmd, "h"), 1, 10000, &height) != ST_OK) {
        strcpy(error, "ARG");
        return ST_BAD_ARG;
    }
    out->w = width;
    out->h = height;
    if (kind == KIND_POLYGON) {
        int64_t sides = 0;
        const char *raw = lex_has_arg(cmd, "sides") ? lex_arg(cmd, "sides") : "5";
        if (lex_parse_int(raw, 3, 12, &sides) != ST_OK) {
            strcpy(error, "ARG");
            return ST_BAD_ARG;
        }
        out->sides = (int)sides;
    } else {
        out->sides = 4;
    }
    return ST_OK;
}
