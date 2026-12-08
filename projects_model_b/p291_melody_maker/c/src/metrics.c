#include "common.h"

int met_report(const Track *track, char *buffer, size_t cap) {
    int64_t notes = track->note_count;
    int64_t beats = dom_beats(track);
    int64_t average = 0;
    int64_t velocity = 0;
    int64_t density = 0;
    int low = 0;
    int high = 0;
    dom_bounds(track, &low, &high);
    if (notes > 0) {
        average = beats * 10000 / notes;
        velocity = dom_velocity(track) / notes;
        density = notes * 10000 / beats;
    }
    int written = snprintf(buffer, cap,
        "OK REPORT id=%s style=%s instrument=%s tempo=%d notes=%" PRId64
        " beats=%" PRId64 " avgdur_bp=%" PRId64 " low=%d high=%d range=%d"
        " velavg=%" PRId64 " density_bp=%" PRId64,
        track->id, track->style, track->instrument, track->tempo,
        notes, beats, average, low, high, notes > 0 ? high - low : 0,
        velocity, density);
    return written >= 0 && (size_t)written < cap;
}

void met_collection(const Registry *reg) {
    int64_t tracks = reg->count;
    int64_t notes = reg_note_total(reg);
    int64_t beats = reg_beat_total(reg);
    int64_t mean = tracks > 0 ? notes * 10000 / tracks : 0;
    printf("METRICS tracks=%" PRId64 " notes=%" PRId64 " beats=%" PRId64
           " mean_notes_bp=%" PRId64 "\n", tracks, notes, beats, mean);
}
