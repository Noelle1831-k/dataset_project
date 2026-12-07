#include "app.hpp"

#include <iostream>

static std::string upperText(const std::string &text) {
    std::string upper;
    for (char ch : text) {
        if (ch >= 'a' && ch <= 'z') {
            upper.push_back(static_cast<char>(ch - 32));
        } else {
            upper.push_back(ch);
        }
    }
    return upper;
}

static void dispatch(Armada &state, const std::vector<std::string> &fields,
                     std::vector<std::string> &out) {
    std::string name = upperText(fields[0]);
    std::vector<std::string> args(fields.begin() + 1, fields.end());
    if (name == "INIT") {
        cmdInit(state, args, out);
    } else if (name == "BUILD") {
        cmdBuild(state, args, out);
    } else if (name == "UPGRADE") {
        cmdUpgrade(state, args, out);
    } else if (name == "MOVE") {
        cmdMove(state, args, out);
    } else if (name == "ENGAGE") {
        cmdEngage(state, args, out);
    } else if (name == "UNDO") {
        if (!args.empty()) {
            out.push_back("ERR SYNTAX");
            return;
        }
        std::string undone;
        if (!undoHistory(state, undone)) {
            out.push_back("ERR EMPTY");
            return;
        }
        out.push_back("OK UNDO " + undone);
    } else if (name == "QUERY") {
        cmdQuery(state, args, out);
    } else if (name == "RANK") {
        cmdRank(state, args, out);
    } else if (name == "STATS") {
        cmdStats(state, args, out);
    } else {
        out.push_back("ERR SYNTAX");
    }
}

int main() {
    Armada state;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        bool ok = true;
        std::vector<std::string> fields = tokenize(raw, ok);
        if (!ok) {
            std::cout << "ERR SYNTAX" << '\n';
            continue;
        }
        if (fields.empty()) {
            continue;
        }
        std::string name = upperText(fields[0]);
        if (name == "QUIT") {
            break;
        }
        if (!state.ready && name != "INIT") {
            std::cout << "ERR INIT" << '\n';
            continue;
        }
        std::vector<std::string> out;
        dispatch(state, fields, out);
        for (std::size_t i = 0; i < out.size(); i += 1) {
            std::cout << out[i] << '\n';
        }
    }
    return 0;
}
