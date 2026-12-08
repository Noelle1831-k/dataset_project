#include "common.h"

bool srch_matches(const Camera *camera, const char *zone, const char *status,
                  int64_t min_risk) {
    if (zone != NULL && strcmp(camera->zone, zone) != 0) {
        return false;
    }
    if (status != NULL && strcmp(dom_status_text(camera->status), status) != 0) {
        return false;
    }
    return dom_risk(camera) >= min_risk;
}

bool srch_before(const Camera *left, const Camera *right, const char *mode) {
    if (strcmp(mode, "id") == 0) {
        return strcmp(left->id, right->id) < 0;
    }
    if (strcmp(mode, "events") == 0) {
        if (left->events != right->events) {
            return left->events > right->events;
        }
        return strcmp(left->id, right->id) < 0;
    }
    {
        int64_t left_risk = dom_risk(left);
        int64_t right_risk = dom_risk(right);
        if (left_risk != right_risk) {
            return left_risk > right_risk;
        }
        return strcmp(left->id, right->id) < 0;
    }
}

size_t srch_select(const Camera *items, size_t count, const char *zone,
                   const char *status, int64_t min_risk, const char *mode,
                   int top, Camera **out) {
    Camera *chosen = NULL;
    size_t used = 0;
    size_t index = 0;
    *out = NULL;
    if (count == 0) {
        return 0;
    }
    chosen = (Camera *)malloc(count * sizeof(Camera));
    if (chosen == NULL) {
        return 0;
    }
    for (index = 0; index < count; index += 1) {
        if (srch_matches(&items[index], zone, status, min_risk)) {
            chosen[used] = items[index];
            used += 1;
        }
    }
    for (index = 1; index < used; index += 1) {
        Camera value = chosen[index];
        size_t position = index;
        while (position > 0 &&
               srch_before(&value, &chosen[position - 1], mode)) {
            chosen[position] = chosen[position - 1];
            position -= 1;
        }
        chosen[position] = value;
    }
    if (used > (size_t)top) {
        used = (size_t)top;
    }
    *out = chosen;
    return used;
}
