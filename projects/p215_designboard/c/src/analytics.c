#include "app.h"

Totals compute_totals(const Canvas *canvas) {
    Totals summary;
    summary.count = 0;
    summary.area_total = 0;
    summary.area_max = 0;
    summary.links = canvas->link_count;
    int index = 0;
    while (index < canvas->count) {
        int area = area_of(&canvas->elems[index]);
        summary.count += 1;
        summary.area_total += area;
        if (area > summary.area_max) {
            summary.area_max = area;
        }
        index++;
    }
    return summary;
}

int floor_mean(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

void stats_lines(const Canvas *canvas, Out *out) {
    Totals summary = compute_totals(canvas);
    int mean = floor_mean(summary.area_total, summary.count);
    int buckets[4] = {0, 0, 0, 0};
    int index = 0;
    while (index < canvas->count) {
        int kind = canvas->elems[index].kind;
        if (kind >= 0 && kind < 4) {
            buckets[kind] += 1;
        }
        index++;
    }
    out_add(out, "OK STATS");
    out_add(out, "count %d", summary.count);
    out_add(out, "area_total %d", summary.area_total);
    out_add(out, "area_mean %d", mean);
    out_add(out, "area_max %d", summary.area_max);
    out_add(out, "links %d", summary.links);
    out_add(out, "kinds %d %d %d %d", buckets[0], buckets[1], buckets[2], buckets[3]);
}

void export_lines(const Canvas *canvas, Out *out) {
    if (!canvas_ready(canvas)) {
        out_add(out, "ERR NO_CANVAS");
        return;
    }
    int indices[MAX_ELEMS];
    int index = 0;
    while (index < canvas->count) {
        indices[index] = index;
        index++;
    }
    int i = 1;
    while (i < canvas->count) {
        int hold = indices[i];
        int j = i - 1;
        while (j >= 0) {
            const Element *prev = &canvas->elems[indices[j]];
            const Element *now = &canvas->elems[hold];
            if (prev->layer < now->layer) {
                break;
            }
            if (prev->layer == now->layer && strcmp(prev->id, now->id) < 0) {
                break;
            }
            indices[j + 1] = indices[j];
            j--;
        }
        indices[j + 1] = hold;
        i++;
    }
    out_add(out, "OK EXPORT %d %d %d %d", canvas->width, canvas->height, canvas->count,
            canvas->link_count);
    index = 0;
    while (index < canvas->count) {
        const Element *elem = &canvas->elems[indices[index]];
        out_add(out, "%d %s %s %d %d %d %d %d", elem->layer, elem->id, kind_name(elem->kind),
                elem->x, elem->y, elem->w, elem->h, elem->style);
        index++;
    }
}
