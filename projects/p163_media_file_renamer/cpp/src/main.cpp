#include "app.hpp"

#include <cctype>
#include <iostream>

using namespace std;

string upperToken(const string &text) {
    string out;
    out.reserve(text.size());
    for (size_t i = 0; i < text.size(); ++i) {
        out.push_back(static_cast<char>(toupper(static_cast<unsigned char>(text[i]))));
    }
    return out;
}

string cmdUndo(Store &store, History &hist, const vector<string> &args) {
    if (args.size() > 1) {
        throw Reject{"ARG"};
    }
    long long count = 1;
    if (args.size() == 1) {
        if (!parseInt(args[0], count)) {
            throw Reject{"ARG"};
        }
        if (count < 1 || count > HIST_MAX) {
            throw Reject{"RANGE"};
        }
    }
    int left = undoFrames(hist, store, static_cast<int>(count));
    return "OK UNDO " + to_string(count) + " " + to_string(left);
}

vector<string> handle(Store &store, History &hist, const vector<string> &parts) {
    string cmd = upperToken(parts[0]);
    vector<string> args(parts.begin() + 1, parts.end());
    vector<string> lines;
    if (cmd == "ADD" || cmd == "UPD" || cmd == "DEL" || cmd == "RENAME") {
        vector<Media> snap = snapshotStore(store);
        string line;
        if (cmd == "ADD") {
            line = addMedia(store, args);
        } else if (cmd == "UPD") {
            line = updateMedia(store, args);
        } else if (cmd == "DEL") {
            line = deleteMedia(store, args);
        } else {
            line = applyRename(store, args);
        }
        recordSnapshot(hist, snap);
        lines.push_back(line);
        return lines;
    }
    if (cmd == "UNDO") {
        lines.push_back(cmdUndo(store, hist, args));
        return lines;
    }
    if (cmd == "LIST") {
        return listFiles(store, args);
    }
    if (cmd == "RANK") {
        return rankList(store, args);
    }
    if (cmd == "STATS") {
        requireArity(args, 0);
        lines.push_back(statsLine(store));
        return lines;
    }
    throw Reject{"CMD"};
}

int main() {
    ios_base::sync_with_stdio(false);
    Store store;
    History hist;
    vector<string> out;
    string raw;
    while (getline(std::cin, raw)) {
        vector<string> parts = tokenize(raw);
        if (parts.empty()) {
            continue;
        }
        if (upperToken(parts[0]) == "QUIT") {
            break;
        }
        try {
            vector<string> lines = handle(store, hist, parts);
            for (size_t i = 0; i < lines.size(); ++i) {
                out.push_back(lines[i]);
            }
        } catch (const Reject &rej) {
            out.push_back("ERR " + rej.code);
        }
    }
    for (size_t i = 0; i < out.size(); ++i) {
        std::cout << out[i] << "\n";
    }
    return 0;
}
