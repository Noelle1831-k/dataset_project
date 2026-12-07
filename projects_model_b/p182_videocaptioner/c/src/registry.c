#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(Registry));
}

Track *reg_find(Registry *reg, const char *track_id) {
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->tracks[index]->track_id, track_id) == 0) {
            return reg->tracks[index];
        }
    }
    return NULL;
}

StatusCode reg_add_track(Registry *reg, const char *track_id, const char *lang,
                         int64_t duration_ms, Track **out) {
    if (reg_find(reg, track_id) != NULL) {
        return ST_DUP;
    }
    if (reg->count >= MAX_TRACKS) {
        return ST_LIMIT;
    }
    Track *track = dom_make_track(track_id, lang, duration_ms, reg->sequence + 1);
    if (track == NULL) {
        return ST_STATE;
    }
    reg->sequence += 1;
    int position = 0;
    while (position < reg->count &&
           strcmp(reg->tracks[position]->track_id, track_id) < 0) {
        position += 1;
    }
    for (int index = reg->count; index > position; --index) {
        reg->tracks[index] = reg->tracks[index - 1];
    }
    reg->tracks[position] = track;
    reg->count += 1;
    *out = track;
    return ST_OK;
}

StatusCode reg_add_cue(Registry *reg, const char *track_id, const Cue *cue, Track **out) {
    Track *track = reg_find(reg, track_id);
    if (track == NULL) {
        return ST_NOT_FOUND;
    }
    if (dom_cue_index(track, cue->start_ms) >= 0) {
        return ST_DUP;
    }
    if (track->cue_count >= MAX_CUES_PER_TRACK || reg->total_cues >= MAX_TOTAL_CUES) {
        return ST_LIMIT;
    }
    Cue *copy = dom_alloc_cue(cue);
    if (copy == NULL) {
        return ST_STATE;
    }
    dom_insert_cue(track, copy);
    reg->total_cues += 1;
    *out = track;
    return ST_OK;
}

StatusCode reg_put_cue(Track *track, const Cue *replacement) {
    int index = dom_cue_index(track, replacement->start_ms);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    *track->cues[index] = *replacement;
    return ST_OK;
}

StatusCode reg_remove_cue(Registry *reg, const char *track_id, int64_t start_ms,
                          Track **out, Cue *removed) {
    Track *track = reg_find(reg, track_id);
    if (track == NULL) {
        return ST_NOT_FOUND;
    }
    int index = dom_cue_index(track, start_ms);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    *removed = *track->cues[index];
    free(track->cues[index]);
    for (int pos = index; pos + 1 < track->cue_count; ++pos) {
        track->cues[pos] = track->cues[pos + 1];
    }
    track->cue_count -= 1;
    reg->total_cues -= 1;
    *out = track;
    return ST_OK;
}

StatusCode reg_restore_cue(Registry *reg, const char *track_id, const Cue *cue) {
    Track *track = reg_find(reg, track_id);
    if (track == NULL) {
        return ST_NOT_FOUND;
    }
    if (track->cue_count >= MAX_CUES_PER_TRACK) {
        return ST_LIMIT;
    }
    int index = dom_cue_index(track, cue->start_ms);
    if (index >= 0) {
        *track->cues[index] = *cue;
        reg->total_cues += 1;
        return ST_OK;
    }
    Cue *copy = dom_alloc_cue(cue);
    if (copy == NULL) {
        return ST_STATE;
    }
    dom_insert_cue(track, copy);
    reg->total_cues += 1;
    return ST_OK;
}

StatusCode reg_remove_track(Registry *reg, const char *track_id) {
    int index = -1;
    for (int pos = 0; pos < reg->count; ++pos) {
        if (strcmp(reg->tracks[pos]->track_id, track_id) == 0) {
            index = pos;
            break;
        }
    }
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    Track *track = reg->tracks[index];
    for (int pos = 0; pos < track->cue_count; ++pos) {
        free(track->cues[pos]);
    }
    reg->total_cues -= track->cue_count;
    free(track);
    for (int pos = index; pos + 1 < reg->count; ++pos) {
        reg->tracks[pos] = reg->tracks[pos + 1];
    }
    reg->count -= 1;
    return ST_OK;
}

int reg_all_tracks(Registry *reg, Track **out) {
    for (int index = 0; index < reg->count; ++index) {
        out[index] = reg->tracks[index];
    }
    return reg->count;
}

int reg_all_cues(Registry *reg, CueRef *out) {
    int total = 0;
    for (int index = 0; index < reg->count; ++index) {
        Track *track = reg->tracks[index];
        for (int cue_index = 0; cue_index < track->cue_count; ++cue_index) {
            out[total].track = track;
            out[total].cue = track->cues[cue_index];
            total += 1;
        }
    }
    return total;
}

void reg_free(Registry *reg) {
    for (int index = 0; index < reg->count; ++index) {
        Track *track = reg->tracks[index];
        for (int cue_index = 0; cue_index < track->cue_count; ++cue_index) {
            free(track->cues[cue_index]);
        }
        free(track);
    }
    memset(reg, 0, sizeof(Registry));
}
