#include "app.hpp"

#include <cctype>
#include <iostream>

static std::string upper_copy(const std::string &token) {
    std::string result = token;
    for (size_t index = 0; index < result.size(); index += 1) {
        result[index] = static_cast<char>(std::toupper(static_cast<unsigned char>(result[index])));
    }
    return result;
}

static std::vector<std::string> dispatch(Store &store, std::vector<Undo> &history,
                                         const std::vector<std::string> &tokens) {
    std::vector<std::string> output;
    if (tokens.empty()) {
        return output;
    }
    std::string command = upper_copy(tokens[0]);
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (command == "DEF") {
        output.push_back(op_def(store, history, args));
    } else if (command == "PUSH") {
        output.push_back(op_push(store, history, args));
    } else if (command == "VIEW") {
        output.push_back(op_view(store, history, args));
    } else if (command == "DROP") {
        output.push_back(op_drop(store, history, args));
    } else if (command == "SHOW") {
        if (args.size() != 1) {
            output.push_back("ERR SYNTAX");
        } else if (!has_track(store, args[0])) {
            output.push_back("ERR NOT_FOUND");
        } else {
            output = show_lines(*get_track(store, args[0]));
        }
    } else if (command == "TOP") {
        int k = 0;
        if (args.size() != 1) {
            output.push_back("ERR SYNTAX");
        } else if (!parse_int(args[0], k) || !in_range(k, 1, 1000)) {
            output.push_back("ERR RANGE");
        } else {
            std::vector<std::pair<int, const Track *> > rows = top_k(store, k);
            output.push_back("TOP " + std::to_string(rows.size()));
            for (size_t index = 0; index < rows.size(); index += 1) {
                Summary summary = track_summary(*rows[index].second);
                std::string line = std::to_string(rows[index].first);
                line += " " + rows[index].second->id + " " + rows[index].second->title;
                line += " energy=" + std::to_string(summary.energy);
                line += " peak=" + std::to_string(summary.peak);
                line += " rms=" + std::to_string(summary.rms);
                output.push_back(line);
            }
        }
    } else if (command == "STATS") {
        if (args.size() != 0) {
            output.push_back("ERR SYNTAX");
        } else {
            output.push_back(stats_line(store));
        }
    } else if (command == "UNDO") {
        if (args.size() != 0) {
            output.push_back("ERR SYNTAX");
        } else {
            output.push_back(undo(store, history));
        }
    } else {
        output.push_back("ERR UNKNOWN_CMD");
    }
    return output;
}

int main() {
    Store store;
    std::vector<Undo> history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        std::string command = upper_copy(tokens[0]);
        if (command == "QUIT") {
            break;
        }
        std::vector<std::string> output = dispatch(store, history, tokens);
        for (size_t index = 0; index < output.size(); index += 1) {
            std::cout << output[index] << "\n";
        }
    }
    return 0;
}
