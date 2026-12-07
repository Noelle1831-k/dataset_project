#include "app.hpp"

#include <iostream>

static void emit(const std::string &line) {
    std::cout << line << "\n";
}

static void dispatch(State &state, History &hist, const std::vector<std::string> &tokens) {
    std::string verb = parser::commandOf(tokens);
    if (verb.empty()) {
        emit("ERR SYNTAX");
        return;
    }
    if (verb == "DOC" || verb == "ADD" || verb == "EDIT" || verb == "DEL" ||
        verb == "LAYOUT") {
        std::vector<Doc> snapshot = state.docs;
        std::string err = mutations::applyVerb(verb, state, tokens);
        if (!err.empty()) {
            emit("ERR " + err);
            return;
        }
        history::push(hist, verb, snapshot);
        if (verb == "DOC") {
            emit("OK DOC " + tokens[1]);
        } else if (verb == "ADD") {
            emit("OK ADD " + tokens[1] + " " + tokens[2]);
        } else if (verb == "EDIT") {
            emit("OK EDIT " + tokens[1] + " " + tokens[2] + " " + tokens[3]);
        } else if (verb == "DEL") {
            emit("OK DEL " + tokens[1] + " " + tokens[2]);
        } else {
            emit("OK LAYOUT " + tokens[1] + " " + tokens[2]);
        }
        return;
    }
    if (verb == "PAGE") {
        if (tokens.size() != 2) {
            emit("ERR SYNTAX");
            return;
        }
        if (!parser::validId(tokens[1])) {
            emit("ERR ID");
            return;
        }
        Doc *doc = store::findDoc(state, tokens[1]);
        if (doc == NULL) {
            emit("ERR NOENT");
            return;
        }
        emit(query::formatPage(*doc));
        return;
    }
    if (verb == "RANK") {
        if (tokens.size() != 3) {
            emit("ERR SYNTAX");
            return;
        }
        if (!parser::validType(tokens[1])) {
            emit("ERR TYPE");
            return;
        }
        int limit = 0;
        if (!parser::parseUnits(tokens[2], 1, 64, limit)) {
            emit("ERR ARG");
            return;
        }
        std::vector<RankEntry> entries = ranking::rankDocs(state, tokens[1], limit);
        std::vector<std::string> lines = ranking::formatRank(entries);
        for (size_t i = 0; i < lines.size(); i += 1) {
            emit(lines[i]);
        }
        return;
    }
    if (verb == "STATS") {
        if (tokens.size() != 1) {
            emit("ERR SYNTAX");
            return;
        }
        emit(analytics::formatStats(analytics::summarize(state)));
        return;
    }
    if (verb == "UNDO") {
        if (tokens.size() != 1) {
            emit("ERR SYNTAX");
            return;
        }
        HistoryEntry entry;
        if (!history::undo(hist, entry)) {
            emit("ERR STATE");
            return;
        }
        history::replay(state, entry.docs);
        emit("UNDO " + entry.label);
    }
}

int main(void) {
    State state;
    History hist;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens;
        if (!parser::tokenize(line, tokens)) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        dispatch(state, hist, tokens);
    }
    return 0;
}
