#include "common.h"

int64_t dom_duration(const Cue *cue) {
    return cue->end_ms - cue->start_ms;
}

int dom_avg_conf(const Track *track) {
    if (track->cue_count == 0) {
        return 0;
    }
    int64_t total = 0;
    for (int index = 0; index < track->cue_count; ++index) {
        total += track->cues[index]->confidence;
    }
    return total / track->cue_count;
}

int64_t dom_total_duration(const Track *track) {
    int64_t total = 0;
    for (int index = 0; index < track->cue_count; ++index) {
        total += dom_duration(track->cues[index]);
    }
    return total;
}

Cue dom_make_cue(int64_t start_ms, int64_t end_ms, const char *text, int size,
                 const char *color, int confidence) {
    Cue cue;
    memset(&cue, 0, sizeof(cue));
    cue.start_ms = start_ms;
    cue.end_ms = end_ms;
    snprintf(cue.text, sizeof(cue.text), "%s", text);
    cue.size = size;
    snprintf(cue.color, sizeof(cue.color), "%s", color);
    cue.confidence = confidence;
    return cue;
}

Track *dom_make_track(const char *track_id, const char *lang, int64_t duration_ms,
                      int order) {
    Track *track = (Track *)calloc(1, sizeof(Track));
    if (track == NULL) {
        return NULL;
    }
    snprintf(track->track_id, sizeof(track->track_id), "%s", track_id);
    snprintf(track->lang, sizeof(track->lang), "%s", lang);
    track->duration_ms = duration_ms;
    track->order = order;
    return track;
}

Cue *dom_alloc_cue(const Cue *src) {
    Cue *cue = (Cue *)malloc(sizeof(Cue));
    if (cue == NULL) {
        return NULL;
    }
    memcpy(cue, src, sizeof(Cue));
    return cue;
}

int dom_cue_index(const Track *track, int64_t start_ms) {
    for (int index = 0; index < track->cue_count; ++index) {
        if (track->cues[index]->start_ms == start_ms) {
            return index;
        }
    }
    return -1;
}

void dom_insert_cue(Track *track, Cue *cue) {
    int position = 0;
    while (position < track->cue_count &&
           track->cues[position]->start_ms < cue->start_ms) {
        position += 1;
    }
    for (int index = track->cue_count; index > position; --index) {
        track->cues[index] = track->cues[index - 1];
    }
    track->cues[position] = cue;
    track->cue_count += 1;
}
