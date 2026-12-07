#include "app.hpp"

namespace {

const int MAX_UNDO_STEPS = 1000;

std::vector<std::string> do_list(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return {"ERR ARGS"};
    }
    std::string instrument = lower_copy(args[0]);
    std::string order = lower_copy(args[2]);
    if (instrument != "*" && !valid_instrument(instrument)) {
        return {"ERR INSTRUMENT"};
    }
    int min_bars = 0;
    if (!parse_int_token(args[1], 0, 1000, min_bars)) {
        return {"ERR RANGE"};
    }
    if (order != "id" && order != "beats" && order != "bars") {
        return {"ERR ORDER"};
    }
    std::vector<Track> tracks = filter_tracks(store, instrument, min_bars);
    sort_tracks(tracks, order);
    std::vector<std::string> lines;
    for (const Track &track : tracks) {
        lines.push_back("TRACK " + track.id + " " + track.instrument + " " +
                        std::to_string(track.beats) + " " + std::to_string(track.bars) +
                        " " + std::to_string(track.gain) + " " +
                        std::to_string(track.active));
    }
    lines.push_back("END " + std::to_string(tracks.size()));
    return lines;
}

std::string do_undo(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    int steps = 0;
    if (!parse_int_token(args[0], 1, MAX_UNDO_STEPS, steps)) {
        return "ERR RANGE";
    }
    int applied = undo(history, store, steps);
    return "OK UNDO " + std::to_string(steps) + " " + std::to_string(applied);
}

std::vector<std::string> dispatch(Store &store, History &history,
                                  const std::string &command,
                                  const std::vector<std::string> &args) {
    if (command == "TEMPO") {
        return {do_tempo(store, history, args)};
    }
    if (command == "ADD") {
        return {do_add(store, history, args)};
    }
    if (command == "SET") {
        return {do_set(store, history, args)};
    }
    if (command == "DEL") {
        return {do_del(store, history, args)};
    }
    if (command == "UNDO") {
        return {do_undo(store, history, args)};
    }
    if (command == "LIST") {
        return do_list(store, args);
    }
    if (command == "STATS") {
        if (!args.empty()) {
            return {"ERR ARGS"};
        }
        return {build_stats(store)};
    }
    return {"ERR CMD"};
}

}

int main() {
    Store store = make_store();
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = split_line(line);
        if (tokens.empty()) {
            continue;
        }
        std::string command = upper_copy(tokens[0]);
        if (command == "EOF" || command == "QUIT") {
            break;
        }
        std::vector<std::string> args(tokens.begin() + 1, tokens.end());
        std::vector<std::string> results = dispatch(store, history, command, args);
        for (const std::string &item : results) {
            std::cout << item << "\n";
        }
    }
    return 0;
}
