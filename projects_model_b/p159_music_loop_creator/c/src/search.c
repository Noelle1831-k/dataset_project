#include "common.h"

static bool before(const Loop *left, const Loop *right, const char *mode)
{
    if (strcmp(mode, "tempo") == 0) {
        if (left->tempo != right->tempo) {
            return left->tempo < right->tempo;
        }
        return strcmp(left->id, right->id) < 0;
    }
    if (strcmp(mode, "density") == 0) {
        if (dom_density(left) != dom_density(right)) {
            return dom_density(left) > dom_density(right);
        }
        if (dom_energy(left) != dom_energy(right)) {
            return dom_energy(left) > dom_energy(right);
        }
        return strcmp(left->id, right->id) < 0;
    }
    if (strcmp(mode, "energy") == 0) {
        if (dom_energy(left) != dom_energy(right)) {
            return dom_energy(left) > dom_energy(right);
        }
        if (dom_density(left) != dom_density(right)) {
            return dom_density(left) > dom_density(right);
        }
        return strcmp(left->id, right->id) < 0;
    }
    if (strcmp(mode, "hits") == 0) {
        if (dom_hits(left) != dom_hits(right)) {
            return dom_hits(left) > dom_hits(right);
        }
        return strcmp(left->id, right->id) < 0;
    }
    return strcmp(left->id, right->id) < 0;
}

int srch_select(Context *context, const char *instrument, int64_t tempo_min,
                int64_t tempo_max, const char *mode, int64_t top,
                Loop *out[], int capacity)
{
    Loop *catalog[MAX_LOOPS];
    const int total = reg_all(context, catalog, MAX_LOOPS);
    int count = 0;
    for (int index = 0; index < total && count < capacity; ++index) {
        Loop *loop = catalog[index];
        if (strcmp(instrument, "all") != 0 &&
            strcmp(dom_name(loop->instrument), instrument) != 0) {
            continue;
        }
        if (loop->tempo < tempo_min || loop->tempo > tempo_max) {
            continue;
        }
        out[count] = loop;
        ++count;
    }
    for (int index = 1; index < count; ++index) {
        Loop *key = out[index];
        int place = index - 1;
        while (place >= 0 && before(key, out[place], mode)) {
            out[place + 1] = out[place];
            --place;
        }
        out[place + 1] = key;
    }
    if (top >= 0 && top < count) {
        count = (int)top;
    }
    return count;
}

StatusCode srch_filter(Context *context, const char *instrument, int64_t tempo_min,
                       int64_t tempo_max, const char *mode, int64_t top)
{
    Loop *selected[MAX_LOOPS];
    const int count = srch_select(context, instrument, tempo_min, tempo_max,
                                  mode, top, selected, MAX_LOOPS);
    met_print_filter(selected, count);
    return ST_OK;
}
