#include "common.h"

int64_t met_mean(int64_t total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / (int64_t)count;
}

void met_format_registered(const Video *video, char *line, size_t cap) {
    snprintf(line, cap, "OK REGISTERED %s %" PRId64 " 0", video->video_id,
             video->duration);
}

void met_format_added(const Video *video, const Segment *segment, char *line, size_t cap) {
    snprintf(line, cap, "OK ADDED %s %s %d", video->video_id, segment->sid,
             video->seg_count);
}

void met_format_updated(const Video *video, const Segment *segment, char *line, size_t cap) {
    snprintf(line, cap, "OK UPDATED %s %s %" PRId64, video->video_id, segment->sid,
             segment->score);
}

void met_format_removed(const Video *video, const char *sid, char *line, size_t cap) {
    snprintf(line, cap, "OK REMOVED %s %s %d", video->video_id, sid,
             video->seg_count);
}

void met_format_rollback(int steps, const Registry *registry, char *line, size_t cap) {
    snprintf(line, cap, "OK ROLLBACK %d %d %" PRId64, steps,
             reg_video_count(registry), reg_segment_count(registry));
}

void met_format_reel(const Video *video, const Reel *reel, char *line, size_t cap) {
    int64_t total = 0;
    int index = 0;
    for (; index < reel->count; index += 1) {
        total += reel->items[index]->score;
    }
    size_t written = (size_t)snprintf(
        line, cap, "REEL %s %" PRId64 " %" PRId64 " %d", video->video_id,
        reel->used, total, reel->count);
    index = 0;
    for (; index < reel->count && written < cap; index += 1) {
        int added = snprintf(line + written, cap - written, " %s",
                             reel->items[index]->sid);
        if (added < 0) {
            break;
        }
        written += (size_t)added;
    }
}

void met_format_rank(const RankRow *row, int rank, char *line, size_t cap) {
    int64_t average = met_mean(row->total, row->count);
    snprintf(line, cap, "RANK %d %s %" PRId64 " %d %" PRId64 " %" PRId64, rank,
             row->video->video_id, row->total, row->count, row->video->duration,
             average);
}
