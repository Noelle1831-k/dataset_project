#include "app.hpp"

#include <algorithm>
#include <cctype>

static std::string trim(const std::string &line) {
    std::size_t start = 0;
    while (start < line.size() &&
           std::isspace(static_cast<unsigned char>(line[start]))) {
        ++start;
    }
    std::size_t end = line.size();
    while (end > start &&
           std::isspace(static_cast<unsigned char>(line[end - 1]))) {
        --end;
    }
    return line.substr(start, end - start);
}

static std::string dispatch(Store &store, History &history,
                            const std::string &command,
                            const std::vector<std::string> &tokens) {
    if (command == "ADD") {
        std::string error = apply_add(store, history, tokens);
        if (!error.empty()) {
            return "ERR " + error;
        }
        Frame *frame = store.find(tokens[1]);
        if (frame == nullptr) {
            return "ERR NO_ID";
        }
        std::string line = "OK ADD " + frame->fid;
        line += " " + std::to_string(frame->x);
        line += " " + std::to_string(frame->y);
        line += " " + std::to_string(frame->w);
        line += " " + std::to_string(frame->h);
        line += " " + std::to_string(frame->lum);
        return line;
    }
    if (command == "MOVE") {
        std::string error = apply_move(store, history, tokens);
        if (!error.empty()) {
            return "ERR " + error;
        }
        Frame *frame = store.find(tokens[1]);
        if (frame == nullptr) {
            return "ERR NO_ID";
        }
        return "OK MOVE " + frame->fid + " " + std::to_string(frame->x) +
               " " + std::to_string(frame->y);
    }
    if (command == "EXPOSE") {
        std::string error = apply_expose(store, history, tokens);
        if (!error.empty()) {
            return "ERR " + error;
        }
        Frame *frame = store.find(tokens[1]);
        if (frame == nullptr) {
            return "ERR NO_ID";
        }
        return "OK EXPOSE " + frame->fid + " " + std::to_string(frame->lum);
    }
    if (command == "ALIGN") {
        if (!count_args(tokens, 2)) {
            return "ERR SYNTAX";
        }
        int tolerance = 0;
        if (!parse_bounded(tokens[1], 0, COORD_LIMIT, tolerance)) {
            return "ERR ARG";
        }
        AlignResult result = align_frames(store, history, tolerance);
        return "OK ALIGN " + std::to_string(result.shifted) + " " +
               std::to_string(result.total_shift) + " " +
               std::to_string(result.seams) + " " +
               std::to_string(result.span);
    }
    if (command == "QUERY") {
        Region region;
        std::string error;
        if (!parse_region(tokens, region, error)) {
            return "ERR " + error;
        }
        return ids_line("OK QUERY", range_scan(store, region));
    }
    if (command == "RANK") {
        if (!count_args(tokens, 2)) {
            return "ERR SYNTAX";
        }
        int limit = 0;
        if (!parse_bounded(tokens[1], 1, CAPACITY, limit)) {
            return "ERR ARG";
        }
        return ids_line("OK RANK", rank_ids(store, limit));
    }
    if (command == "STATS") {
        if (!count_args(tokens, 1)) {
            return "ERR SYNTAX";
        }
        return stats_line(compute_stats(store));
    }
    if (command == "UNDO") {
        if (!count_args(tokens, 1)) {
            return "ERR SYNTAX";
        }
        int replayed = history.undo(store);
        if (replayed < 0) {
            return "ERR EMPTY_HISTORY";
        }
        return "OK UNDO " + std::to_string(replayed);
    }
    return "ERR CMD";
}

int main() {
    Store store;
    History history;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        std::string line = trim(raw);
        if (line.empty()) {
            continue;
        }
        std::vector<std::string> tokens = split_tokens(line);
        if (tokens.empty()) {
            continue;
        }
        std::string command = tokens[0];
        std::transform(command.begin(), command.end(), command.begin(),
                       [](unsigned char character) {
                           return static_cast<char>(std::toupper(character));
                       });
        if (command == "QUIT") {
            break;
        }
        std::cout << dispatch(store, history, command, tokens) << "\n";
    }
    return 0;
}
