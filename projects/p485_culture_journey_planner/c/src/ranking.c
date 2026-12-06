#include "app.h"

int site_value(const Site *site) {
    return (site->rating * 1000) / (site->duration + 50);
}

static int rank_before(const Site *left, const Site *right) {
    int left_value = site_value(left);
    int right_value = site_value(right);
    if (left_value != right_value) {
        return left_value > right_value;
    }
    if (left->fee != right->fee) {
        return left->fee < right->fee;
    }
    return strcmp(left->id, right->id) < 0;
}

void cmd_top(State *state, const Tokens *args, Buffer *out) {
    Site candidates[MAX_SITES];
    int count = 0;
    int chosen;
    int limit = 0;
    int i;
    bool has_country = false;
    bool has_kind = false;
    buf_init(out);
    if (args->count < 2 || args->count > 4) {
        buf_add(out, "ERR SYNTAX");
        return;
    }
    if (!parse_int(args->tokens[1], 1, 100, &limit)) {
        buf_add(out, "ERR RANGE");
        return;
    }
    if (args->count >= 3) {
        if (!valid_country(args->tokens[2])) {
            buf_add(out, "ERR ARG");
            return;
        }
        has_country = true;
    }
    if (args->count == 4) {
        if (!valid_kind(args->tokens[3])) {
            buf_add(out, "ERR KIND");
            return;
        }
        has_kind = true;
    }
    for (i = 0; i < state->site_count; i++) {
        Site *site = &state->sites[i];
        if (has_country && strcmp(site->country, args->tokens[2]) != 0) {
            continue;
        }
        if (has_kind && strcmp(site->kind, args->tokens[3]) != 0) {
            continue;
        }
        candidates[count] = *site;
        count++;
    }
    for (i = 1; i < count; i++) {
        Site key = candidates[i];
        int j = i;
        while (j > 0 && rank_before(&key, &candidates[j - 1])) {
            candidates[j] = candidates[j - 1];
            j--;
        }
        candidates[j] = key;
    }
    chosen = count;
    if (chosen > limit) {
        chosen = limit;
    }
    buf_add(out, "TOP ");
    buf_add_int(out, chosen);
    for (i = 0; i < chosen; i++) {
        buf_add(out, "\nR ");
        buf_add_int(out, i + 1);
        buf_add(out, " ");
        buf_add(out, candidates[i].id);
        buf_add(out, " ");
        buf_add_int(out, site_value(&candidates[i]));
        buf_add(out, " ");
        buf_add_int(out, candidates[i].rating);
    }
}
