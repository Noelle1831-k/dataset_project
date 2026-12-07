#include "common.h"

int64_t met_mean(const int64_t *values, int count) {
    if (count == 0) return 0;
    int64_t total = 0;
    for (int index = 0; index < count; index++) total += values[index];
    return total / count;
}

int64_t met_lower_median(const int64_t *values, int count) {
    int64_t ordered[MAX_TRACKS];
    int64_t total = 0;
    if (count == 0) return 0;
    for (int index = 0; index < count; index++) ordered[index] = values[index];
    for (int index = 0; index < count; index++) {
        for (int other = index + 1; other < count; other++) {
            if (ordered[other] < ordered[index]) {
                int64_t swap = ordered[index];
                ordered[index] = ordered[other];
                ordered[other] = swap;
            }
        }
    }
    total = (int64_t)count;
    return ordered[(total - 1) / 2];
}

int64_t met_percentile_90(const int64_t *values, int count) {
    int64_t ordered[MAX_TRACKS];
    if (count == 0) return 0;
    for (int index = 0; index < count; index++) ordered[index] = values[index];
    for (int index = 1; index < count; index++) {
        int64_t key = ordered[index];
        int cursor = index - 1;
        while (cursor >= 0 && ordered[cursor] > key) {
            ordered[cursor + 1] = ordered[cursor];
            cursor--;
        }
        ordered[cursor + 1] = key;
    }
    int64_t raw = ((int64_t)count * 90 + 99) / 100 - 1;
    int index = raw < 0 ? 0 : (int)raw;
    return ordered[index];
}

void met_summarize_tracks(const Track *tracks, int count, Summary *summary) {
    int64_t confidences[MAX_TRACKS];
    summary->count = count;
    summary->high = 0;
    for (int index = 0; index < count; index++) {
        confidences[index] = tracks[index].confidence;
        if (tracks[index].confidence >= 8500) summary->high++;
    }
    summary->mean_confidence = met_mean(confidences, count);
    summary->median_confidence = met_lower_median(confidences, count);
    summary->p90_confidence = met_percentile_90(confidences, count);
}

void met_summarize_registry(const Registry *registry, Summary *summary) {
    met_summarize_tracks(registry->tracks, registry->count, summary);
}

void met_render_summary(const Summary *summary, char *out, size_t out_size) {
    snprintf(out, out_size,
             "SUMMARY count=%" PRId64 " mean_confidence=%" PRId64
             " median_confidence=%" PRId64 " p90_confidence=%" PRId64 " high=%" PRId64,
             summary->count, summary->mean_confidence, summary->median_confidence,
             summary->p90_confidence, summary->high);
}

void met_render_track(const Track *track, char *out, size_t out_size) {
    snprintf(out, out_size,
             "TRACK %s genre=%s confidence=%" PRId64 " energy=%" PRId64
             " tempo=%" PRId64 " tier=%s",
             track->id, track->genre, track->confidence, track->energy,
             track->tempo, dom_tier(track->confidence));
}

const char *met_status_error(StatusCode status) {
    if (status == ST_RANGE) return "ERR RANGE";
    if (status == ST_DUP_ID) return "ERR DUP_ID";
    if (status == ST_NOT_FOUND) return "ERR NOT_FOUND";
    if (status == ST_EMPTY) return "ERR EMPTY";
    return "ERR ARG";
}
