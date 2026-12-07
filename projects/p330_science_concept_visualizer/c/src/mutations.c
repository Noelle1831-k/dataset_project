#include "app.h"

#define OUT_MAX 8192

char *add_scene(Store *store, History *hist,
                char args[][TOKEN_MAX], int argc) {
    static char out[OUT_MAX];
    static char tags[TAG_MAX_COUNT][ID_MAX_LEN + 1];
    if (argc != 7) {
        return "ERR BAD_ARGS";
    }
    const char *sid = args[0];
    if (!is_valid_id(sid)) {
        return "ERR BAD_ID";
    }
    if (store_has(store, sid)) {
        return "ERR DUP_ID";
    }
    char domain[8];
    if (!normalize_domain(args[1], domain)) {
        return "ERR BAD_DOMAIN";
    }
    if (!is_word(args[2], TITLE_MAX_LEN)) {
        return "ERR BAD_TITLE";
    }
    long long duration = 0;
    const char *err = NULL;
    if (!int_in_range(args[3], 100, 600000, &duration, &err)) {
        snprintf(out, OUT_MAX, "ERR %s", err);
        return out;
    }
    long long layers = 0;
    if (!int_in_range(args[4], 1, 64, &layers, &err)) {
        snprintf(out, OUT_MAX, "ERR %s", err);
        return out;
    }
    long long complexity = 0;
    if (!int_in_range(args[5], 0, 10000, &complexity, &err)) {
        snprintf(out, OUT_MAX, "ERR %s", err);
        return out;
    }
    int tag_count = 0;
    if (!split_tags(args[6], tags, &tag_count)) {
        return "ERR BAD_TAGS";
    }
    Scene scene;
    memset(&scene, 0, sizeof(scene));
    strcpy(scene.sid, sid);
    strcpy(scene.domain, domain);
    strcpy(scene.title, args[2]);
    scene.duration = (int)duration;
    scene.layers = (int)layers;
    scene.complexity = (int)complexity;
    scene.tag_count = tag_count;
    for (int i = 0; i < tag_count; i++) {
        strcpy(scene.tags[i], tags[i]);
    }
    scene.revision = 1;
    history_record(hist, store);
    if (!store_put(store, &scene)) {
        return "ERR CAP_FULL";
    }
    snprintf(out, OUT_MAX, "OK ADD %s %d", sid, 1);
    return out;
}

char *update_scene(Store *store, History *hist,
                   char args[][TOKEN_MAX], int argc) {
    static char out[OUT_MAX];
    static char tags[TAG_MAX_COUNT][ID_MAX_LEN + 1];
    if (argc != 3) {
        return "ERR BAD_ARGS";
    }
    const char *sid = args[0];
    if (!is_valid_id(sid)) {
        return "ERR BAD_ID";
    }
    int found = store_find(store, sid);
    if (found < 0) {
        return "ERR NO_ID";
    }
    const char *field = args[1];
    bool numeric = strcmp(field, "duration") == 0 ||
                   strcmp(field, "layers") == 0 ||
                   strcmp(field, "complexity") == 0;
    bool editable = numeric || strcmp(field, "title") == 0 ||
                    strcmp(field, "tags") == 0 ||
                    strcmp(field, "domain") == 0;
    if (!editable) {
        return "ERR BAD_FIELD";
    }
    long long num = 0;
    const char *err = NULL;
    if (numeric) {
        long long low = 0;
        long long high = 0;
        if (strcmp(field, "duration") == 0) {
            low = 100;
            high = 600000;
        } else if (strcmp(field, "layers") == 0) {
            low = 1;
            high = 64;
        } else {
            low = 0;
            high = 10000;
        }
        if (!int_in_range(args[2], low, high, &num, &err)) {
            snprintf(out, OUT_MAX, "ERR %s", err);
            return out;
        }
    }
    char domain[8];
    int tag_count = 0;
    if (strcmp(field, "domain") == 0) {
        if (!normalize_domain(args[2], domain)) {
            return "ERR BAD_DOMAIN";
        }
    } else if (strcmp(field, "title") == 0) {
        if (!is_word(args[2], TITLE_MAX_LEN)) {
            return "ERR BAD_TITLE";
        }
    } else if (strcmp(field, "tags") == 0) {
        if (!split_tags(args[2], tags, &tag_count)) {
            return "ERR BAD_TAGS";
        }
    }
    history_record(hist, store);
    Scene *scene = &store->scenes[found];
    if (strcmp(field, "duration") == 0) {
        scene->duration = (int)num;
    } else if (strcmp(field, "layers") == 0) {
        scene->layers = (int)num;
    } else if (strcmp(field, "complexity") == 0) {
        scene->complexity = (int)num;
    } else if (strcmp(field, "domain") == 0) {
        strcpy(scene->domain, domain);
    } else if (strcmp(field, "title") == 0) {
        strcpy(scene->title, args[2]);
    } else {
        scene->tag_count = tag_count;
        for (int i = 0; i < tag_count; i++) {
            strcpy(scene->tags[i], tags[i]);
        }
    }
    scene->revision++;
    snprintf(out, OUT_MAX, "OK UPD %s %d", sid, scene->revision);
    return out;
}

char *delete_scene(Store *store, History *hist,
                   char args[][TOKEN_MAX], int argc) {
    static char out[OUT_MAX];
    if (argc != 1) {
        return "ERR BAD_ARGS";
    }
    const char *sid = args[0];
    if (!is_valid_id(sid)) {
        return "ERR BAD_ID";
    }
    if (!store_has(store, sid)) {
        return "ERR NO_ID";
    }
    history_record(hist, store);
    store_remove(store, sid);
    snprintf(out, OUT_MAX, "OK DEL %s", sid);
    return out;
}

char *link_scenes(Store *store, History *hist,
                  char args[][TOKEN_MAX], int argc) {
    static char out[OUT_MAX];
    if (argc != 3) {
        return "ERR BAD_ARGS";
    }
    const char *a = args[0];
    const char *b = args[1];
    if (!is_valid_id(a) || !is_valid_id(b)) {
        return "ERR BAD_ID";
    }
    if (!store_has(store, a) || !store_has(store, b)) {
        return "ERR NO_ID";
    }
    if (strcmp(a, b) == 0) {
        return "ERR BAD_LINK";
    }
    long long weight = 0;
    const char *err = NULL;
    if (!int_in_range(args[2], 1, 1000, &weight, &err)) {
        snprintf(out, OUT_MAX, "ERR %s", err);
        return out;
    }
    if (store_edge_weight(store, a, b) == (int)weight) {
        return "ERR BAD_LINK";
    }
    history_record(hist, store);
    store_set_edge(store, a, b, (int)weight);
    snprintf(out, OUT_MAX, "OK LINK %s %s %lld", a, b, weight);
    return out;
}


