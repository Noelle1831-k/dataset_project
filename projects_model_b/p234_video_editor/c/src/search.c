#include "common.h"

static const char *FILTER_KEYS[] = {"kind", "effect", "min", "max", "track",
                                    "sort", "order", "limit"};

static bool srch_in_list(const char *value, const char *const items[], int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(value, items[i]) == 0) return true;
    }
    return false;
}

static int srch_primary(const Clip *left, const Clip *right, const char *key) {
    int64_t a;
    int64_t b;
    if (strcmp(key, "start") == 0) {
        a = left->start;
        b = right->start;
        return a < b ? -1 : (a > b ? 1 : 0);
    }
    if (strcmp(key, "dur") == 0) {
        a = clip_duration(left);
        b = clip_duration(right);
        return a < b ? -1 : (a > b ? 1 : 0);
    }
    if (strcmp(key, "id") == 0) {
        return strcmp(left->id, right->id);
    }
    if (strcmp(key, "effect") == 0) {
        return strcmp(left->effect, right->effect);
    }
    return strcmp(left->asset, right->asset);
}

static int srch_compare(const Clip *left, const Clip *right, const char *key,
                        bool descending) {
    int outcome = srch_primary(left, right, key);
    if (outcome != 0) return descending ? -outcome : outcome;
    if (left->start != right->start) return left->start < right->start ? -1 : 1;
    return strcmp(left->id, right->id);
}

static void srch_sort(const Clip **items, int count, const char *key,
                      bool descending) {
    for (int i = 1; i < count; i++) {
        const Clip *value = items[i];
        int j = i - 1;
        while (j >= 0 && srch_compare(items[j], value, key, descending) > 0) {
            items[j + 1] = items[j];
            j--;
        }
        items[j + 1] = value;
    }
}

StatusCode srch_filter(const Registry *registry, char tokens[][TOKEN_MAX], int ntok) {
    StatusCode status = lex_validate_kv(tokens, ntok, FILTER_KEYS, 8, NULL, 0);
    if (status != ST_OK) return status;
    char kind[KIND_MAX] = "";
    char effect[EFFECT_MAX] = "";
    char track[TRACK_MAX] = "";
    bool has_kind = lex_has(tokens, ntok, "kind");
    bool has_effect = lex_has(tokens, ntok, "effect");
    bool has_track = lex_has(tokens, ntok, "track");
    if (has_kind) {
        status = lex_get_text(tokens, ntok, "kind", kind, sizeof(kind));
        if (status == ST_OK && !srch_in_list(kind, (const char *const[]){"video", "audio", "image", "text"}, 4)) {
            status = ST_BAD_ARG;
        }
    }
    if (status == ST_OK && has_effect) {
        status = lex_get_text(tokens, ntok, "effect", effect, sizeof(effect));
        if (status == ST_OK && !srch_in_list(effect, (const char *const[]){"none", "blur", "sepia", "sharpen"}, 4)) {
            status = ST_BAD_ARG;
        }
    }
    if (status == ST_OK && has_track) {
        status = lex_get_text(tokens, ntok, "track", track, sizeof(track));
        if (status == ST_OK && !srch_in_list(track, (const char *const[]){"v1", "v2", "a1", "a2"}, 4)) {
            status = ST_BAD_ARG;
        }
    }
    char sort_key[TOKEN_MAX] = "start";
    if (status == ST_OK && lex_has(tokens, ntok, "sort")) {
        status = lex_get_text(tokens, ntok, "sort", sort_key, sizeof(sort_key));
        if (status == ST_OK && !srch_in_list(sort_key,
                (const char *const[]){"start", "dur", "id", "effect", "asset"}, 5)) {
            status = ST_BAD_ARG;
        }
    }
    char order[TOKEN_MAX] = "asc";
    if (status == ST_OK && lex_has(tokens, ntok, "order")) {
        status = lex_get_text(tokens, ntok, "order", order, sizeof(order));
        if (status == ST_OK && strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) {
            status = ST_BAD_ARG;
        }
    }
    bool has_min = lex_has(tokens, ntok, "min");
    bool has_max = lex_has(tokens, ntok, "max");
    int64_t low = 0;
    int64_t high = 0;
    if (status == ST_OK && has_min) {
        status = lex_int_key(tokens, ntok, "min", true, 0, 0, MAX_TIME, &low);
    }
    if (status == ST_OK && has_max) {
        status = lex_int_key(tokens, ntok, "max", true, 0, 0, MAX_TIME, &high);
    }
    if (status == ST_OK && has_min && has_max && low > high) status = ST_RANGE;
    int64_t limit = MAX_CLIPS;
    if (status == ST_OK) {
        status = lex_int_key(tokens, ntok, "limit", false, MAX_CLIPS, 0,
                             MAX_CLIPS, &limit);
    }
    if (status != ST_OK) return status;
    const Clip *selected[MAX_CLIPS];
    int count = 0;
    for (int i = 0; i < registry->clip_count; i++) {
        const Clip *clip = &registry->clips[i];
        int aidx = reg_find_asset(registry, clip->asset);
        if (aidx < 0) continue;
        const Asset *asset = &registry->assets[aidx];
        if (has_kind && strcmp(asset->kind, kind) != 0) continue;
        if (has_effect && strcmp(clip->effect, effect) != 0) continue;
        if (has_track && strcmp(clip->track, track) != 0) continue;
        if (has_min && clip_duration(clip) < low) continue;
        if (has_max && clip_duration(clip) > high) continue;
        selected[count++] = clip;
    }
    srch_sort(selected, count, sort_key, strcmp(order, "desc") == 0);
    int shown = count < (int)limit ? count : (int)limit;
    printf("OK FILTER count=%d\n", shown);
    for (int i = 0; i < shown; i++) {
        const Clip *clip = selected[i];
        int aidx = reg_find_asset(registry, clip->asset);
        printf("CLIP id=%s asset=%s kind=%s track=%s start=%" PRId64
               " dur=%" PRId64 " effect=%s strength=%d gain=%" PRId64 "\n",
               clip->id, clip->asset, registry->assets[aidx].kind, clip->track,
               clip->start, clip_duration(clip), clip->effect, clip->strength,
               clip->gain);
    }
    return ST_OK;
}
