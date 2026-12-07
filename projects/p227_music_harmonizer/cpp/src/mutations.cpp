#include "app.hpp"

#include <set>

namespace app {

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

int longest_run(const std::vector<Event> &notes) {
    if (notes.empty()) {
        return 0;
    }
    int best = 1;
    int current = 1;
    for (std::size_t index = 1; index < notes.size(); ++index) {
        if (notes[index].pitch >= notes[index - 1].pitch) {
            current += 1;
        } else {
            current = 1;
        }
        if (current > best) {
            best = current;
        }
    }
    return best;
}

std::string add_track(Store &store, const std::string &track_id, int root,
                      int mode, int tempo, int level) {
    if (tempo < 30 || tempo > 240) {
        return "ERR TEMPO";
    }
    if (level < 0 || level > 100) {
        return "ERR LEVEL";
    }
    if (store.find(track_id) != nullptr) {
        return "ERR EXISTS";
    }
    store.append(Track(track_id, root, mode, tempo, level));
    return "";
}

std::string add_note(Store &store, const std::string &track_id, int pitch,
                     int duration) {
    Track *track = store.find(track_id);
    if (track == nullptr) {
        return "ERR NOT_FOUND";
    }
    if (track->note_count() >= 128) {
        return "ERR CAPACITY";
    }
    track->notes.push_back(Event(pitch, duration, track->note_count()));
    return "";
}

std::string update_track(Store &store, const std::string &track_id, int field,
                         int value) {
    Track *track = store.find(track_id);
    if (track == nullptr) {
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
        track->clear_harmony();
    } else if (field == 2) {
        if (value < 0 || value > 11) {
            return "ERR ROOT";
        }
        track->root = value;
        track->clear_harmony();
    } else {
        if (value != 0 && value != 1) {
            return "ERR MODE";
        }
        track->mode = value;
        track->clear_harmony();
    }
    return "";
}

std::string delete_track(Store &store, const std::string &track_id) {
    Track *track = store.find(track_id);
    if (track == nullptr) {
        return "ERR NOT_FOUND";
    }
    store.remove(*track);
    return "";
}

HarmonyResult::HarmonyResult() : error(""), count(0), coverage(0), score(0) {}

HarmonyResult harmonize_track(Store &store, const std::string &track_id,
                              int style) {
    HarmonyResult result;
    Track *track = store.find(track_id);
    if (track == nullptr) {
        result.error = "ERR NOT_FOUND";
        return result;
    }
    int note_count = track->note_count();
    if (note_count == 0) {
        result.error = "ERR EMPTY_TRACK";
        return result;
    }
    int amount = (note_count * track->level + 99) / 100;
    int interval = interval_for(track->mode, style);
    std::vector<Event> harmony;
    for (int index = 0; index < amount; ++index) {
        const Event &source = track->notes[static_cast<std::size_t>(index)];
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
        harmony.push_back(Event(pitch, source.duration, index));
    }
    track->harmony = harmony;
    int coverage = (amount * 100) / note_count;
    std::set<int> distinct;
    for (std::size_t index = 0; index < harmony.size(); ++index) {
        distinct.insert(harmony[index].pitch);
    }
    int run = longest_run(track->notes);
    int score = coverage * 6 + track->level * 3 + run * 8 +
                static_cast<int>(distinct.size()) * 2;
    if (score > 1000) {
        score = 1000;
    }
    track->score = score;
    result.count = amount;
    result.coverage = coverage;
    result.score = score;
    return result;
}

std::string normalized_set(int field, int value) {
    if (field == 2) {
        return root_name(value);
    }
    if (field == 3) {
        return mode_name(value);
    }
    return std::to_string(value);
}

}  // namespace app
