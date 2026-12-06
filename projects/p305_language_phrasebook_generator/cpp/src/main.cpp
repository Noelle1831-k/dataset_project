#include "app.hpp"

Lines dispatch(Store &store, Journal &journal, const Lines &tokens) {
    Lines out;
    const std::string &verb = tokens[0];
    Lines args(tokens.begin() + 1, tokens.end());
    if (verb == "ADD") {
        return doAdd(store, journal, args);
    }
    if (verb == "UPD") {
        return doUpd(store, journal, args);
    }
    if (verb == "DEL") {
        return doDel(store, journal, args);
    }
    if (verb == "QUIZ") {
        return doQuiz(store, journal, args);
    }
    if (verb == "LIST") {
        return doList(store, args);
    }
    if (verb == "RANK") {
        return doRank(store, args);
    }
    if (verb == "PLAN") {
        return doPlan(store, args);
    }
    if (verb == "STATS") {
        return doStats(store, args);
    }
    if (verb == "UNDO") {
        if (!args.empty()) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        return undoCommand(store, journal);
    }
    out.push_back("ERR CMD");
    return out;
}

int run(const Lines &lines) {
    Store store;
    Journal journal;
    for (std::size_t i = 0; i < lines.size(); i += 1) {
        Lines tokens = tokenize(lines[i]);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        Lines rows = dispatch(store, journal, tokens);
        for (std::size_t j = 0; j < rows.size(); j += 1) {
            std::cout << rows[j] << "\n";
        }
    }
    return 0;
}

int main(void) {
    Lines lines;
    std::string line;
    while (std::getline(std::cin, line)) {
        lines.push_back(line);
    }
    return run(lines);
}
