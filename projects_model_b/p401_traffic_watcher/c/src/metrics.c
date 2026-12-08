#include "common.h"

void lb_reset(LineBuf *out) {
    out->count = 0;
}

void lb_push(LineBuf *out, const char *text) {
    if (out->count >= LINE_CAP) {
        return;
    }
    snprintf(out->lines[out->count], TEXT_CAP, "%s", text);
    out->count += 1;
}

void met_action(LineBuf *out, const char *verb, const Segment *segment) {
    char text[TEXT_CAP];
    snprintf(text, sizeof(text), "OK %s id=%s status=%s score=%lld",
             verb, segment->id, segment->status, (long long)segment->score);
    lb_push(out, text);
}

void met_segment(LineBuf *out, const Segment *segment) {
    char text[TEXT_CAP];
    snprintf(text, sizeof(text),
             "OK REPORT id=%s name=%s speed=%lld flow=%lld occ=%lld "
             "score=%lld status=%s",
             segment->id, segment->name, (long long)segment->speed,
             (long long)segment->flow, (long long)segment->occ,
             (long long)segment->score, segment->status);
    lb_push(out, text);
}

static int64_t met_mean(const int64_t *values, size_t count) {
    if (count == 0) return 0;
    int64_t total = 0;
    for (size_t index = 0; index < count; ++index) total += values[index];
    return total / (int64_t)count;
}

static int met_compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

static int64_t met_lower_median(int64_t *values, size_t count) {
    if (count == 0) return 0;
    qsort(values, count, sizeof(int64_t), met_compare_i64);
    return values[(count - 1) / 2];
}

static int64_t met_nearest_rank(int64_t *values, size_t count, int64_t percent) {
    if (count == 0) return 0;
    qsort(values, count, sizeof(int64_t), met_compare_i64);
    int64_t rank = (percent * (int64_t)count + 99) / 100;
    int64_t index = rank - 1;
    if (index < 0) index = 0;
    if (index >= (int64_t)count) index = (int64_t)count - 1;
    return values[index];
}

void met_aggregate(LineBuf *out, const Segment *segments, size_t count,
                   const int counts[4], const char *top_id) {
    int64_t speeds[SEG_CAP];
    int64_t occs[SEG_CAP];
    int64_t scores[SEG_CAP];
    for (size_t index = 0; index < count; ++index) {
        speeds[index] = segments[index].speed;
        occs[index] = segments[index].occ;
        scores[index] = segments[index].score;
    }
    int64_t median_speed = met_lower_median(speeds, count);
    int64_t p90_score = met_nearest_rank(scores, count, 90);
    char text[TEXT_CAP];
    snprintf(text, sizeof(text),
             "OK REPORT count=%zu free=%d busy=%d heavy=%d gridlock=%d "
             "avg_speed=%lld avg_occ=%lld avg_score=%lld median_speed=%lld "
             "p90_score=%lld top_id=%s",
             count, counts[0], counts[1], counts[2], counts[3],
             (long long)met_mean(speeds, count),
             (long long)met_mean(occs, count),
             (long long)met_mean(scores, count),
             (long long)median_speed, (long long)p90_score, top_id);
    lb_push(out, text);
}

void met_filter_header(LineBuf *out, size_t total) {
    char text[TEXT_CAP];
    snprintf(text, sizeof(text), "OK FILTER count=%zu", total);
    lb_push(out, text);
}

void met_filter_row(LineBuf *out, const Segment *segment) {
    char text[TEXT_CAP];
    snprintf(text, sizeof(text),
             "ROW id=%s score=%lld status=%s speed=%lld occ=%lld",
             segment->id, (long long)segment->score, segment->status,
             (long long)segment->speed, (long long)segment->occ);
    lb_push(out, text);
}

void met_board_header(LineBuf *out, size_t total) {
    char text[TEXT_CAP];
    snprintf(text, sizeof(text), "OK LEADERBOARD count=%zu", total);
    lb_push(out, text);
}

void met_rank_row(LineBuf *out, size_t rank, const Segment *segment) {
    char text[TEXT_CAP];
    snprintf(text, sizeof(text), "RANK rank=%zu id=%s score=%lld status=%s",
             rank, segment->id, (long long)segment->score, segment->status);
    lb_push(out, text);
}
