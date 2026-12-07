#include "app.hpp"

#include <iostream>

std::vector<std::string> dispatch(const std::vector<std::string> &tokens,
                                  Store &store, History &history) {
    std::vector<std::string> output;
    std::string command = command_of(tokens);
    if (command == "ADD") {
        if (!arity(tokens, 5)) {
            output.push_back("ERR SYNTAX");
            return output;
        }
        int duration = 0;
        int quality = 0;
        int cuts = 0;
        bool duration_ok = parse_int(tokens[2], 1000, 86400000, duration);
        bool quality_ok = parse_int(tokens[3], 0, 100, quality);
        bool cuts_ok = parse_int(tokens[4], 0, 1000, cuts);
        if (!valid_id(tokens[1]) || !duration_ok || !quality_ok || !cuts_ok) {
            output.push_back("ERR ARG");
            return output;
        }
        output.push_back(add_clip(store, history, tokens[1], duration, quality, cuts));
        return output;
    }
    if (command == "EDIT") {
        if (!arity(tokens, 5)) {
            output.push_back("ERR SYNTAX");
            return output;
        }
        Item *clip = tokens.size() > 1 ? store_find(store, tokens[1]) : NULL;
        int cut_ms = 0;
        int transition = 0;
        int boost = 0;
        bool cut_ok = parse_int(tokens[2], 0, 86400000, cut_ms);
        bool transition_ok = parse_int(tokens[3], 0, 2000, transition);
        bool boost_ok = parse_int(tokens[4], 0, 100, boost);
        if (!valid_id(tokens[1]) || !cut_ok || !transition_ok || !boost_ok) {
            output.push_back("ERR ARG");
            return output;
        }
        if (clip != NULL && cut_ms > clip->duration_ms - 1000) {
            output.push_back("ERR ARG");
            return output;
        }
        output.push_back(edit_clip(store, history, tokens[1], cut_ms, transition, boost));
        return output;
    }
    if (command == "DEL") {
        if (!arity(tokens, 2)) {
            output.push_back("ERR SYNTAX");
            return output;
        }
        if (!valid_id(tokens[1])) {
            output.push_back("ERR ARG");
            return output;
        }
        output.push_back(delete_clip(store, history, tokens[1]));
        return output;
    }
    if (command == "UNDO") {
        if (!arity(tokens, 1)) {
            output.push_back("ERR SYNTAX");
            return output;
        }
        output.push_back(undo_clip(store, history));
        return output;
    }
    if (command == "LIST") {
        if (!arity(tokens, 2)) {
            output.push_back("ERR SYNTAX");
            return output;
        }
        int threshold = 0;
        if (!parse_int(tokens[1], 0, 10000, threshold)) {
            output.push_back("ERR ARG");
            return output;
        }
        return format_listing(list_clips(store, threshold));
    }
    if (command == "RANK") {
        if (!arity(tokens, 2)) {
            output.push_back("ERR SYNTAX");
            return output;
        }
        int wanted = 0;
        if (!parse_int(tokens[1], 1, 2048, wanted)) {
            output.push_back("ERR ARG");
            return output;
        }
        std::vector<Item> clips = ranked_clips(store, wanted);
        output.push_back("RANK " + std::to_string(clips.size()));
        for (std::size_t i = 0; i < clips.size(); i += 1) {
            output.push_back(std::to_string(i + 1) + " " + clips[i].id + " " +
                             std::to_string(score_of(clips[i])));
        }
        return output;
    }
    if (command == "STATS") {
        if (!arity(tokens, 1)) {
            output.push_back("ERR SYNTAX");
            return output;
        }
        output.push_back(format_stats(build_stats(store)));
        return output;
    }
    output.push_back("ERR SYNTAX");
    return output;
}

int run() {
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = split_line(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT" && tokens.size() == 1) {
            break;
        }
        std::vector<std::string> output = dispatch(tokens, store, history);
        for (std::size_t i = 0; i < output.size(); i += 1) {
            std::cout << output[i] << "\n";
        }
    }
    return 0;
}

int main(void) {
    return run();
}
