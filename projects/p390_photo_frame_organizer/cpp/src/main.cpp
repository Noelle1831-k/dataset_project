#include "app.hpp"

static vector<string> runCommand(const vector<string> &tokens, Store &store, History &history) {
    vector<string> out;
    string cmd = tokens[0];
    if (!isCommandWord(cmd)) {
        out.push_back(fail("CMD"));
        return out;
    }

    if (cmd == "FRAME") {
        if (!wantedArity(tokens, 7)) {
            out.push_back(fail("ARGS"));
            return out;
        }
        int width = 0;
        int height = 0;
        int rating = 0;
        if (!parseRanged(tokens[4], 1, 9999, width)) {
            out.push_back(fail("RANGE"));
            return out;
        }
        if (!parseRanged(tokens[5], 1, 9999, height)) {
            out.push_back(fail("RANGE"));
            return out;
        }
        if (!parseRanged(tokens[6], 0, 10000, rating)) {
            out.push_back(fail("RANGE"));
            return out;
        }
        out.push_back(addFrame(store, history, tokens[1], tokens[2], tokens[3], width, height, rating));
        return out;
    }

    if (cmd == "CATEGORY") {
        if (!wantedArity(tokens, 3)) {
            out.push_back(fail("ARGS"));
            return out;
        }
        out.push_back(addCategory(store, history, tokens[1], tokens[2]));
        return out;
    }

    if (cmd == "TAG") {
        if (!wantedArity(tokens, 3)) {
            out.push_back(fail("ARGS"));
            return out;
        }
        out.push_back(addTag(store, history, tokens[1], tokens[2]));
        return out;
    }

    if (cmd == "UPDATE") {
        if (!wantedArity(tokens, 3)) {
            out.push_back(fail("ARGS"));
            return out;
        }
        int rating = 0;
        if (!parseRanged(tokens[2], 0, 10000, rating)) {
            out.push_back(fail("RANGE"));
            return out;
        }
        out.push_back(updateRating(store, history, tokens[1], rating));
        return out;
    }

    if (cmd == "DELETE") {
        if (!wantedArity(tokens, 2)) {
            out.push_back(fail("ARGS"));
            return out;
        }
        out.push_back(deleteFrame(store, history, tokens[1]));
        return out;
    }

    if (cmd == "SEARCH") {
        if (!wantedArity(tokens, 4)) {
            out.push_back(fail("ARGS"));
            return out;
        }
        int floorValue = 0;
        if (!parseRanged(tokens[2], 0, 10000, floorValue)) {
            out.push_back(fail("RANGE"));
            return out;
        }
        string head;
        vector<string> lines;
        searchFrames(store, tokens[1], floorValue, tokens[3], head, lines);
        out.push_back(head);
        for (size_t i = 0; i < lines.size(); i += 1) {
            out.push_back(lines[i]);
        }
        return out;
    }

    if (cmd == "APPLY") {
        if (!wantedArity(tokens, 3)) {
            out.push_back(fail("ARGS"));
            return out;
        }
        out.push_back(applyFrame(store, history, tokens[1], tokens[2]));
        return out;
    }

    if (cmd == "RANK") {
        if (!wantedArity(tokens, 2)) {
            out.push_back(fail("ARGS"));
            return out;
        }
        int k = 0;
        if (!parseDigits(tokens[1], k)) {
            out.push_back(fail("RANGE"));
            return out;
        }
        string head;
        vector<string> lines;
        rankTop(store, k, head, lines);
        out.push_back(head);
        for (size_t i = 0; i < lines.size(); i += 1) {
            out.push_back(lines[i]);
        }
        return out;
    }

    if (cmd == "STATS") {
        if (!wantedArity(tokens, 1)) {
            out.push_back(fail("ARGS"));
            return out;
        }
        string line;
        string detail;
        computeStats(store, line, detail);
        out.push_back(line);
        out.push_back(detail);
        return out;
    }

    if (cmd == "HISTORY") {
        if (!wantedArity(tokens, 1)) {
            out.push_back(fail("ARGS"));
            return out;
        }
        string head;
        vector<string> lines;
        historyRender(history, HISTORY_LIMIT, head, lines);
        out.push_back(head);
        for (size_t i = 0; i < lines.size(); i += 1) {
            out.push_back(lines[i]);
        }
        return out;
    }

    if (cmd == "UNDO") {
        if (!wantedArity(tokens, 1)) {
            out.push_back(fail("ARGS"));
            return out;
        }
        out.push_back(undoLast(store, history));
        return out;
    }

    if (cmd == "CATLIST") {
        if (!wantedArity(tokens, 2)) {
            out.push_back(fail("ARGS"));
            return out;
        }
        string head;
        vector<string> lines;
        listCategory(store, tokens[1], head, lines);
        out.push_back(head);
        for (size_t i = 0; i < lines.size(); i += 1) {
            out.push_back(lines[i]);
        }
        return out;
    }

    if (cmd == "TAGSCAN") {
        if (!wantedArity(tokens, 2)) {
            out.push_back(fail("ARGS"));
            return out;
        }
        string head;
        vector<string> lines;
        scanTag(store, tokens[1], head, lines);
        out.push_back(head);
        for (size_t i = 0; i < lines.size(); i += 1) {
            out.push_back(lines[i]);
        }
        return out;
    }

    if (cmd == "PHOTO") {
        if (!wantedArity(tokens, 2)) {
            out.push_back(fail("ARGS"));
            return out;
        }
        out.push_back(photoLookup(store, tokens[1]));
        return out;
    }

    out.push_back(fail("CMD"));
    return out;
}

int main() {
    Store store;
    History history;
    string line;
    while (std::getline(std::cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        vector<string> out = runCommand(tokens, store, history);
        for (size_t i = 0; i < out.size(); i += 1) {
            std::cout << out[i] << "\n";
        }
    }
    return 0;
}
