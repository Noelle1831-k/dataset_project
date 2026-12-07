#include "common.h"

bool srch_conflict(const Segment *left, const Segment *right) {
    return left->start < right->end && right->start < left->end;
}

static int candidate_compare(const void *left_arg, const void *right_arg) {
    const Segment *left = *(const Segment *const *)left_arg;
    const Segment *right = *(const Segment *const *)right_arg;
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    int64_t left_length = left->end - left->start;
    int64_t right_length = right->end - right->start;
    if (left_length != right_length) {
        return left_length < right_length ? -1 : 1;
    }
    if (left->start != right->start) {
        return left->start < right->start ? -1 : 1;
    }
    return strcmp(left->sid, right->sid);
}

static int chronological_compare(const void *left_arg, const void *right_arg) {
    const Segment *left = *(const Segment *const *)left_arg;
    const Segment *right = *(const Segment *const *)right_arg;
    if (left->start != right->start) {
        return left->start < right->start ? -1 : 1;
    }
    return strcmp(left->sid, right->sid);
}

void srch_select_reel(const Video *video, int64_t budget, Reel *reel) {
    const Segment *ordered[MAX_SEGMENTS];
    int ordered_count = 0;
    int index = 0;
    for (; index < video->seg_count; index += 1) {
        ordered[ordered_count] = &video->segments[index];
        ordered_count += 1;
    }
    qsort(ordered, (size_t)ordered_count, sizeof(ordered[0]), candidate_compare);
    reel->count = 0;
    reel->used = 0;
    index = 0;
    for (; index < ordered_count; index += 1) {
        const Segment *segment = ordered[index];
        int64_t length = segment->end - segment->start;
        if (length > budget - reel->used) {
            continue;
        }
        bool blocked = false;
        int picked = 0;
        for (; picked < reel->count; picked += 1) {
            if (srch_conflict(segment, reel->items[picked])) {
                blocked = true;
                break;
            }
        }
        if (blocked) {
            continue;
        }
        reel->items[reel->count] = segment;
        reel->count += 1;
        reel->used += length;
    }
    qsort((void *)reel->items, (size_t)reel->count, sizeof(reel->items[0]),
          chronological_compare);
}

static int rank_compare(const void *left_arg, const void *right_arg) {
    const RankRow *left = (const RankRow *)left_arg;
    const RankRow *right = (const RankRow *)right_arg;
    if (left->total != right->total) {
        return left->total > right->total ? -1 : 1;
    }
    if (left->count != right->count) {
        return left->count > right->count ? -1 : 1;
    }
    return strcmp(left->video->video_id, right->video->video_id);
}

int srch_rank(const Registry *registry, int top_k, int64_t min_total, int min_segments,
              RankRow *rows, int row_cap) {
    int count = 0;
    int index = 0;
    for (; index < registry->video_count && count < row_cap; index += 1) {
        const Video *video = &registry->videos[index];
        int64_t total = dom_total_score(video);
        int segments = video->seg_count;
        if (total >= min_total && segments >= min_segments) {
            rows[count].video = video;
            rows[count].total = total;
            rows[count].count = segments;
            count += 1;
        }
    }
    qsort(rows, (size_t)count, sizeof(RankRow), rank_compare);
    if (count > top_k) {
        count = top_k;
    }
    return count;
}
