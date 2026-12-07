#include "common.h"

void met_track_line(const Track *track, char *out, size_t cap) {
    snprintf(out, cap, "TRACK id=%s key=%" PRId64 " style=%s level=%" PRId64
             " score=%" PRId64 " notes=%d harmony=%d",
             track->id, track->key, track->style, track->level,
             track->score, track->note_count, track->harmony_count);
}

void met_report_track(const Track *track, int64_t version, char *out, size_t cap) {
    const int64_t mean = track->harmony_count == 0
                             ? 0
                             : track->total_interval / track->harmony_count;
    snprintf(out, cap, "REPORT id=%s key=%" PRId64 " style=%s level=%" PRId64
             " notes=%d harmony=%d mean=%" PRId64 " span=%" PRId64
             " tension=%" PRId64 " score=%" PRId64 " version=%" PRId64,
             track->id, track->key, track->style, track->level,
             track->note_count, track->harmony_count, mean, track->span,
             track->tension, track->score, version);
}

void met_report_global(const Registry *registry, int64_t version, char *out, size_t cap) {
    const Aggregate totals = reg_aggregate(registry);
    if (totals.tracks == 0) {
        snprintf(out, cap, "REPORT tracks=0 notes=0 harmony=0 mean=0 span=0 "
                 "tension=0 score=0 top=- version=%" PRId64, version);
        return;
    }
    const int64_t mean = totals.harmony == 0 ? 0 : totals.total_interval / totals.harmony;
    const int64_t span = totals.harmony == 0 ? 0 : totals.max_note - totals.min_note;
    const int64_t average = totals.score / totals.tracks;
    const Track *top = NULL;
    for (size_t i = 0; i < registry->count; ++i) {
        const Track *track = &registry->items[i];
        if (top == NULL || track->score > top->score ||
            (track->score == top->score && strcmp(track->id, top->id) < 0)) {
            top = track;
        }
    }
    snprintf(out, cap, "REPORT tracks=%" PRId64 " notes=%" PRId64
             " harmony=%" PRId64 " mean=%" PRId64 " span=%" PRId64
             " tension=%" PRId64 " score=%" PRId64 " top=%s version=%" PRId64,
             totals.tracks, totals.notes, totals.harmony, mean, span,
             totals.tension, average, top == NULL ? "-" : top->id, version);
}
