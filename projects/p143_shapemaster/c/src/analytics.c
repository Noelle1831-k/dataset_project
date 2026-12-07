#include "app.h"

Stats analytics_compute(Shape **items, int count) {
    Stats stats;
    stats.count = 0;
    stats.total = 0;
    stats.mean = 0;
    stats.minimum = 0;
    stats.maximum = 0;
    stats.bx0 = 0;
    stats.by0 = 0;
    stats.bx1 = 0;
    stats.by1 = 0;
    int idx = 0;
    while (idx < count) {
        const Shape *shape = items[idx];
        long long area = shape_area(shape);
        if (stats.count == 0) {
            stats.minimum = area;
            stats.maximum = area;
            stats.bx0 = shape->x;
            stats.by0 = shape->y;
            stats.bx1 = shape->x + shape->w;
            stats.by1 = shape->y + shape->h;
        } else {
            if (area < stats.minimum) {
                stats.minimum = area;
            }
            if (area > stats.maximum) {
                stats.maximum = area;
            }
            if (shape->x < stats.bx0) {
                stats.bx0 = shape->x;
            }
            if (shape->y < stats.by0) {
                stats.by0 = shape->y;
            }
            long long right = shape->x + shape->w;
            long long bottom = shape->y + shape->h;
            if (right > stats.bx1) {
                stats.bx1 = right;
            }
            if (bottom > stats.by1) {
                stats.by1 = bottom;
            }
        }
        stats.total += area;
        stats.count += 1;
        idx += 1;
    }
    if (stats.count > 0) {
        stats.mean = stats.total / (long long)stats.count;
    }
    return stats;
}

void cmd_stats(State *st, const TokenList *args, char *out, size_t cap) {
    out[0] = '\0';
    if (args->count > 1) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    long long group = 0;
    const char *error = parse_group_arg(args, &group);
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
    Stats stats = analytics_compute(items, count);
    free(items);
    snprintf(out, cap, "STATS %lld %d %lld %lld %lld %lld %lld %lld %lld %lld",
             group, stats.count, stats.total, stats.mean, stats.minimum,
             stats.maximum, stats.bx0, stats.by0, stats.bx1, stats.by1);
}
