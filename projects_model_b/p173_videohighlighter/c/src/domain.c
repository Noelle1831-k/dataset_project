#include "common.h"

static void dom_copy_id(char *dest, const char *source) {
    snprintf(dest, ID_CAP, "%s", source);
}

void dom_init_video(Video *video, const char *video_id, int64_t duration) {
    dom_copy_id(video->video_id, video_id);
    video->duration = duration;
    video->segments = NULL;
    video->seg_count = 0;
    video->seg_cap = 0;
}

void dom_free_video(Video *video) {
    free(video->segments);
    video->segments = NULL;
    video->seg_count = 0;
    video->seg_cap = 0;
}

void dom_init_segment(Segment *segment, const char *sid, int64_t start,
                      int64_t end, int64_t score) {
    dom_copy_id(segment->sid, sid);
    segment->start = start;
    segment->end = end;
    segment->score = score;
}

bool dom_add_segment(Video *video, const Segment *segment) {
    if (video->seg_count >= MAX_SEGMENTS) {
        return false;
    }
    if (video->seg_count == video->seg_cap) {
        int next_cap = video->seg_cap == 0 ? 4 : video->seg_cap * 2;
        if (next_cap > MAX_SEGMENTS) {
            next_cap = MAX_SEGMENTS;
        }
        Segment *grown = realloc(video->segments, (size_t)next_cap * sizeof(Segment));
        if (grown == NULL) {
            return false;
        }
        video->segments = grown;
        video->seg_cap = next_cap;
    }
    video->segments[video->seg_count] = *segment;
    video->seg_count += 1;
    return true;
}

void dom_clone_video(Video *dest, const Video *source) {
    dom_init_video(dest, source->video_id, source->duration);
    int index = 0;
    for (; index < source->seg_count; index += 1) {
        if (!dom_add_segment(dest, &source->segments[index])) {
            break;
        }
    }
}

Segment *dom_find_segment(Video *video, const char *sid) {
    int index = 0;
    for (; index < video->seg_count; index += 1) {
        if (strcmp(video->segments[index].sid, sid) == 0) {
            return &video->segments[index];
        }
    }
    return NULL;
}

bool dom_remove_segment(Video *video, const char *sid) {
    int index = 0;
    for (; index < video->seg_count; index += 1) {
        if (strcmp(video->segments[index].sid, sid) == 0) {
            int move_index = index;
            for (; move_index + 1 < video->seg_count; move_index += 1) {
                video->segments[move_index] = video->segments[move_index + 1];
            }
            video->seg_count -= 1;
            return true;
        }
    }
    return false;
}

int64_t dom_total_score(const Video *video) {
    int64_t total = 0;
    int index = 0;
    for (; index < video->seg_count; index += 1) {
        total += video->segments[index].score;
    }
    return total;
}

bool dom_valid_duration(int64_t duration) {
    return duration >= DURATION_MIN && duration <= DURATION_MAX;
}

bool dom_valid_score(int64_t score) {
    return score >= SCORE_MIN && score <= SCORE_MAX;
}

bool dom_valid_interval(int64_t start, int64_t end, int64_t duration) {
    return start >= 0 && start < end && end <= duration &&
           end - start >= SEGMENT_MIN_MS;
}
