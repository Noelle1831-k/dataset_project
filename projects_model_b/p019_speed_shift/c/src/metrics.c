#include "common.h"

static int id_order(const void *left, const void *right)
{
    const char *a = *(const char *const *)left;
    const char *b = *(const char *const *)right;
    return strcmp(a, b);
}

static int value_order(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int met_values(const Race *race, int64_t *out, int cap)
{
    const char *ids[MAX_ENTRANTS];
    int count = 0;
    int index;

    for (index = 0; index < race->entrant_count; index++) {
        if (count >= cap) {
            break;
        }
        ids[count] = race->entrants[index].id;
        count++;
    }
    qsort(ids, (size_t)count, sizeof(char *), id_order);
    for (index = 0; index < count; index++) {
        int slot;
        for (slot = 0; slot < race->entrant_count; slot++) {
            if (strcmp(race->entrants[slot].id, ids[index]) == 0) {
                out[index] = race->entrants[slot].speed;
                break;
            }
        }
    }
    return count;
}

int64_t met_mean(const int64_t *vals, int n)
{
    int64_t total = 0;
    int index;

    if (n <= 0) {
        return 0;
    }
    for (index = 0; index < n; index++) {
        total += vals[index];
    }
    return total / n;
}

int64_t met_upper_median(const int64_t *vals, int n)
{
    int64_t ordered[MAX_ENTRANTS];
    int index;

    if (n <= 0) {
        return 0;
    }
    for (index = 0; index < n; index++) {
        ordered[index] = vals[index];
    }
    qsort(ordered, (size_t)n, sizeof(int64_t), value_order);
    return ordered[n / 2];
}

void met_render_stats(const Race *race, Lines *out)
{
    int64_t values[MAX_ENTRANTS];
    int64_t low;
    int64_t high;
    int64_t total_dist = 0;
    int count;
    int index;
    int leader = -1;

    if (race == NULL) {
        err_add(out, "ERR NOT_FOUND");
        return;
    }
    if (race->entrant_count == 0) {
        err_add(out, "ERR EMPTY");
        return;
    }
    count = met_values(race, values, MAX_ENTRANTS);
    low = values[0];
    high = values[0];
    for (index = 0; index < race->entrant_count; index++) {
        const Entrant *row = &race->entrants[index];
        int64_t value = row->speed;
        total_dist += row->dist;
        if (value < low) {
            low = value;
        } else if (value > high) {
            high = value;
        }
        if (leader < 0) {
            leader = index;
        } else if (row->dist > race->entrants[leader].dist) {
            leader = index;
        } else if (row->dist == race->entrants[leader].dist &&
                   row->speed > race->entrants[leader].speed) {
            leader = index;
        } else if (row->dist == race->entrants[leader].dist &&
                   row->speed == race->entrants[leader].speed &&
                   strcmp(row->id, race->entrants[leader].id) < 0) {
            leader = index;
        }
    }
    lines_add(out,
              "STATS %s ticks=%" PRId64 " cars=%d mean=%" PRId64 " median=%" PRId64
              " min=%" PRId64 " max=%" PRId64 " leader=%s dist=%" PRId64,
              race->id, race->tick, count, met_mean(values, count),
              met_upper_median(values, count), low, high,
              race->entrants[leader].id, total_dist);
}
