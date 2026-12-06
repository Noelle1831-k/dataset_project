#include "app.h"

static int fail(const char *code) {
    printf("ERR %s\n", code);
    return 0;
}

static int inside_canvas(const State *state, const Shape *shape) {
    if (shape->x < 0 || shape->y < 0) {
        return 0;
    }
    if (shape->x + shape->w > state->cw || shape->y + shape->h > state->ch) {
        return 0;
    }
    return 1;
}

int cmd_canvas(State *state, char toks[][MAX_TOKEN_LEN], int n) {
    long long width;
    long long height;
    if (n != 3) {
        return fail("SYNTAX");
    }
    if (!parse_integer(toks[1], &width) || !parse_integer(toks[2], &height)) {
        return fail("ARG");
    }
    if (!in_range(width, 1, 100000) || !in_range(height, 1, 100000)) {
        return fail("ARG");
    }
    state_init(state, width, height);
    printf("OK CANVAS %lld %lld\n", width, height);
    return 1;
}

int cmd_def(State *state, char toks[][MAX_TOKEN_LEN], int n) {
    Shape candidate;
    long long x;
    long long y;
    long long w;
    long long h;
    if (n != 7) {
        return fail("SYNTAX");
    }
    if (!valid_id(toks[1]) || !valid_kind(toks[2])) {
        return fail("ARG");
    }
    if (!parse_integer(toks[3], &x) || !parse_integer(toks[4], &y) ||
        !parse_integer(toks[5], &w) || !parse_integer(toks[6], &h)) {
        return fail("ARG");
    }
    if (!in_range(x, 0, 100000) || !in_range(y, 0, 100000)) {
        return fail("ARG");
    }
    if (!in_range(w, 1, 100000) || !in_range(h, 1, 100000)) {
        return fail("ARG");
    }
    if (find_index(state, toks[1]) >= 0) {
        return fail("DUP");
    }
    memset(&candidate, 0, sizeof(candidate));
    snprintf(candidate.id, sizeof(candidate.id), "%s", toks[1]);
    snprintf(candidate.kind, sizeof(candidate.kind), "%s", toks[2]);
    candidate.x = x;
    candidate.y = y;
    candidate.w = w;
    candidate.h = h;
    if (!inside_canvas(state, &candidate)) {
        return fail("BOUNDS");
    }
    if (!add_shape(state, &candidate)) {
        return fail("FULL");
    }
    record(state, "DEF", &state->shapes[state->count - 1]);
    printf("OK DEF %s\n", toks[1]);
    return 1;
}

int cmd_apply(State *state, char toks[][MAX_TOKEN_LEN], int n) {
    int index;
    Shape old;
    Shape candidate;
    const char *op;
    if (n < 4) {
        return fail("SYNTAX");
    }
    if (!valid_id(toks[1]) || !valid_op(toks[2])) {
        return fail("ARG");
    }
    op = toks[2];
    int expected = strcmp(op, "MOVE") == 0 ? 5 : 4;
    if (n != expected) {
        return fail("SYNTAX");
    }
    index = find_index(state, toks[1]);
    if (index < 0) {
        return fail("NOENT");
    }
    old = state->shapes[index];
    candidate = old;
    if (strcmp(op, "MOVE") == 0) {
        long long dx;
        long long dy;
        if (!parse_integer(toks[3], &dx) || !parse_integer(toks[4], &dy)) {
            return fail("ARG");
        }
        if (!in_range(dx, -100000, 100000) || !in_range(dy, -100000, 100000)) {
            return fail("ARG");
        }
        candidate.x = old.x + dx;
        candidate.y = old.y + dy;
    } else if (strcmp(op, "SCALE") == 0) {
        long long pct;
        if (!parse_integer(toks[3], &pct) || !in_range(pct, 1, 400)) {
            return fail("ARG");
        }
        candidate.w = old.w * pct / 100;
        candidate.h = old.h * pct / 100;
        if (candidate.w < 1) {
            candidate.w = 1;
        }
        if (candidate.h < 1) {
            candidate.h = 1;
        }
    } else if (strcmp(op, "ROTATE") == 0) {
        long long deg;
        if (!parse_integer(toks[3], &deg)) {
            return fail("ARG");
        }
        if (deg != 0 && deg != 90 && deg != 180 && deg != 270) {
            return fail("ARG");
        }
        if (deg == 90 || deg == 270) {
            candidate.w = old.h;
            candidate.h = old.w;
        }
        candidate.rot = (old.rot + (int)deg) % 360;
    } else {
        long long delta;
        long long delta_abs;
        int new_skew;
        if (!parse_integer(toks[3], &delta) || !in_range(delta, -50, 50)) {
            return fail("ARG");
        }
        new_skew = old.skew + (int)delta;
        if (new_skew < -100 || new_skew > 100) {
            return fail("ARG");
        }
        delta_abs = delta < 0 ? -delta : delta;
        candidate.skew = new_skew;
        candidate.w = old.w + delta_abs * old.h / 100;
    }
    if (!inside_canvas(state, &candidate)) {
        return fail("BOUNDS");
    }
    refresh_area(&candidate);
    record(state, "APPLY", &old);
    state->shapes[index] = candidate;
    printf("OK APPLY %s %s\n", toks[1], op);
    return 1;
}

int cmd_delete(State *state, char toks[][MAX_TOKEN_LEN], int n) {
    int index;
    Shape old;
    if (n != 2) {
        return fail("SYNTAX");
    }
    if (!valid_id(toks[1])) {
        return fail("ARG");
    }
    index = find_index(state, toks[1]);
    if (index < 0) {
        return fail("NOENT");
    }
    remove_at(state, index, &old);
    record(state, "DELETE", &old);
    printf("OK DELETE %s\n", toks[1]);
    return 1;
}
