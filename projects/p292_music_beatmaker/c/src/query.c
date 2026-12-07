#include "app.h"

int matches_sound(const Hit *hit, const char *sound) {
    return strcmp(sound, "*") == 0 || strcmp(hit->sound, sound) == 0;
}

int in_range(const Hit *hit, int low, int high) {
    return hit->step >= low && hit->step <= high;
}

static int compare_hits(const void *left_ptr, const void *right_ptr) {
    const Hit *left = (const Hit *)left_ptr;
    const Hit *right = (const Hit *)right_ptr;
    if (left->step != right->step) {
        return left->step < right->step ? -1 : 1;
    }
    if (left->vel != right->vel) {
        return left->vel > right->vel ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

int query_hits(const App *app, const char *sound, int low, int high, Hit *out) {
    int count = 0;
    for (int index = 0; index < app->hit_count; index += 1) {
        const Hit *hit = &app->hits[index];
        if (!matches_sound(hit, sound)) {
            continue;
        }
        if (!in_range(hit, low, high)) {
            continue;
        }
        out[count] = *hit;
        count += 1;
    }
    qsort(out, (size_t)count, sizeof(Hit), compare_hits);
    return count;
}

int count_steps(const App *app, const char *sound, int low, int high) {
    int count = 0;
    for (int index = 0; index < app->hit_count; index += 1) {
        const Hit *hit = &app->hits[index];
        if (matches_sound(hit, sound) && in_range(hit, low, high)) {
            count += 1;
        }
    }
    return count;
}
