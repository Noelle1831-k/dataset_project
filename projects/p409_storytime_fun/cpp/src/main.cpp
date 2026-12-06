#include "app.hpp"

namespace {
const std::string QUIT_SIGNAL = "\x01QUIT";

std::string upper_token(const std::string &token) {
    std::string result = token;
    for (size_t i = 0; i < result.size(); ++i) {
        char ch = result[i];
        if (ch >= 'a' && ch <= 'z') {
            result[i] = static_cast<char>(ch - 32);
        }
    }
    return result;
}
}

std::string dispatch(State &state, History &history, const std::vector<std::string> &tokens) {
    std::string cmd = upper_token(tokens[0]);
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (cmd == "CREATE") {
        return cmd_create(state, history, args);
    }
    if (cmd == "ADD") {
        return cmd_add(state, history, args);
    }
    if (cmd == "EDIT") {
        return cmd_edit(state, history, args);
    }
    if (cmd == "QUIZ") {
        return cmd_quiz(state, history, args);
    }
    if (cmd == "REMOVE") {
        return cmd_remove(state, history, args);
    }
    if (cmd == "UNDO") {
        if (history_empty(history)) {
            return "ERR EMPTY";
        }
        long long depth = undo_history(history, state);
        if (depth < 0) {
            return "ERR EMPTY";
        }
        return "UNDO " + std::to_string(depth);
    }
    if (cmd == "PLAY") {
        if (args.size() != 1 || !valid_id(args[0])) {
            return "ERR ARG";
        }
        Story *story = get_story(state, args[0]);
        if (story == NULL) {
            return "ERR NOENT";
        }
        return "PLAY " + story->id + " " + std::to_string(readiness(*story)) + " " +
            std::to_string(total_words(*story)) + " " + std::to_string(scene_count(*story)) + " " +
            std::to_string(quiz_points(*story));
    }
    if (cmd == "RANK") {
        if (args.size() != 1) {
            return "ERR ARG";
        }
        long long limit = 0;
        if (!parse_int(args[0], 1, 10, limit)) {
            return "ERR ARG";
        }
        std::vector<RankRow> rows = rank_stories(state, limit);
        std::string output = "RANK " + std::to_string(static_cast<long long>(rows.size()));
        for (size_t i = 0; i < rows.size(); ++i) {
            output += "\nR " + rows[i].id + " " + std::to_string(rows[i].score) + " " + std::to_string(rows[i].words);
        }
        return output + "\nEND";
    }
    if (cmd == "STATS") {
        if (args.size() != 1 || !valid_id(args[0])) {
            return "ERR ARG";
        }
        Story *story = get_story(state, args[0]);
        if (story == NULL) {
            return "ERR NOENT";
        }
        return stats_line(*story);
    }
    if (cmd == "FIND") {
        if (args.size() != 2 || !valid_theme(args[0])) {
            return "ERR ARG";
        }
        long long floor = 0;
        if (!parse_int(args[1], 0, MAX_WORDS, floor)) {
            return "ERR ARG";
        }
        std::vector<FindRow> matches = find_scenes(state, args[0], floor);
        std::string output = "FIND " + std::to_string(static_cast<long long>(matches.size()));
        for (size_t i = 0; i < matches.size(); ++i) {
            output += "\nF " + matches[i].story + " " + matches[i].scene + " " + std::to_string(matches[i].words);
        }
        return output + "\nEND";
    }
    if (cmd == "QUIT") {
        return QUIT_SIGNAL;
    }
    return "ERR CMD";
}

int main(void) {
    State state = init_state();
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        std::string output = dispatch(state, history, tokens);
        if (output == QUIT_SIGNAL) {
            break;
        }
        std::cout << output << "\n";
    }
    return 0;
}
