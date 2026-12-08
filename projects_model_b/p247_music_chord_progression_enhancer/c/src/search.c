#include "common.h"

static bool srch_matches(const Chord *chord, const Filter *filter) {
    if (filter->has_root && chord->root != filter->root) {
        return false;
    }
    if (filter->has_quality && chord->quality != filter->quality) {
        return false;
    }
    if (filter->has_min && chord->beats < filter->min_beats) {
        return false;
    }
    if (filter->has_max && chord->beats > filter->max_beats) {
        return false;
    }
    return true;
}

static bool srch_before(const Registry *registry, const Filter *filter, int left, int right) {
    const Chord *a = &registry->items[left];
    const Chord *b = &registry->items[right];
    if (filter->score_sort) {
        int64_t left_score = dom_score(a->root, a->quality, a->beats, reg_prev_root(registry, left));
        int64_t right_score = dom_score(b->root, b->quality, b->beats, reg_prev_root(registry, right));
        if (left_score != right_score) {
            return left_score > right_score;
        }
    }
    return strcmp(a->id, b->id) < 0;
}

void srch_render(const Registry *registry, const Filter *filter, Output *out) {
    int chosen[MAX_CHORDS];
    int count = 0;
    for (int index = 0; index < registry->count; index += 1) {
        if (srch_matches(&registry->items[index], filter)) {
            chosen[count++] = index;
        }
    }
    for (int index = 1; index < count; index += 1) {
        int key = chosen[index];
        int position = index - 1;
        while (position >= 0 && srch_before(registry, filter, key, chosen[position])) {
            chosen[position + 1] = chosen[position];
            position -= 1;
        }
        chosen[position + 1] = key;
    }
    int take = count;
    if (filter->has_limit && filter->limit < take) {
        take = filter->limit;
    }
    char line[MAX_LINE];
    snprintf(line, sizeof(line), "MATCH %d", take);
    out_add(out, line);
    for (int index = 0; index < take; index += 1) {
        int slot = chosen[index];
        dom_row(line, sizeof(line), &registry->items[slot], reg_prev_root(registry, slot));
        out_add(out, line);
    }
}
