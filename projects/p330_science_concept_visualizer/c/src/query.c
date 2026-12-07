#include "app.h"

#define OUT_MAX 16384

static bool scene_matches(const Scene *scene, const char *domain,
                          long long low, long long high, const char *tag) {
    if (domain != NULL && strcmp(scene->domain, domain) != 0) {
        return false;
    }
    if ((long long)scene->duration < low ||
        (long long)scene->duration > high) {
        return false;
    }
    if (tag != NULL) {
        bool found = false;
        for (int i = 0; i < scene->tag_count; i++) {
            if (strcmp(scene->tags[i], tag) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

char *query_scenes(Store *store, char args[][TOKEN_MAX], int argc) {
    static char out[OUT_MAX];
    if (argc != 4) {
        return "ERR BAD_ARGS";
    }
    char domain[8];
    const char *domain_ptr = NULL;
    if (strcmp(args[0], "*") != 0) {
        if (!normalize_domain(args[0], domain)) {
            return "ERR BAD_DOMAIN";
        }
        domain_ptr = domain;
    }
    long long low = 0;
    if (!parse_int(args[1], &low)) {
        return "ERR BAD_NUM";
    }
    long long high = 0;
    if (!parse_int(args[2], &high)) {
        return "ERR BAD_NUM";
    }
    if (low > high) {
        return "ERR BAD_RANGE";
    }
    const char *tag = NULL;
    if (strcmp(args[3], "-") != 0) {
        if (!is_word(args[3], ID_MAX_LEN)) {
            return "ERR BAD_TAGS";
        }
        tag = args[3];
    }
    int idx[MAX_SCENES];
    const Scene *hits[MAX_SCENES];
    int total = store_collect_ids(store, idx);
    int hit_count = 0;
    for (int i = 0; i < total; i++) {
        const Scene *scene = &store->scenes[idx[i]];
        if (scene_matches(scene, domain_ptr, low, high, tag)) {
            hits[hit_count] = scene;
            hit_count++;
        }
    }
    if (hit_count == 0) {
        return "OK QUERY 0";
    }
    size_t used = 0;
    int wrote = snprintf(out, OUT_MAX, "OK QUERY %d", hit_count);
    used += (size_t)wrote;
    for (int i = 0; i < hit_count; i++) {
        wrote = snprintf(out + used, OUT_MAX - used, " %s", hits[i]->sid);
        if (wrote < 0) {
            break;
        }
        used += (size_t)wrote;
    }
    return out;
}
