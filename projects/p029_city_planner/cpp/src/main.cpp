#include "app.hpp"

#include <cctype>
#include <iostream>

namespace city {

namespace {

bool isKnown(const string &cmd) {
    const char *names[11] = {"INIT", "BUILD", "UPGRADE", "DEMOLISH", "STEP",
                             "UNDO", "QUERY", "LIST", "RANK", "STATS", "QUIT"};
    for (int i = 0; i < 11; i = i + 1) {
        if (cmd == names[i]) {
            return true;
        }
    }
    return false;
}

bool isMutating(const string &cmd) {
    return cmd == "BUILD" || cmd == "UPGRADE" || cmd == "DEMOLISH" || cmd == "STEP";
}

string applyMutation(City &city, History &hist, const string &cmd,
                     const vector<string> &args) {
    historyRecord(hist, city);
    string text;
    if (cmd == "BUILD") {
        text = doBuild(city, args);
    } else if (cmd == "UPGRADE") {
        text = doUpgrade(city, args);
    } else if (cmd == "DEMOLISH") {
        text = doDemolish(city, args);
    } else {
        text = doStep(city, args);
    }
    if (text.size() >= 4 && text.compare(0, 4, "ERR ") == 0) {
        historyRollback(hist, city);
    }
    return text;
}

string trimLine(const string &raw) {
    int start = 0;
    int end = static_cast<int>(raw.size());
    while (start < end && isspace(static_cast<unsigned char>(raw[start]))) {
        start = start + 1;
    }
    while (end > start && isspace(static_cast<unsigned char>(raw[end - 1]))) {
        end = end - 1;
    }
    return raw.substr(start, end - start);
}

}  // namespace

}  // namespace city

int main() {
    using namespace city;
    City city = makeCity(1, 1, 0, 0);
    bool hasCity = false;
    History hist;
    string raw;
    while (getline(cin, raw)) {
        string core = trimLine(raw);
        if (core.empty()) {
            continue;
        }
        vector<string> tokens;
        istringstream iss(core);
        string token;
        while (iss >> token) {
            tokens.push_back(token);
        }
        string cmd = tokens[0];
        vector<string> args(tokens.begin() + 1, tokens.end());
        if (!isKnown(cmd)) {
            cout << formatErr("CMD") << "\n";
            continue;
        }
        if (cmd == "QUIT") {
            break;
        }
        if (cmd == "INIT") {
            City fresh = makeCity(1, 1, 0, 0);
            string text;
            if (doInit(args, fresh, text)) {
                city = fresh;
                hasCity = true;
                historyClear(hist);
            }
            cout << text << "\n";
            continue;
        }
        if (!hasCity) {
            cout << formatErr("STATE") << "\n";
            continue;
        }
        if (isMutating(cmd)) {
            cout << applyMutation(city, hist, cmd, args) << "\n";
            continue;
        }
        if (cmd == "UNDO") {
            if (!historyRollback(hist, city)) {
                cout << formatErr("UNDO") << "\n";
            } else {
                cout << "OK UNDO " << city.tick << " " << city.buildings.size() << "\n";
            }
            continue;
        }
        if (cmd == "QUERY") {
            cout << doQuery(city, args) << "\n";
            continue;
        }
        if (cmd == "LIST") {
            cout << doList(city, args) << "\n";
            continue;
        }
        if (cmd == "RANK") {
            cout << doRank(city, args) << "\n";
            continue;
        }
        cout << doStats(city) << "\n";
    }
    return 0;
}
