#include "app.hpp"

std::string do_add(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR ARGS";
    }
    const std::string &track_id = args[0];
    const std::string &instrument = args[1];
    const std::string &pattern_token = args[2];
    if (!valid_id(track_id)) {
        return "ERR ID";
    }
    if (store_has(store, track_id)) {
        return "ERR EXISTS";
    }
    if (store_is_full(store)) {
        return "ERR FULL";
    }
    if (!valid_instrument(instrument)) {
        return "ERR INSTRUMENT";
    }
    int beats = 0;
    if (!parse_pattern(pattern_token, beats)) {
        return "ERR PATTERN";
    }
    Track track;
    track.id = track_id;
    track.instrument = lower_copy(instrument);
    track.pattern = pattern_token;
    track.beats = beats;
    track.bars = (beats + 3) / 4;
    store_put(store, track);
    push_remove(history, track_id);
    return "OK ADD " + track_id + " " + std::to_string(beats) + " " + std::to_string(track.bars);
}

std::string do_set(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR ARGS";
    }
    const std::string &track_id = args[0];
    std::string field = lower_copy(args[1]);
    const std::string &value = args[2];
    Track *pointer = store_get(store, track_id);
    if (pointer == nullptr) {
        return "ERR NOID";
    }
    Track old = *pointer;
    if (field == "gain") {
        int gain = 0;
        if (!parse_int_token(value, 0, 100, gain)) {
            return "ERR VALUE";
        }
        pointer->gain = gain;
    } else if (field == "active") {
        int active = 0;
        if (!parse_active(value, active)) {
            return "ERR VALUE";
        }
        pointer->active = active;
    } else if (field == "instrument") {
        if (!valid_instrument(value)) {
            return "ERR VALUE";
        }
        pointer->instrument = lower_copy(value);
    } else if (field == "pattern") {
        int beats = 0;
        if (!parse_pattern(value, beats)) {
            return "ERR VALUE";
        }
        pointer->pattern = value;
        pointer->beats = beats;
        pointer->bars = (beats + 3) / 4;
    } else {
        return "ERR FIELD";
    }
    push_restore(history, old);
    return "OK SET " + track_id + " " + field;
}

std::string do_del(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    const std::string &track_id = args[0];
    Track *pointer = store_get(store, track_id);
    if (pointer == nullptr) {
        return "ERR NOID";
    }
    Track snapshot = *pointer;
    store_remove(store, track_id);
    push_restore(history, snapshot);
    return "OK DEL " + track_id;
}

std::string do_tempo(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    int bpm = 0;
    if (!parse_int_token(args[0], 40, 300, bpm)) {
        return "ERR RANGE";
    }
    int old = store.tempo;
    store.tempo = bpm;
    push_tempo(history, old);
    return "OK TEMPO " + std::to_string(bpm);
}
