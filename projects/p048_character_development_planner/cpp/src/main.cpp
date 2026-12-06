#include "app.hpp"

#include <cctype>
#include <iostream>
#include <string>
#include <vector>

static std::string upper_word(const std::string &word) {
    std::string result = word;
    for (char &ch : result) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}

static std::string dispatch(PlannerState &state, History &history,
                            const std::string &verb,
                            const std::vector<std::string> &args) {
    if (verb == "INIT") {
        return cmd_init(state, history, args);
    }
    if (verb == "ADD") {
        return cmd_add(state, history, args);
    }
    if (verb == "PLAN") {
        return cmd_plan(state, history, args);
    }
    if (verb == "UNDO") {
        if (!args.empty()) {
            return "ERR ARGS";
        }
        std::string label = history.undo(state);
        if (label.empty()) {
            return "ERR EMPTY";
        }
        return "OK UNDO " + label;
    }
    if (verb == "LIST") {
        return cmd_list(state, args);
    }
    if (verb == "TOP") {
        return cmd_top(state, args);
    }
    if (verb == "STATS") {
        return cmd_stats(state, args);
    }
    return "ERR CMD";
}

static int run() {
    PlannerState state;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> words = split_words(line);
        if (words.empty()) {
            continue;
        }
        std::string verb = upper_word(words[0]);
        if (verb == "QUIT") {
            break;
        }
        std::vector<std::string> args(words.begin() + 1, words.end());
        std::string result = dispatch(state, history, verb, args);
        if (!result.empty()) {
            std::cout << result << "\n";
        }
    }
    return 0;
}

int main() {
    return run();
}
