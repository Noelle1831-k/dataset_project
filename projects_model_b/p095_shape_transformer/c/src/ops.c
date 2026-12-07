#include "common.h"

static void ops_fail(char out[OUT_LINE_MAX], const char *code) {
    snprintf(out, OUT_LINE_MAX, "ERR %s", code);
}

void ops_register(Registry *reg, Journal *journal, const Command *cmd,
                  char out[OUT_LINE_MAX]) {
    Shape shape;
    char error[8];
    if (dom_build_shape(cmd, &shape, error) != ST_OK) {
        ops_fail(out, error);
        return;
    }
    if (reg_get(reg, shape.ident) != NULL) {
        ops_fail(out, "EXISTS");
        return;
    }
    if (!reg_add(reg, &shape)) {
        ops_fail(out, "FULL");
        return;
    }
    const int version = jrn_commit(journal, reg);
    if (version < 0) {
        reg_remove(reg, shape.ident);
        ops_fail(out, "FULL");
        return;
    }
    snprintf(out, OUT_LINE_MAX, "OK REGISTER id=%s version=%d area=%" PRId64,
             shape.ident, version, dom_area(&shape));
}

void ops_transform(Registry *reg, Journal *journal, const Command *cmd,
                   char out[OUT_LINE_MAX]) {
    const char *ident = lex_arg(cmd, "id");
    const char *op = lex_arg(cmd, "op");
    if (ident == NULL || op == NULL) {
        ops_fail(out, "ARG");
        return;
    }
    const char *allowed[5];
    int allowed_n = 2;
    allowed[0] = "id";
    allowed[1] = "op";
    if (strcmp(op, "move") == 0) {
        allowed[allowed_n++] = "dx";
        allowed[allowed_n++] = "dy";
    } else if (strcmp(op, "scale") == 0) {
        allowed[allowed_n++] = "factor";
    } else if (strcmp(op, "rotate") == 0) {
        allowed[allowed_n++] = "angle";
    } else if (strcmp(op, "skew") == 0) {
        allowed[allowed_n++] = "sx";
    } else if (strcmp(op, "distort") == 0) {
        allowed[allowed_n++] = "amount";
    } else {
        ops_fail(out, "ARG");
        return;
    }
    char error[8];
    if (lex_require_keys(cmd, allowed, allowed_n, NULL, 0, error) != ST_OK) {
        ops_fail(out, error);
        return;
    }
    Shape *shape = reg_get(reg, ident);
    if (shape == NULL) {
        ops_fail(out, "NOT_FOUND");
        return;
    }
    if (strcmp(op, "move") == 0) {
        if (!lex_has_arg(cmd, "dx") && !lex_has_arg(cmd, "dy")) {
            ops_fail(out, "ARG");
            return;
        }
        int64_t dx = 0;
        int64_t dy = 0;
        const char *raw_dx = lex_has_arg(cmd, "dx") ? lex_arg(cmd, "dx") : "0";
        const char *raw_dy = lex_has_arg(cmd, "dy") ? lex_arg(cmd, "dy") : "0";
        if (lex_parse_int(raw_dx, -10000, 10000, &dx) != ST_OK ||
            lex_parse_int(raw_dy, -10000, 10000, &dy) != ST_OK) {
            ops_fail(out, "ARG");
            return;
        }
        shape->x += dx;
        shape->y += dy;
    } else if (strcmp(op, "scale") == 0) {
        int64_t factor = 0;
        if (!lex_has_arg(cmd, "factor") ||
            lex_parse_int(lex_arg(cmd, "factor"), 10, 400, &factor) != ST_OK) {
            ops_fail(out, "ARG");
            return;
        }
        shape->scale = (int)factor;
    } else if (strcmp(op, "rotate") == 0) {
        int64_t angle = 0;
        if (!lex_has_arg(cmd, "angle") ||
            lex_parse_int(lex_arg(cmd, "angle"), -3600, 3600, &angle) != ST_OK) {
            ops_fail(out, "ARG");
            return;
        }
        int next = (int)((shape->rot + angle) % 360);
        if (next < 0) {
            next += 360;
        }
        shape->rot = next;
    } else if (strcmp(op, "skew") == 0) {
        int64_t skew = 0;
        if (!lex_has_arg(cmd, "sx") ||
            lex_parse_int(lex_arg(cmd, "sx"), -80, 80, &skew) != ST_OK) {
            ops_fail(out, "ARG");
            return;
        }
        shape->skew = (int)skew;
    } else {
        int64_t amount = 0;
        if (!lex_has_arg(cmd, "amount") ||
            lex_parse_int(lex_arg(cmd, "amount"), 0, 50, &amount) != ST_OK) {
            ops_fail(out, "ARG");
            return;
        }
        shape->distort = (int)amount;
    }
    shape->transforms++;
    const int version = jrn_commit(journal, reg);
    if (version < 0) {
        ops_fail(out, "FULL");
        return;
    }
    snprintf(out, OUT_LINE_MAX,
             "OK TRANSFORM id=%s op=%s version=%d area=%" PRId64,
             shape->ident, op, version, dom_area(shape));
}

void ops_remove(Registry *reg, Journal *journal, const Command *cmd,
                char out[OUT_LINE_MAX]) {
    static const char *allowed[] = {"id"};
    static const char *required[] = {"id"};
    char error[8];
    if (lex_require_keys(cmd, allowed, 1, required, 1, error) != ST_OK) {
        ops_fail(out, error);
        return;
    }
    const char *ident = lex_arg(cmd, "id");
    if (reg_get(reg, ident) == NULL) {
        ops_fail(out, "NOT_FOUND");
        return;
    }
    reg_remove(reg, ident);
    const int version = jrn_commit(journal, reg);
    if (version < 0) {
        ops_fail(out, "FULL");
        return;
    }
    snprintf(out, OUT_LINE_MAX, "OK REMOVE id=%s version=%d", ident, version);
}

void ops_rollback(Registry *reg, Journal *journal, const Command *cmd,
                  char out[OUT_LINE_MAX]) {
    static const char *allowed[] = {"version"};
    static const char *required[] = {"version"};
    char error[8];
    if (lex_require_keys(cmd, allowed, 1, required, 1, error) != ST_OK) {
        ops_fail(out, error);
        return;
    }
    int64_t target = 0;
    if (lex_parse_int(lex_arg(cmd, "version"), 0, jrn_version(journal),
                      &target) != ST_OK) {
        ops_fail(out, "VERSION");
        return;
    }
    if (!jrn_restore(journal, reg, (int)target)) {
        ops_fail(out, "VERSION");
        return;
    }
    snprintf(out, OUT_LINE_MAX, "OK ROLLBACK version=%d shapes=%d",
             jrn_version(journal), reg_count(reg));
}
