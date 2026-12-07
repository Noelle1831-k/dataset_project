#include "app.h"

const char *parse_group_arg(const TokenList *args, long long *group) {
    *group = 0;
    if (args->count == 0) {
        return NULL;
    }
    if (args->count > 1) {
        return "SYNTAX";
    }
    long long parsed = 0;
    if (!parse_int(args->items[0], &parsed)) {
        return "SYNTAX";
    }
    if (parsed < 0 || parsed > 1000000LL) {
        return "RANGE";
    }
    *group = parsed;
    return NULL;
}

void cmd_list(State *st, const TokenList *args, char *out, size_t cap) {
    long long group = 0;
    const char *error = parse_group_arg(args, &group);
    out[0] = '\0';
    if (error != NULL) {
        snprintf(out, cap, "ERR %s", error);
        return;
    }
    Shape **items = (Shape **)malloc(sizeof(Shape *) * (size_t)(st->table.count + 1));
    if (items == NULL) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    int count = 0;
    collect_shapes(st, group, items, &count);
    size_t used = 0;
    used = append_text(out, cap, used, "LIST ");
    char number[32];
    snprintf(number, sizeof(number), "%d", count);
    used = append_text(out, cap, used, number);
    int idx = 0;
    while (idx < count) {
        const Shape *shape = items[idx];
        char row[160];
        snprintf(row, sizeof(row), "\n%lld %s %lld %lld %lld %lld %lld %lld %lld",
                 shape->id, kind_name(shape->kind), shape->x, shape->y, shape->w,
                 shape->h, shape->color, shape->group, shape_area(shape));
        used = append_text(out, cap, used, row);
        idx += 1;
    }
    free(items);
}
