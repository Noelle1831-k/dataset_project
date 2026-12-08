#include "common.h"

void met_render_clip(const Clip *clip, char out[], size_t cap) {
    snprintf(out, cap, "CLIP id=%s duration=%" PRId64 " fps=%d res=%dx%d bitrate=%d quality=%d",
             clip->id, clip->duration, clip->fps, clip->width, clip->height,
             clip->bitrate, clip->quality);
}

void met_render_project(const Project *project, char out[], size_t cap) {
    char joined[136];
    int i;
    joined[0] = '\0';
    for (i = 0; i < project->clip_count; i++) {
        if (i > 0) strncat(joined, ",", sizeof(joined) - strlen(joined) - 1);
        strncat(joined, project->clip_ids[i], sizeof(joined) - strlen(joined) - 1);
    }
    snprintf(out, cap, "PROJECT id=%s clips=%s mode=%s total=%" PRId64
             " smooth=%d overlap=%" PRId64 " clamped=%d alerts=%s",
             project->id, joined, project->mode, project->total, project->smooth,
             project->requested, project->clamped, project->alerts);
}

void met_render_rank(int rank, const char *pid, int64_t value, char out[], size_t cap) {
    snprintf(out, cap, "RANK rank=%d project=%s value=%" PRId64, rank, pid, value);
}

void met_summarize(const int64_t *values, int count, Stats *stats) {
    int64_t ordered[MAX_CLIPS], total = 0, deviation = 0, mad;
    int i, j;
    memset(stats, 0, sizeof(*stats));
    stats->count = count;
    if (count == 0) return;
    for (i = 0; i < count; i++) {
        int64_t value = values[i];
        for (j = i - 1; j >= 0 && ordered[j] > value; j--) ordered[j + 1] = ordered[j];
        ordered[j + 1] = value;
        total += value;
    }
    stats->mean = total / count;
    stats->median = count % 2 ? ordered[count / 2] :
        (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
    stats->p90 = ordered[((count - 1) * 90) / 100];
    for (i = 0; i < count; i++) deviation += llabs(ordered[i] - stats->mean);
    mad = deviation / count;
    if (mad != 0) for (i = 0; i < count; i++)
        if (llabs(ordered[i] - stats->mean) > 2 * mad) stats->outliers++;
}

void met_render_stats(const char *scope, const char *metric, const Stats *stats,
                      char out[], size_t cap) {
    snprintf(out, cap, "OK QUERY mode=stats scope=%s metric=%s count=%d mean=%" PRId64
             " median=%" PRId64 " p90=%" PRId64 " outliers=%d",
             scope, metric, stats->count, stats->mean, stats->median, stats->p90, stats->outliers);
}
