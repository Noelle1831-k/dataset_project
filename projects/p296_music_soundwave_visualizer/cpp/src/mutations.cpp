#include "app.hpp"

std::string op_def(Store &store, std::vector<Undo> &history,
                   const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR SYNTAX";
    }
    if (!valid_id(args[0]) || !valid_title(args[1]) || !valid_style(args[3])) {
        return "ERR ARG";
    }
    int rate = 0;
    if (!parse_int(args[2], rate) || !in_range(rate, 8000, 192000)) {
        return "ERR ARG";
    }
    if (has_track(store, args[0])) {
        return "ERR DUPLICATE";
    }
    Track track = make_track(args[0], args[1], rate, args[3]);
    if (!add_track(store, track)) {
        return "ERR FULL";
    }
    record_def(history, args[0]);
    return "OK DEF " + args[0];
}

std::string op_push(Store &store, std::vector<Undo> &history,
                    const std::vector<std::string> &args) {
    if (args.size() < 2 || args.size() > static_cast<size_t>(MAX_PUSH + 1)) {
        return "ERR SYNTAX";
    }
    std::vector<int> values;
    for (size_t index = 1; index < args.size(); index += 1) {
        int value = 0;
        if (!parse_int(args[index], value)) {
            return "ERR ARG";
        }
        values.push_back(value);
    }
    for (size_t index = 0; index < values.size(); index += 1) {
        if (!amplitude_ok(values[index])) {
            return "ERR RANGE";
        }
    }
    Track *track = get_track(store, args[0]);
    if (track == NULL) {
        return "ERR NOT_FOUND";
    }
    if (static_cast<int>(track->samples.size()) + static_cast<int>(values.size()) > MAX_SAMPLES) {
        return "ERR FULL";
    }
    int prev = static_cast<int>(track->samples.size());
    for (size_t index = 0; index < values.size(); index += 1) {
        track->samples.push_back(values[index]);
    }
    record_push(history, args[0], prev);
    return "OK PUSH " + args[0] + " " + std::to_string(values.size()) + " " +
           std::to_string(track->samples.size());
}

std::string op_view(Store &store, std::vector<Undo> &history,
                    const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR SYNTAX";
    }
    int zoom = 0;
    int pan = 0;
    int rot = 0;
    if (!parse_int(args[1], zoom) || !parse_int(args[2], pan) ||
        !parse_int(args[3], rot)) {
        return "ERR RANGE";
    }
    if (!in_range(zoom, 100, 1600) || !in_range(pan, 0, 100000) ||
        !in_range(rot, -180, 180)) {
        return "ERR RANGE";
    }
    Track *track = get_track(store, args[0]);
    if (track == NULL) {
        return "ERR NOT_FOUND";
    }
    record_view(history, args[0], track->zoom, track->pan, track->rot);
    track->zoom = zoom;
    track->pan = pan;
    track->rot = rot;
    return "OK VIEW " + args[0] + " " + std::to_string(zoom) + " " +
           std::to_string(pan) + " " + std::to_string(rot);
}

std::string op_drop(Store &store, std::vector<Undo> &history,
                    const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR SYNTAX";
    }
    Track *track = get_track(store, args[0]);
    if (track == NULL) {
        return "ERR NOT_FOUND";
    }
    record_drop(history, *track);
    drop_track(store, args[0]);
    return "OK DROP " + args[0];
}
