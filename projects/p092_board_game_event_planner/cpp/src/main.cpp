#include "app.hpp"

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

namespace {

std::string upper_word(const std::string &word) {
    std::string upper = word;
    for (std::size_t i = 0; i < upper.size(); ++i) {
        if (upper[i] >= 'a' && upper[i] <= 'z') {
            upper[i] = static_cast<char>(upper[i] - 'a' + 'A');
        }
    }
    return upper;
}

bool is_event_word(const std::string &word) {
    return word == "EVENT" || word == "PLAYER" || word == "GAME" ||
           word == "JOIN" || word == "LEAVE" || word == "ASSIGN";
}

int run_mutation(State &state, History &hist, const std::string &word,
                 const std::vector<std::string> &tokens) {
    State saved = snapshot_state(state);
    Outcome out;
    if (word == "EVENT") {
        out = cmd_event(state, tokens);
    } else if (word == "PLAYER") {
        out = cmd_player(state, tokens);
    } else if (word == "GAME") {
        out = cmd_game(state, tokens);
    } else if (word == "JOIN") {
        out = cmd_join(state, tokens);
    } else if (word == "LEAVE") {
        out = cmd_leave(state, tokens);
    } else {
        out = cmd_assign(state, tokens);
    }
    if (out.ok) {
        history_record(hist, word, saved);
    }
    for (std::size_t i = 0; i < out.lines.size(); ++i) {
        std::cout << out.lines[i] << "\n";
    }
    return out.ok ? 1 : 0;
}

}  // namespace

int main() {
    State state = init_state();
    History hist;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        std::string word = upper_word(tokens[0]);
        if (word == "QUIT") {
            break;
        }
        if (word == "STATS") {
            if (!arity(tokens, 1)) {
                std::cout << "ERR BAD_ARGS\n";
                continue;
            }
            Outcome out = cmd_stats(state, hist);
            for (std::size_t i = 0; i < out.lines.size(); ++i) {
                std::cout << out.lines[i] << "\n";
            }
            continue;
        }
        if (word == "UNDO") {
            if (!arity(tokens, 1)) {
                std::cout << "ERR BAD_ARGS\n";
                continue;
            }
            std::vector<std::string> lines;
            history_undo(hist, state, lines);
            for (std::size_t i = 0; i < lines.size(); ++i) {
                std::cout << lines[i] << "\n";
            }
            continue;
        }
        if (word == "QUERY") {
            Outcome out = cmd_query(state, tokens);
            for (std::size_t i = 0; i < out.lines.size(); ++i) {
                std::cout << out.lines[i] << "\n";
            }
            continue;
        }
        if (word == "RECOMMEND") {
            Outcome out = cmd_recommend(state, tokens);
            for (std::size_t i = 0; i < out.lines.size(); ++i) {
                std::cout << out.lines[i] << "\n";
            }
            continue;
        }
        if (is_event_word(word)) {
            run_mutation(state, hist, word, tokens);
            continue;
        }
        std::cout << "ERR UNKNOWN_CMD\n";
    }
    return 0;
}
