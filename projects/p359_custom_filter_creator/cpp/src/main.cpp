#include "app.hpp"

std::string stats_report(const State &state) {
    long long images = static_cast<long long>(state.images.size());
    long long filters = static_cast<long long>(state.filters.size());
    long long pixels = 0;
    for (std::size_t index = 0; index < state.images.size(); index += 1) {
        pixels += static_cast<long long>(state.images[index].w) *
                  state.images[index].h;
    }
    long long avg_mean = 0;
    if (images > 0) {
        avg_mean = sum_of_means(state) / images;
    }
    return "OK STATS " + std::to_string(images) + " " +
           std::to_string(filters) + " " + std::to_string(pixels) + " " +
           std::to_string(state.applies) + " " + std::to_string(state.undos) +
           " " + std::to_string(avg_mean);
}

std::string dispatch(State &state, const std::vector<std::string> &tokens) {
    const std::string &command = tokens[0];
    if (command == "IMAGE") {
        return handle_image(state, tokens);
    }
    if (command == "FILTER") {
        return handle_filter(state, tokens);
    }
    if (command == "APPLY") {
        return handle_apply(state, tokens);
    }
    if (command == "PREVIEW") {
        return handle_preview(state, tokens);
    }
    if (command == "QUERY") {
        return handle_query(state, tokens);
    }
    if (command == "HIST") {
        return handle_hist(state, tokens);
    }
    if (command == "RANK") {
        return handle_rank(state, tokens);
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            return "ERR SYNTAX";
        }
        HistoryEntry entry;
        if (!undo_last(state, entry)) {
            return "ERR EMPTY_HISTORY";
        }
        return "OK UNDO " + entry.kind + " " + entry.id;
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            return "ERR SYNTAX";
        }
        return stats_report(state);
    }
    return "ERR UNKNOWN_CMD";
}

int main(void) {
    std::ios::sync_with_stdio(false);
    State state;
    init_state(state);
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = split_tokens(line);
        if (tokens.empty()) {
            continue;
        }
        if (is_quit(tokens)) {
            break;
        }
        std::string output = dispatch(state, tokens);
        std::cout << output << "\n";
    }
    return 0;
}
