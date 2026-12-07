#include "app.h"
#include <stdarg.h>

void out_reset(Out *out) {
    out->count = 0;
}

void out_add(Out *out, const char *fmt, ...) {
    if (out->count >= MAX_OUT_LINES) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    vsnprintf(out->lines[out->count], MAX_LINE_TEXT, fmt, args);
    va_end(args);
    out->count += 1;
}

ll integer_mean(const ll *values, int count) {
    if (count == 0) {
        return 0;
    }
    ll total = 0;
    for (int i = 0; i < count; ++i) {
        total += values[i];
    }
    return total / count;
}

static int compare_ll(const void *left, const void *right) {
    ll a = *(const ll *)left;
    ll b = *(const ll *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

ll median_value(const ll *values, int count) {
    if (count == 0) {
        return 0;
    }
    ll ordered[SLOT_COUNT];
    for (int i = 0; i < count; ++i) {
        ordered[i] = values[i];
    }
    qsort(ordered, (size_t)count, sizeof(ll), compare_ll);
    int middle = count / 2;
    if (count % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

const char *top_genre(const Festival *state) {
    int counts[GENRE_COUNT];
    for (int i = 0; i < GENRE_COUNT; ++i) {
        counts[i] = 0;
    }
    for (int i = 0; i < state->count; ++i) {
        for (int g = 0; g < GENRE_COUNT; ++g) {
            if (strcmp(state->bookings[i].genre, GENRES[g]) == 0) {
                counts[g] += 1;
                break;
            }
        }
    }
    int best = -1;
    int best_count = 0;
    for (int g = 0; g < GENRE_COUNT; ++g) {
        if (counts[g] > best_count) {
            best = g;
            best_count = counts[g];
        }
    }
    if (best < 0) {
        return "none";
    }
    return GENRES[best];
}

void format_day(const DayMetrics *metrics, ll day, char *line, int cap) {
    const char *name = WEATHER_NAMES[metrics->weather];
    snprintf(line, (size_t)cap,
             "DAY %lld weather=%s tickets=%lld revenue_cents=%lld delta=%lld",
             day, name, metrics->tickets, metrics->revenue, metrics->delta);
}

void stats_lines(Festival *state, Out *out) {
    if (!state->initialized) {
        out_add(out, "ERR E_STATE");
        return;
    }
    ll draws[SLOT_COUNT];
    int genres = 0;
    for (int i = 0; i < state->count; ++i) {
        draws[i] = state->bookings[i].draw;
        bool seen = false;
        for (int j = 0; j < i; ++j) {
            if (strcmp(state->bookings[j].genre, state->bookings[i].genre) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            genres += 1;
        }
    }
    ll average = integer_mean(draws, state->count);
    ll median = median_value(draws, state->count);
    ll minimum = 0;
    ll maximum = 0;
    if (state->count > 0) {
        minimum = draws[0];
        maximum = draws[0];
        for (int i = 1; i < state->count; ++i) {
            if (draws[i] < minimum) {
                minimum = draws[i];
            }
            if (draws[i] > maximum) {
                maximum = draws[i];
            }
        }
    }
    const char *genre = state->count > 0 ? top_genre(state) : "none";
    out_add(out,
            "STATS bookings=%d budget=%lld spent=%lld revenue_cents=%lld "
            "tickets=%lld rep=%lld day=%lld price_cents=%lld avg_draw=%lld "
            "median_draw=%lld min_draw=%lld max_draw=%lld genres=%d top_genre=%s",
            state->count, state->budget, state->spent, state->revenue_cents,
            state->tickets, state->reputation, state->day, state->price_cents,
            average, median, minimum, maximum, genres, genre);
}
