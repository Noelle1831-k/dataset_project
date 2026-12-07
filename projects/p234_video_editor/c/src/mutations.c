#include "app.h"

static void init_clip(Clip *clip, const char *id, long long start,
                      long long duration, char kind, long long gain) {
    memset(clip, 0, sizeof(Clip));
    snprintf(clip->id, sizeof(clip->id), "%s", id);
    clip->start = start;
    clip->duration = duration;
    clip->kind = kind;
    clip->gain = gain;
    snprintf(clip->filter, sizeof(clip->filter), "%s", "none");
}

const char *add_clip(Store *store, const char *id, long long start,
                     long long duration, char kind, long long gain) {
    if (store_find(store, id) != NULL) {
        return "DUP";
    }
    Clip clip;
    init_clip(&clip, id, start, duration, kind, gain);
    if (!store_insert(store, &clip)) {
        return "LIMIT";
    }
    return NULL;
}

const char *trim_clip(Store *store, const char *id, long long duration) {
    Clip *clip = store_find(store, id);
    if (clip == NULL) {
        return "ID";
    }
    clip->duration = duration;
    return NULL;
}

const char *merge_clips(Store *store, const char *first_id,
                        const char *second_id, const char *new_id) {
    Clip *first = store_find(store, first_id);
    Clip *second = store_find(store, second_id);
    if (first == NULL || second == NULL) {
        return "ID";
    }
    if (store_find(store, new_id) != NULL) {
        return "DUP";
    }
    if (strcmp(first->id, second->id) == 0 || first->kind != second->kind) {
        return "MERGE";
    }
    if (second->start != first->start + first->duration) {
        return "MERGE";
    }
    long long total = first->duration + second->duration;
    if (total > MAX_TIME) {
        return "ARG";
    }
    Clip left = *first;
    Clip right = *second;
    Clip merged;
    init_clip(&merged, new_id, left.start, total, left.kind,
              trunc_div(left.gain * left.duration + right.gain * right.duration, total));
    snprintf(merged.filter, sizeof(merged.filter), "%s", left.filter);
    merged.intensity = trunc_div(
        left.intensity * left.duration + right.intensity * right.duration, total);
    merged.overlays = left.overlays + right.overlays;
    if (merged.overlays > MAX_OVERLAYS) {
        merged.overlays = MAX_OVERLAYS;
    }
    int first_index = store_find_index(store, first_id);
    int second_index = store_find_index(store, second_id);
    int high = first_index > second_index ? first_index : second_index;
    int low = first_index < second_index ? first_index : second_index;
    store_remove_at(store, high);
    store_remove_at(store, low);
    store_insert(store, &merged);
    return NULL;
}

const char *effect_clip(Store *store, const char *id,
                        const char *filter_name, long long intensity) {
    Clip *clip = store_find(store, id);
    if (clip == NULL) {
        return "ID";
    }
    snprintf(clip->filter, sizeof(clip->filter), "%s", filter_name);
    clip->intensity = intensity;
    return NULL;
}

const char *audio_clip(Store *store, const char *id, long long gain) {
    Clip *clip = store_find(store, id);
    if (clip == NULL) {
        return "ID";
    }
    clip->gain = gain;
    return NULL;
}

const char *overlay_clip(Store *store, const char *id, long long count) {
    Clip *clip = store_find(store, id);
    if (clip == NULL) {
        return "ID";
    }
    clip->overlays = count;
    return NULL;
}
