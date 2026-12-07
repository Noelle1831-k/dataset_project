#include "app.hpp"

std::string dispatch(Store &store, const std::vector<std::string> &tokens) {
    std::string command;
    if (!tokens.empty()) {
        command = clean_line(tokens[0]);
    }
    for (std::size_t index = 0; index < command.size(); index += 1) {
        if (command[index] >= 'a' && command[index] <= 'z') {
            command[index] = static_cast<char>(command[index] - 'a' + 'A');
        }
    }
    if (command == "QUIT") {
        return tokens.size() == 1 ? "" : "ERR ARGS";
    }
    if (command == "PAL") {
        if (tokens.size() != 3) {
            return "ERR ARGS";
        }
        return palette_create(store, tokens[1], tokens[2]);
    }
    if (command == "ADD") {
        if (tokens.size() != 3) {
            return "ERR ARGS";
        }
        return swatch_add(store, tokens[1], tokens[2]);
    }
    if (command == "ADJUST") {
        if (tokens.size() != 6) {
            return "ERR ARGS";
        }
        return swatch_adjust(store, tokens[1], tokens[2], tokens[3], tokens[4], tokens[5]);
    }
    if (command == "MIX") {
        if (tokens.size() != 5) {
            return "ERR ARGS";
        }
        return swatch_mix(store, tokens[1], tokens[2], tokens[3], tokens[4]);
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            return "ERR ARGS";
        }
        if (!history_restore(store)) {
            return "ERR EMPTY";
        }
        long total = 0;
        for (std::size_t index = 0; index < store.palettes.size(); index += 1) {
            total += static_cast<long>(store.palettes[index].colors.size());
        }
        return "OK UNDO " + std::to_string(total);
    }
    if (command == "RANK") {
        if (tokens.size() != 3 && tokens.size() != 5) {
            return "ERR ARGS";
        }
        Palette *palette = find_palette(store, tokens[1]);
        if (palette == nullptr) {
            return "ERR NOTFOUND";
        }
        long count = 0;
        if (!parse_int(tokens[2], count)) {
            return "ERR SYNTAX";
        }
        if (!in_range(count, 0, 64)) {
            return "ERR RANGE";
        }
        int low = 0;
        int high = 255;
        if (tokens.size() == 5) {
            long low_value = 0;
            long high_value = 0;
            if (!parse_int(tokens[3], low_value) || !parse_int(tokens[4], high_value)) {
                return "ERR SYNTAX";
            }
            if (!in_range(low_value, 0, 255) || !in_range(high_value, 0, 255)) {
                return "ERR RANGE";
            }
            if (low_value > high_value) {
                return "ERR RANGE";
            }
            low = static_cast<int>(low_value);
            high = static_cast<int>(high_value);
        }
        return rank_text(*palette, static_cast<int>(count), low, high);
    }
    if (command == "STATS") {
        if (tokens.size() != 2) {
            return "ERR ARGS";
        }
        Palette *palette = find_palette(store, tokens[1]);
        if (palette == nullptr) {
            return "ERR NOTFOUND";
        }
        return stats_text(*palette);
    }
    return "ERR UNKNOWN";
}

int main() {
    Store store;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        std::string line = clean_line(raw);
        if (line.empty()) {
            continue;
        }
        std::vector<std::string> tokens = split_tokens(line);
        std::string output = dispatch(store, tokens);
        if (output.empty()) {
            break;
        }
        std::cout << output << "\n";
    }
    return 0;
}
