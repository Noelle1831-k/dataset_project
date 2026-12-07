#include "app.h"

long long score_clip(const Clip *clip) {
    long long duration_part = trunc_div(clip->duration, 10);
    long long filter_part = trunc_div(clip->intensity * filter_weight(clip->filter), 10000);
    long long overlay_part = clip->overlays * 120;
    long long audio_part = trunc_div(clip->gain, 10);
    return duration_part + filter_part + overlay_part + audio_part;
}

static int compare_ranked(const void *left, const void *right) {
    const Ranked *a = (const Ranked *)left;
    const Ranked *b = (const Ranked *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->clip.start != b->clip.start) {
        return a->clip.start < b->clip.start ? -1 : 1;
    }
    return strcmp(a->clip.id, b->clip.id);
}

int rank_items(const Store *store, long long limit, Ranked *ranked) {
    int count = store->count;
    for (int index = 0; index < count; index += 1) {
        ranked[index].clip = store->clips[index];
        ranked[index].score = score_clip(&store->clips[index]);
    }
    qsort(ranked, (size_t)count, sizeof(Ranked), compare_ranked);
    if (limit < count) {
        count = (int)limit;
    }
    return count;
}

const char *best_clip_id(const Store *store) {
    if (store->count == 0) {
        return "-";
    }
    const Clip *best = &store->clips[0];
    long long best_score = score_clip(best);
    for (int index = 1; index < store->count; index += 1) {
        const Clip *candidate = &store->clips[index];
        long long candidate_score = score_clip(candidate);
        if (candidate_score > best_score) {
            best = candidate;
            best_score = candidate_score;
        } else if (candidate_score == best_score) {
            if (candidate->start < best->start) {
                best = candidate;
            } else if (candidate->start == best->start &&
                       strcmp(candidate->id, best->id) < 0) {
                best = candidate;
            }
        }
    }
    return best->id;
}

void render_rank(const Store *store, long long limit) {
    Ranked ranked[MAX_CLIPS];
    int count = rank_items(store, limit, ranked);
    printf("RANK %d\n", count);
    for (int index = 0; index < count; index += 1) {
        printf("R %s %lld\n", ranked[index].clip.id, ranked[index].score);
    }
}
