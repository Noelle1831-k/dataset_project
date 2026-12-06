#include "app.h"

static const int KIND_WEIGHTS[4] = {3, 5, 7, 11};

static int kind_index(const char *kind) {
    if (strcmp(kind, "landmark") == 0) {
        return 0;
    }
    if (strcmp(kind, "museum") == 0) {
        return 1;
    }
    if (strcmp(kind, "festival") == 0) {
        return 2;
    }
    return 3;
}

static int etiquette_index(const Site *sites, int count) {
    int i;
    int weight = 0;
    if (count == 0) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        weight += KIND_WEIGHTS[kind_index(sites[i].kind)];
    }
    return (weight * 13 + count * 7) % 97;
}

static void sort_ascending(int *values, int count) {
    int i;
    for (i = 1; i < count; i++) {
        int key = values[i];
        int j = i;
        while (j > 0 && key < values[j - 1]) {
            values[j] = values[j - 1];
            j--;
        }
        values[j] = key;
    }
}

void cmd_stats(State *state, const Tokens *args, Buffer *out) {
    Site picked[MAX_SITES];
    int ratings[MAX_SITES];
    int count = 0;
    int i;
    int total_rating = 0;
    int total_fee = 0;
    int total_duration = 0;
    int lowest;
    int highest;
    int kinds = 0;
    int average;
    int median;
    int etq;
    bool seen[4] = {false, false, false, false};
    bool has_country = false;
    buf_init(out);
    if (args->count > 2) {
        buf_add(out, "ERR SYNTAX");
        return;
    }
    if (args->count == 2) {
        if (!valid_country(args->tokens[1])) {
            buf_add(out, "ERR ARG");
            return;
        }
        has_country = true;
    }
    for (i = 0; i < state->site_count; i++) {
        Site *site = &state->sites[i];
        if (has_country && strcmp(site->country, args->tokens[1]) != 0) {
            continue;
        }
        picked[count] = *site;
        count++;
    }
    if (count == 0) {
        buf_add(out, "STATS n=0 avg=0 med=0 min=0 max=0 fee=0 dur=0 kinds=0 etq=0");
        return;
    }
    lowest = picked[0].rating;
    highest = picked[0].rating;
    for (i = 0; i < count; i++) {
        int rating = picked[i].rating;
        total_rating += rating;
        total_fee += picked[i].fee;
        total_duration += picked[i].duration;
        seen[kind_index(picked[i].kind)] = true;
        if (rating < lowest) {
            lowest = rating;
        }
        if (rating > highest) {
            highest = rating;
        }
        ratings[i] = rating;
    }
    for (i = 0; i < 4; i++) {
        if (seen[i]) {
            kinds++;
        }
    }
    sort_ascending(ratings, count);
    median = ratings[(count - 1) / 2];
    average = total_rating / count;
    etq = etiquette_index(picked, count);
    buf_add(out, "STATS n=");
    buf_add_int(out, count);
    buf_add(out, " avg=");
    buf_add_int(out, average);
    buf_add(out, " med=");
    buf_add_int(out, median);
    buf_add(out, " min=");
    buf_add_int(out, lowest);
    buf_add(out, " max=");
    buf_add_int(out, highest);
    buf_add(out, " fee=");
    buf_add_int(out, total_fee);
    buf_add(out, " dur=");
    buf_add_int(out, total_duration);
    buf_add(out, " kinds=");
    buf_add_int(out, kinds);
    buf_add(out, " etq=");
    buf_add_int(out, etq);
}
