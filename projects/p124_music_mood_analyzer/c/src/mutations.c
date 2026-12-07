#include "app.h"

static void build_track(Track *track, const char *track_id, const int *features) {
    memset(track, 0, sizeof(Track));
    strncpy(track->id, track_id, MAX_ID_LEN + 7);
    track->tempo = features[0];
    track->energy = features[1];
    track->valence = features[2];
    track->acoustic = features[3];
    track->score = (track->energy * 6 + track->valence * 2 + tempo_scaled(track->tempo)
                    + (100 - track->acoustic) * 2) / 5;
    const char *mood = classify_mood(track->score, track->energy, track->valence);
    strncpy(track->mood, mood, 15);
}

int add_track(Store *store, History *history, const char *track_id, const int *features) {
    if (store_has(store, track_id)) {
        return 0;
    }
    Track pre;
    memset(&pre, 0, sizeof(Track));
    history_push(history, "ADD", track_id, 0, &pre);
    Track track;
    build_track(&track, track_id, features);
    return store_put(store, &track);
}

int set_track(Store *store, History *history, const char *track_id, const int *features) {
    Track *existing = store_get(store, track_id);
    if (existing == NULL) {
        return 0;
    }
    history_push(history, "SET", track_id, 1, existing);
    Track track;
    build_track(&track, track_id, features);
    return store_put(store, &track);
}

int delete_track(Store *store, History *history, const char *track_id) {
    Track *existing = store_get(store, track_id);
    if (existing == NULL) {
        return 0;
    }
    history_push(history, "DEL", track_id, 1, existing);
    return store_remove(store, track_id);
}

void apply_snapshot(Store *store, const HistoryEntry *entry) {
    if (!entry->present) {
        store_remove(store, entry->id);
        return;
    }
    store_put(store, &entry->snapshot);
}
