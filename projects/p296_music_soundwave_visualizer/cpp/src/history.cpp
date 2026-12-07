#include "app.hpp"

void record_def(std::vector<Undo> &history, const std::string &tid) {
    Undo entry;
    entry.kind = "DEF";
    entry.id = tid;
    entry.prev = 0;
    entry.zoom = 0;
    entry.pan = 0;
    entry.rot = 0;
    history.push_back(entry);
    if (static_cast<int>(history.size()) > MAX_HISTORY) {
        history.erase(history.begin());
    }
}

void record_push(std::vector<Undo> &history, const std::string &tid, int prev) {
    Undo entry;
    entry.kind = "PUSH";
    entry.id = tid;
    entry.prev = prev;
    entry.zoom = 0;
    entry.pan = 0;
    entry.rot = 0;
    history.push_back(entry);
    if (static_cast<int>(history.size()) > MAX_HISTORY) {
        history.erase(history.begin());
    }
}

void record_view(std::vector<Undo> &history, const std::string &tid, int zoom,
                 int pan, int rot) {
    Undo entry;
    entry.kind = "VIEW";
    entry.id = tid;
    entry.prev = 0;
    entry.zoom = zoom;
    entry.pan = pan;
    entry.rot = rot;
    history.push_back(entry);
    if (static_cast<int>(history.size()) > MAX_HISTORY) {
        history.erase(history.begin());
    }
}

void record_drop(std::vector<Undo> &history, const Track &track) {
    Undo entry;
    entry.kind = "DROP";
    entry.id = track.id;
    entry.prev = 0;
    entry.zoom = 0;
    entry.pan = 0;
    entry.rot = 0;
    entry.snapshot = clone_track(track);
    history.push_back(entry);
    if (static_cast<int>(history.size()) > MAX_HISTORY) {
        history.erase(history.begin());
    }
}

std::string undo(Store &store, std::vector<Undo> &history) {
    if (history.empty()) {
        return "ERR HISTORY_EMPTY";
    }
    Undo entry = history.back();
    history.pop_back();
    std::string kind = entry.kind;
    if (kind == "DEF") {
        drop_track(store, entry.id);
    } else if (kind == "PUSH") {
        Track *track = get_track(store, entry.id);
        if (track != NULL) {
            track->samples.resize(static_cast<size_t>(entry.prev));
        }
    } else if (kind == "VIEW") {
        Track *track = get_track(store, entry.id);
        if (track != NULL) {
            track->zoom = entry.zoom;
            track->pan = entry.pan;
            track->rot = entry.rot;
        }
    } else {
        add_track(store, clone_track(entry.snapshot));
    }
    return "OK UNDO " + kind + " " + entry.id;
}
