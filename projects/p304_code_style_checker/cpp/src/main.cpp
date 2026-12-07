#include "app.hpp"

namespace app {

std::vector<std::string> dispatch(Store &store, History &history, const std::vector<std::string> &tokens) {
    std::string command = tokens[0];
    std::transform(command.begin(), command.end(), command.begin(), [](unsigned char ch) {
        return static_cast<char>(std::toupper(ch));
    });
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (command == "ADD") {
        return {add_file(store, history, args)};
    }
    if (command == "UPDATE") {
        return {update_file(store, history, args)};
    }
    if (command == "DEL") {
        return {delete_file(store, history, args)};
    }
    if (command == "CHECK") {
        if (args.size() != 1) {
            return {"ERR PARSE"};
        }
        if (!valid_id(args[0])) {
            return {"ERR ARG"};
        }
        CodeFile *record = store.get(args[0]);
        if (record == nullptr) {
            return {"ERR NOTFOUND"};
        }
        Evaluation result = evaluate(*record);
        std::ostringstream output;
        output << "CHECK " << args[0] << " " << result.score << " "
               << result.grade << " " << result.issues;
        return {output.str()};
    }
    if (command == "RANK") {
        if (args.size() != 3) {
            return {"ERR PARSE"};
        }
        std::string lang_filter = parse_lang_filter(args[0]);
        int limit = 0;
        int minimum = 0;
        if (lang_filter.empty() || !parse_int(args[1], 0, 1000, limit) ||
            !parse_int(args[2], 0, 100, minimum)) {
            return {"ERR ARG"};
        }
        return rank_lines(store, lang_filter, limit, minimum);
    }
    if (command == "STATS") {
        if (args.size() != 1) {
            return {"ERR PARSE"};
        }
        std::string lang_filter = parse_lang_filter(args[0]);
        if (lang_filter.empty()) {
            return {"ERR ARG"};
        }
        return {statistics(store, lang_filter)};
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return {"ERR PARSE"};
        }
        return {undo_last(store, history)};
    }
    return {"ERR PARSE"};
}

}  // namespace app

int main(void) {
    app::Store store;
    app::History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = app::tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        std::string head = tokens[0];
        std::transform(head.begin(), head.end(), head.begin(), [](unsigned char ch) {
            return static_cast<char>(std::toupper(ch));
        });
        if (head == "QUIT") {
            break;
        }
        try {
            std::vector<std::string> output = app::dispatch(store, history, tokens);
            for (const std::string &row : output) {
                std::cout << row << "\n";
            }
        } catch (...) {
            std::cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}
