#include "app.h"

static void set_error(char *out, size_t cap, const char *code) {
    snprintf(out, cap, "ERR %s", code);
}

void op_add(State *st, const TokenList *args, char *out, size_t cap) {
    if (args->count != 7) {
        set_error(out, cap, "SYNTAX");
        return;
    }
    long long sid = 0;
    if (!parse_int(args->items[0], &sid)) {
        set_error(out, cap, "SYNTAX");
        return;
    }
    ShapeKind kind = SHAPE_RECT;
    if (!parse_type(args->items[1], &kind)) {
        set_error(out, cap, "TYPE");
        return;
    }
    long long values[5];
    int idx = 0;
    while (idx < 5) {
        if (!parse_int(args->items[2 + idx], &values[idx])) {
            set_error(out, cap, "SYNTAX");
            return;
        }
        idx += 1;
    }
    const char *code = check_shape_args(sid, values[0], values[1], values[2],
                                        values[3], values[4]);
    if (code != NULL) {
        set_error(out, cap, code);
        return;
    }
    if (table_find(&st->table, sid) != NULL) {
        set_error(out, cap, "DUP_ID");
        return;
    }
    Shape shape;
    shape.id = sid;
    shape.kind = kind;
    shape.x = values[0];
    shape.y = values[1];
    shape.w = values[2];
    shape.h = values[3];
    shape.color = values[4];
    shape.group = 0;
    shape.seq = st->sequence + 1;
    history_push(st);
    table_add(&st->table, &shape);
    st->sequence += 1;
    if (st->sequence <= 0) {
        st->sequence = 1;
    }
    snprintf(out, cap, "OK ADD %lld", sid);
}

void op_del(State *st, const TokenList *args, char *out, size_t cap) {
    if (args->count != 1) {
        set_error(out, cap, "SYNTAX");
        return;
    }
    long long sid = 0;
    if (!parse_int(args->items[0], &sid)) {
        set_error(out, cap, "SYNTAX");
        return;
    }
    if (!valid_id(sid)) {
        set_error(out, cap, "RANGE");
        return;
    }
    if (table_find(&st->table, sid) == NULL) {
        set_error(out, cap, "NO_ID");
        return;
    }
    history_push(st);
    table_remove(&st->table, sid);
    snprintf(out, cap, "OK DEL %lld", sid);
}

void op_move(State *st, const TokenList *args, char *out, size_t cap) {
    if (args->count != 3) {
        set_error(out, cap, "SYNTAX");
        return;
    }
    long long values[3];
    int idx = 0;
    while (idx < 3) {
        if (!parse_int(args->items[idx], &values[idx])) {
            set_error(out, cap, "SYNTAX");
            return;
        }
        idx += 1;
    }
    long long sid = values[0];
    long long dx = values[1];
    long long dy = values[2];
    if (!valid_coord(dx) || !valid_coord(dy)) {
        set_error(out, cap, "RANGE");
        return;
    }
    Shape *shape = table_find(&st->table, sid);
    if (shape == NULL) {
        set_error(out, cap, "NO_ID");
        return;
    }
    long long nx = shape->x + dx;
    long long ny = shape->y + dy;
    if (!valid_coord(nx) || !valid_coord(ny)) {
        set_error(out, cap, "RANGE");
        return;
    }
    history_push(st);
    shape = table_find(&st->table, sid);
    shape->x = nx;
    shape->y = ny;
    snprintf(out, cap, "OK MOVE %lld %lld %lld", sid, nx, ny);
}

void op_style(State *st, const TokenList *args, char *out, size_t cap) {
    if (args->count != 2) {
        set_error(out, cap, "SYNTAX");
        return;
    }
    long long sid = 0;
    long long color = 0;
    if (!parse_int(args->items[0], &sid) || !parse_int(args->items[1], &color)) {
        set_error(out, cap, "SYNTAX");
        return;
    }
    if (!valid_color(color)) {
        set_error(out, cap, "RANGE");
        return;
    }
    Shape *shape = table_find(&st->table, sid);
    if (shape == NULL) {
        set_error(out, cap, "NO_ID");
        return;
    }
    history_push(st);
    shape = table_find(&st->table, sid);
    shape->color = color;
    snprintf(out, cap, "OK STYLE %lld %lld", sid, color);
}

void op_group(State *st, const TokenList *args, char *out, size_t cap) {
    if (args->count < 2) {
        set_error(out, cap, "SYNTAX");
        return;
    }
    long long gid = 0;
    if (!parse_int(args->items[0], &gid)) {
        set_error(out, cap, "SYNTAX");
        return;
    }
    if (!valid_group(gid)) {
        set_error(out, cap, "RANGE");
        return;
    }
    long long ids[MAX_TOKENS];
    int used = 0;
    int idx = 1;
    while (idx < args->count) {
        long long sid = 0;
        if (!parse_int(args->items[idx], &sid)) {
            set_error(out, cap, "SYNTAX");
            return;
        }
        if (!valid_id(sid)) {
            set_error(out, cap, "RANGE");
            return;
        }
        if (table_find(&st->table, sid) == NULL) {
            set_error(out, cap, "NO_ID");
            return;
        }
        ids[used] = sid;
        used += 1;
        idx += 1;
    }
    history_push(st);
    idx = 0;
    while (idx < used) {
        Shape *shape = table_find(&st->table, ids[idx]);
        if (shape != NULL) {
            shape->group = gid;
        }
        idx += 1;
    }
    snprintf(out, cap, "OK GROUP %lld %d", gid, used);
}

void op_align(State *st, const TokenList *args, char *out, size_t cap) {
    if (args->count < 3) {
        set_error(out, cap, "SYNTAX");
        return;
    }
    char axis = parse_axis(args->items[0]);
    if (axis == '\0') {
        set_error(out, cap, "ARG");
        return;
    }
    long long value = 0;
    if (!parse_int(args->items[1], &value)) {
        set_error(out, cap, "SYNTAX");
        return;
    }
    if (!valid_coord(value)) {
        set_error(out, cap, "RANGE");
        return;
    }
    long long ids[MAX_TOKENS];
    int used = 0;
    int idx = 2;
    while (idx < args->count) {
        long long sid = 0;
        if (!parse_int(args->items[idx], &sid)) {
            set_error(out, cap, "SYNTAX");
            return;
        }
        if (!valid_id(sid)) {
            set_error(out, cap, "RANGE");
            return;
        }
        if (table_find(&st->table, sid) == NULL) {
            set_error(out, cap, "NO_ID");
            return;
        }
        ids[used] = sid;
        used += 1;
        idx += 1;
    }
    history_push(st);
    idx = 0;
    while (idx < used) {
        Shape *shape = table_find(&st->table, ids[idx]);
        if (shape != NULL) {
            if (axis == 'x') {
                shape->x = value;
            } else {
                shape->y = value;
            }
        }
        idx += 1;
    }
    snprintf(out, cap, "OK ALIGN %c %lld %d", axis, value, used);
}
