#include "app.hpp"

#include <iostream>

struct Engine {
    Store store;
    History history;

    int read_field(const Track &track, const std::string &field) {
        if (field == "bpm") {
            return track.bpm;
        }
        if (field == "pitch") {
            return track.pitch;
        }
        if (field == "gain") {
            return track.gain;
        }
        return track.dur;
    }

    void write_field(Track &track, const std::string &field, int value) {
        if (field == "bpm") {
            track.bpm = value;
        } else if (field == "pitch") {
            track.pitch = value;
        } else if (field == "gain") {
            track.gain = value;
        } else {
            track.dur = value;
        }
    }

    std::vector<std::string> do_load(const std::vector<std::string> &args) {
        Track track;
        std::string err = load_track(store, args, track);
        if (!err.empty()) {
            return std::vector<std::string>(1, err);
        }
        history.record_add(track);
        std::vector<std::string> lines;
        lines.push_back("OK LOAD " + track.id + " " + std::to_string(score_of(track)));
        return lines;
    }

    std::vector<std::string> do_set(const std::vector<std::string> &args) {
        std::string id;
        std::string field;
        int value = 0;
        std::string err = set_track(store, args, id, field, value);
        if (!err.empty()) {
            return std::vector<std::string>(1, err);
        }
        Track *track = store.find(id);
        if (track == nullptr) {
            return std::vector<std::string>(1, "ERR UNKNOWN");
        }
        int old_value = read_field(*track, field);
        history.record_set(*track, field, old_value);
        write_field(*track, field, value);
        std::vector<std::string> lines;
        lines.push_back("OK SET " + id + " " + field + " " + std::to_string(value));
        return lines;
    }

    std::vector<std::string> do_del(const std::vector<std::string> &args) {
        Track track;
        std::string err = delete_track(store, args, track);
        if (!err.empty()) {
            return std::vector<std::string>(1, err);
        }
        Track removed;
        if (store.remove(track.id, removed)) {
            history.record_remove(removed);
        }
        std::vector<std::string> lines;
        lines.push_back("OK DEL " + track.id);
        return lines;
    }

    std::vector<std::string> do_blend(const std::vector<std::string> &args) {
        Track track;
        std::string err = blend_tracks(store, args, track);
        if (!err.empty()) {
            return std::vector<std::string>(1, err);
        }
        if (!store.put(track)) {
            return std::vector<std::string>(1, "ERR LIMIT");
        }
        history.record_add(track);
        std::vector<std::string> lines;
        lines.push_back("OK BLEND " + track.id + " " + std::to_string(track.bpm) +
                        " " + std::to_string(track.gain) + " " +
                        std::to_string(track.dur));
        return lines;
    }

    std::vector<std::string> do_list(const std::vector<std::string> &args) {
        int lo = 0;
        int hi = 0;
        std::string err = parse_range(args, lo, hi);
        if (!err.empty()) {
            return std::vector<std::string>(1, err);
        }
        return render_list(scan(store, lo, hi));
    }

    std::vector<std::string> do_rank(const std::vector<std::string> &args) {
        int k = 0;
        if (!parse_k(args, k)) {
            return std::vector<std::string>(1, "ERR ARG");
        }
        return render_rank(top_k(store, k));
    }

    std::vector<std::string> do_stats(const std::vector<std::string> &args) {
        if (!args.empty()) {
            return std::vector<std::string>(1, "ERR SYNTAX");
        }
        return std::vector<std::string>(1, stats_line(store));
    }

    std::vector<std::string> do_undo(const std::vector<std::string> &args) {
        int steps = 0;
        if (!parse_steps(args, steps)) {
            return std::vector<std::string>(1, "ERR ARG");
        }
        int done = 0;
        std::string err = undo(store, history, steps, done);
        if (!err.empty()) {
            return std::vector<std::string>(1, err);
        }
        return std::vector<std::string>(1, "OK UNDO " + std::to_string(done));
    }

    std::vector<std::string> dispatch(const std::vector<std::string> &tokens) {
        std::string command = tokens[0];
        std::vector<std::string> args(tokens.begin() + 1, tokens.end());
        if (command == "LOAD") {
            return do_load(args);
        }
        if (command == "SET") {
            return do_set(args);
        }
        if (command == "DEL") {
            return do_del(args);
        }
        if (command == "BLEND") {
            return do_blend(args);
        }
        if (command == "LIST") {
            return do_list(args);
        }
        if (command == "RANK") {
            return do_rank(args);
        }
        if (command == "STATS") {
            return do_stats(args);
        }
        if (command == "UNDO") {
            return do_undo(args);
        }
        return std::vector<std::string>(1, "ERR SYNTAX");
    }

    void run() {
        std::string line;
        while (std::getline(std::cin, line)) {
            std::vector<std::string> tokens = split_tokens(line);
            if (tokens.empty()) {
                continue;
            }
            if (tokens[0] == "QUIT") {
                break;
            }
            std::vector<std::string> produced = dispatch(tokens);
            for (std::size_t i = 0; i < produced.size(); i += 1) {
                std::cout << produced[i] << "\n";
            }
        }
    }
};

int main() {
    Engine engine;
    engine.run();
    return 0;
}
