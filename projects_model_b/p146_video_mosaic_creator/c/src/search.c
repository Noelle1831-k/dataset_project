#include "common.h"

bool srch_matches(const Clip *clip, int64_t min_motion, const char *tag) {
    if (clip->motion < min_motion) {
        return false;
    }
    if (strcmp(tag, TAG_ANY) != 0 && strcmp(clip->tag, tag) != 0) {
        return false;
    }
    return true;
}

static int cmp_clip_ptr(const void *left, const void *right) {
    const Clip *a = *(const Clip *const *)left;
    const Clip *b = *(const Clip *const *)right;
    if (a->motion != b->motion) {
        return a->motion > b->motion ? -1 : 1;
    }
    if (a->duration_ms != b->duration_ms) {
        return a->duration_ms > b->duration_ms ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int srch_filter(const Registry *reg, int64_t min_motion, const char *tag,
                const Clip *found[], int max_found) {
    int count = 0;
    int i;
    for (i = 0; i < reg->clip_count && count < max_found; i += 1) {
        if (srch_matches(&reg->clips[i], min_motion, tag)) {
            found[count] = &reg->clips[i];
            count += 1;
        }
    }
    qsort((void *)found, (size_t)count, sizeof(found[0]), cmp_clip_ptr);
    return count;
}

int srch_effects(const Registry *reg, int64_t speed_bp, Effect *rows, int max_rows) {
    int count = 0;
    int i;
    for (i = 0; i < MAX_CELLS && count < max_rows; i += 1) {
        const Clip *clip;
        if (!reg->cells[i].used) {
            continue;
        }
        clip = reg_find_clip(reg, reg->cells[i].clip_id);
        if (clip == NULL) {
            continue;
        }
        rows[count].cell = i;
        rows[count].clip = *clip;
        rows[count].eff = dom_effective_ms(clip->duration_ms, speed_bp);
        count += 1;
    }
    return count;
}

static int cmp_effect(const void *left, const void *right) {
    const Effect *a = (const Effect *)left;
    const Effect *b = (const Effect *)right;
    if (a->clip.motion != b->clip.motion) {
        return a->clip.motion > b->clip.motion ? -1 : 1;
    }
    if (a->eff != b->eff) {
        return a->eff > b->eff ? -1 : 1;
    }
    return strcmp(a->clip.id, b->clip.id);
}

int srch_top(const Effect *rows, int n, Effect *out, int limit) {
    Effect sorted[MAX_CELLS];
    int count;
    int i;
    if (n > MAX_CELLS) {
        n = MAX_CELLS;
    }
    if (limit <= 0 || n <= 0) {
        return 0;
    }
    memcpy(sorted, rows, (size_t)n * sizeof(Effect));
    qsort(sorted, (size_t)n, sizeof(Effect), cmp_effect);
    count = n < limit ? n : limit;
    for (i = 0; i < count; i += 1) {
        out[i] = sorted[i];
    }
    return count;
}
