#include "app.h"

static long long div_trunc(long long numerator, long long denominator) {
    if (numerator >= 0) {
        return numerator / denominator;
    }
    return -((-numerator) / denominator);
}

static int mix_channel(int low, int high, int rise, int run) {
    long long value = (long long)low +
        div_trunc((long long)(high - low) * rise, run);
    if (value < 0) {
        return 0;
    }
    if (value > 255) {
        return 255;
    }
    return (int)value;
}

bool blend_color(const Store *store, int pos, int color[4]) {
    Stop ordered[MAX_STOPS];
    int count;
    store_ordered(store, ordered, &count);
    if (count == 0) {
        return false;
    }
    Stop *first = &ordered[0];
    if (pos <= first->pos) {
        color[0] = first->r;
        color[1] = first->g;
        color[2] = first->b;
        color[3] = first->a;
        return true;
    }
    int highest_pos = ordered[count - 1].pos;
    Stop *highest = &ordered[0];
    for (int index = 0; index < count; index++) {
        if (ordered[index].pos == highest_pos) {
            highest = &ordered[index];
            break;
        }
    }
    if (pos >= highest_pos) {
        color[0] = highest->r;
        color[1] = highest->g;
        color[2] = highest->b;
        color[3] = highest->a;
        return true;
    }
    Stop *lower = NULL;
    Stop *upper = NULL;
    for (int index = 0; index < count; index++) {
        Stop *item = &ordered[index];
        if (item->pos == pos) {
            color[0] = item->r;
            color[1] = item->g;
            color[2] = item->b;
            color[3] = item->a;
            return true;
        }
        if (item->pos < pos) {
            if (lower == NULL || item->pos > lower->pos) {
                lower = item;
            }
        } else if (upper == NULL) {
            upper = item;
        }
    }
    int run = upper->pos - lower->pos;
    int rise = pos - lower->pos;
    color[0] = mix_channel(lower->r, upper->r, rise, run);
    color[1] = mix_channel(lower->g, upper->g, rise, run);
    color[2] = mix_channel(lower->b, upper->b, rise, run);
    color[3] = mix_channel(lower->a, upper->a, rise, run);
    return true;
}

void print_listing(const Store *store) {
    Stop ordered[MAX_STOPS];
    int count;
    store_ordered(store, ordered, &count);
    printf("OK LIST %d\n", count);
    for (int index = 0; index < count; index++) {
        Stop *item = &ordered[index];
        printf("ITEM %s %d %d %d %d %d\n", item->sid, item->pos, item->r,
               item->g, item->b, item->a);
    }
}
