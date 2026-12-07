#include "app.h"

int interval_for(int mode, int style) {
    if (style == 0) {
        return mode == 0 ? 4 : 3;
    }
    if (style == 1) {
        return 7;
    }
    if (style == 2) {
        return mode == 0 ? 9 : 8;
    }
    return 12;
}

int longest_run(const Event *notes, int count) {
    if (count == 0) {
        return 0;
    }
    int best = 1;
    int current = 1;
    int index = 1;
    while (index < count) {
        if (notes[index].pitch >= notes[index - 1].pitch) {
            current += 1;
        } else {
            current = 1;
        }
        if (current > best) {
            best = current;
        }
        index += 1;
    }
    return best;
}

const char *add_track(Store *store, const char *track_id, int root, int mode,
                      int tempo, int level) {
    if (tempo < 30 || tempo > 240) {
        return "ERR TEMPO";
    }
    if (level < 0 || level > 100) {
        return "ERR LEVEL";
    }
    if (store_find(store, track_id) != NULL) {
        return "ERR EXISTS";
    }
    if (store->count >= MAX_TRACKS) {
        return "ERR CAPACITY";
    }
    Track track;
    memset(&track, 0, sizeof(Track));
    snprintf(track.id, ID_SIZE, "%s", track_id);
    track.root = root;
    track.mode = mode;
    track.tempo = tempo;
    track.level = level;
    if (!store_append(store, &track)) {
        return "ERR CAPACITY";
    }
    return NULL;
}

const char *add_note(Store *store, const char *track_id, int pitch,
                     int duration) {
    Track *track = store_find(store, track_id);
    if (track == NULL) {
        return "ERR NOT_FOUND";
    }
    if (track->note_count >= MAX_NOTES) {
        return "ERR CAPACITY";
    }
    Event *event = &track->notes[track->note_count];
    event->pitch = pitch;
    event->duration = duration;
    event->src = track->note_count;
    track->note_count += 1;
    return NULL;
}

const char *update_track(Store *store, const char *track_id, int field,
                         int value) {
    Track *track = store_find(store, track_id);
    if (track == NULL) {
        return "ERR NOT_FOUND";
    }
    if (field == 0) {
        if (value < 30 || value > 240) {
            return "ERR TEMPO";
        }
        track->tempo = value;
    } else if (field == 1) {
        if (value < 0 || value > 100) {
            return "ERR LEVEL";
        }
        track->level = value;
        track->harmony_count = 0;
        track->score = 0;
    } else if (field == 2) {
        if (value < 0 || value > 11) {
            return "ERR ROOT";
        }
        track->root = value;
        track->harmony_count = 0;
        track->score = 0;
    } else {
        if (value != 0 && value != 1) {
            return "ERR MODE";
        }
        track->mode = value;
        track->harmony_count = 0;
        track->score = 0;
    }
    return NULL;
}

const char *delete_track(Store *store, const char *track_id) {
    if (store_find(store, track_id) == NULL) {
        return "ERR NOT_FOUND";
    }
    if (!store_remove(store, track_id)) {
        return "ERR NOT_FOUND";
    }
    return NULL;
}

HarmonyResult harmonize_track(Store *store, const char *track_id, int style) {
    HarmonyResult result;
    result.error = NULL;
    result.count = 0;
    result.coverage = 0;
    result.score = 0;
    Track *track = store_find(store, track_id);
    if (track == NULL) {
        result.error = "ERR NOT_FOUND";
        return result;
    }
    int note_count = track->note_count;
    if (note_count == 0) {
        result.error = "ERR EMPTY_TRACK";
        return result;
    }
    int amount = (note_count * track->level + 99) / 100;
    int interval = interval_for(track->mode, style);
    int seen[MAX_HARMONY];
    int seen_count = 0;
    int index = 0;
    while (index < amount) {
        Event source = track->notes[index];
        int pitch = source.pitch + interval;
        while (pitch > 127) {
            pitch -= 12;
        }
        int guard = 0;
        while (!in_scale(pitch, track->root, track->mode) && guard < 6) {
            pitch += 1;
            if (pitch > 127) {
                pitch -= 12;
            }
            guard += 1;
        }
        track->harmony[index].pitch = pitch;
        track->harmony[index].duration = source.duration;
        track->harmony[index].src = index;
        int found = 0;
        int scan = 0;
        while (scan < seen_count) {
            if (seen[scan] == pitch) {
                found = 1;
                break;
            }
            scan += 1;
        }
        if (!found) {
            seen[seen_count] = pitch;
            seen_count += 1;
        }
        index += 1;
    }
    track->harmony_count = amount;
    result.count = amount;
    result.coverage = (amount * 100) / note_count;
    int run = longest_run(track->notes, note_count);
    int score = result.coverage * 6 + track->level * 3 + run * 8 +
                seen_count * 2;
    if (score > 1000) {
        score = 1000;
    }
    track->score = score;
    result.score = score;
    return result;
}

const char *normalized_set(int field, int value, char *buffer, size_t size) {
    if (field == 2) {
        return root_name(value);
    }
    if (field == 3) {
        return mode_name(value);
    }
    snprintf(buffer, size, "%d", value);
    return buffer;
}
