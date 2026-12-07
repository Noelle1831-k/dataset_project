#include "app.hpp"

static const int FADE_MAX = 600000;

std::string load_track(Store &store, const std::vector<std::string> &args, Track &out) {
    if (args.size() != 5) {
        return "ERR SYNTAX";
    }
    if (!valid_id(args[0])) {
        return "ERR ARG";
    }
    int numbers[4];
    const std::string fields[4] = {"bpm", "pitch", "gain", "dur"};
    for (int i = 0; i < 4; i += 1) {
        if (!parse_int(args[static_cast<std::size_t>(i + 1)], numbers[i])) {
            return "ERR RANGE";
        }
        int low = 0;
        int high = 0;
        field_bounds(fields[i], low, high);
        if (!in_range(numbers[i], low, high)) {
            return "ERR RANGE";
        }
    }
    if (store.has(args[0])) {
        return "ERR DUP";
    }
    if (store.size() >= store.capacity) {
        return "ERR LIMIT";
    }
    out.id = args[0];
    out.bpm = numbers[0];
    out.pitch = numbers[1];
    out.gain = numbers[2];
    out.dur = numbers[3];
    store.put(out);
    return "";
}

std::string set_track(Store &store, const std::vector<std::string> &args,
                      std::string &id, std::string &field, int &value) {
    if (args.size() != 3) {
        return "ERR SYNTAX";
    }
    if (!valid_id(args[0])) {
        return "ERR ARG";
    }
    if (!valid_field(args[1])) {
        return "ERR ARG";
    }
    int low = 0;
    int high = 0;
    field_bounds(args[1], low, high);
    if (!parse_int(args[2], value)) {
        return "ERR RANGE";
    }
    if (!in_range(value, low, high)) {
        return "ERR RANGE";
    }
    if (!store.has(args[0])) {
        return "ERR UNKNOWN";
    }
    id = args[0];
    field = args[1];
    return "";
}

std::string delete_track(Store &store, const std::vector<std::string> &args, Track &out) {
    if (args.size() != 1) {
        return "ERR SYNTAX";
    }
    if (!valid_id(args[0])) {
        return "ERR ARG";
    }
    const Track *track = store.get(args[0]);
    if (track == nullptr) {
        return "ERR UNKNOWN";
    }
    out = *track;
    return "";
}

std::string blend_tracks(Store &store, const std::vector<std::string> &args, Track &out) {
    if (args.size() != 4) {
        return "ERR SYNTAX";
    }
    if (!valid_id(args[0]) || !valid_id(args[1]) || !valid_id(args[2])) {
        return "ERR ARG";
    }
    if (store.has(args[0])) {
        return "ERR DUP";
    }
    const Track *left = store.get(args[1]);
    const Track *right = store.get(args[2]);
    if (left == nullptr || right == nullptr) {
        return "ERR UNKNOWN";
    }
    int fade = 0;
    if (!parse_int(args[3], fade)) {
        return "ERR ARG";
    }
    if (fade < 0 || fade > FADE_MAX) {
        return "ERR RANGE";
    }
    long long span = static_cast<long long>(left->dur) + right->dur;
    long long weighted_bpm = static_cast<long long>(left->bpm) * left->dur +
                             static_cast<long long>(right->bpm) * right->dur;
    long long weighted_gain = static_cast<long long>(left->gain) * left->dur +
                              static_cast<long long>(right->gain) * right->dur;
    int bpm = static_cast<int>(weighted_bpm / span);
    int gain = static_cast<int>(weighted_gain / span);
    int dur = left->dur + right->dur - fade;
    if (dur < 100) {
        dur = 100;
    }
    if (store.size() >= store.capacity) {
        return "ERR LIMIT";
    }
    out.id = args[0];
    out.bpm = bpm;
    out.pitch = left->pitch;
    out.gain = gain;
    out.dur = dur;
    return "";
}
