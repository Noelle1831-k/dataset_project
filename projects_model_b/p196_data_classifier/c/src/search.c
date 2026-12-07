#include "common.h"

static bool label_matches(const Sample *sample, const char *label) {
    return strcmp(sample->label, label) == 0;
}

static int centroid_compare(const void *left, const void *right) {
    const ClassCentroid *a = (const ClassCentroid *)left;
    const ClassCentroid *b = (const ClassCentroid *)right;
    return strcmp(a->label, b->label);
}

static int row_compare(const void *left, const void *right) {
    const ClassRow *a = (const ClassRow *)left;
    const ClassRow *b = (const ClassRow *)right;
    if (a->count != b->count) {
        return a->count > b->count ? -1 : 1;
    }
    return strcmp(a->label, b->label);
}

void srch_nearest(const Model *model, int64_t x, int64_t y,
                  const char **label, int64_t *distance) {
    *label = NULL;
    *distance = 0;
    for (size_t i = 0; i < model->len; i++) {
        int64_t current = dom_squared_distance(x, y,
                                               model->items[i].x,
                                               model->items[i].y);
        if (*label == NULL || current < *distance) {
            *label = model->items[i].label;
            *distance = current;
        }
    }
}

void srch_rebuild_model(const Sample *samples, size_t count, Model *model) {
    model->len = 0;
    for (size_t i = 0; i < count; i++) {
        bool present = false;
        for (size_t c = 0; c < model->len; c++) {
            if (strcmp(model->items[c].label, samples[i].label) == 0) {
                present = true;
                break;
            }
        }
        if (!present && model->len < MAX_CLASSES) {
            strcpy(model->items[model->len].label, samples[i].label);
            model->items[model->len].x = 0;
            model->items[model->len].y = 0;
            model->len++;
        }
    }
    qsort(model->items, model->len, sizeof(ClassCentroid), centroid_compare);
    for (size_t c = 0; c < model->len; c++) {
        int64_t sum_x = 0;
        int64_t sum_y = 0;
        size_t members = 0;
        for (size_t i = 0; i < count; i++) {
            if (label_matches(&samples[i], model->items[c].label)) {
                sum_x += samples[i].x;
                sum_y += samples[i].y;
                members++;
            }
        }
        ClassCentroid centroid = dom_centroid_of(samples, 0);
        if (members > 0) {
            centroid.x = dom_trunc_div(sum_x, (int64_t)members);
            centroid.y = dom_trunc_div(sum_y, (int64_t)members);
        }
        model->items[c].x = centroid.x;
        model->items[c].y = centroid.y;
    }
}

size_t srch_rank_classes(const Sample *samples, size_t count,
                         const Model *model, size_t limit, int min_count,
                         ClassRow *rows) {
    ClassRow candidates[MAX_CLASSES];
    size_t found = 0;
    for (size_t c = 0; c < model->len; c++) {
        size_t members = 0;
        int64_t spread = 0;
        for (size_t i = 0; i < count; i++) {
            if (label_matches(&samples[i], model->items[c].label)) {
                members++;
                spread += dom_squared_distance(samples[i].x, samples[i].y,
                                               model->items[c].x,
                                               model->items[c].y);
            }
        }
        if ((int)members < min_count) {
            continue;
        }
        ClassRow row;
        strcpy(row.label, model->items[c].label);
        row.count = (int)members;
        row.cx = model->items[c].x;
        row.cy = model->items[c].y;
        row.spread = spread;
        candidates[found++] = row;
    }
    qsort(candidates, found, sizeof(ClassRow), row_compare);
    size_t output = found < limit ? found : limit;
    for (size_t i = 0; i < output; i++) {
        rows[i] = candidates[i];
    }
    return output;
}
