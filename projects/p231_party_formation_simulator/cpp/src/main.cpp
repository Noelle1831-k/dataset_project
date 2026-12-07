#include "app.hpp"

#include <iostream>

using namespace std;

static vector<string> doForm(Store &store, const vector<string> &args) {
    vector<string> out;
    if (args.size() != 1) {
        out.push_back("ERR ARGS");
        return out;
    }
    ParseInt parsed = parseInteger(args[0]);
    if (!parsed.ok || parsed.value < K_MIN || parsed.value > K_MAX) {
        out.push_back("ERR K");
        return out;
    }
    vector<string> ids;
    Breakdown info;
    info.score = 0;
    info.stats = 0;
    info.cover = 0;
    info.distinct = 0;
    info.synergy = 0;
    info.penalty = 0;
    if (!bestFormation(store, parsed.value, ids, info)) {
        out.push_back("ERR NO_SOLUTION");
        return out;
    }
    store.formation = ids;
    store.formationScore = info.score;
    store.hasFormation = true;
    string line = "FORMATION " + to_string(info.score);
    for (size_t i = 0; i < ids.size(); i += 1) {
        line += " " + ids[i];
    }
    out.push_back(line);
    return out;
}

static vector<string> doEval(Store &store) {
    vector<string> out;
    if (!store.hasFormation) {
        out.push_back("ERR NO_FORMATION");
        return out;
    }
    vector<Hero> chosen;
    for (size_t i = 0; i < store.formation.size(); i += 1) {
        Hero *hero = storeFind(store, store.formation[i]);
        if (hero == NULL) {
            out.push_back("ERR NO_FORMATION");
            return out;
        }
        chosen.push_back(*hero);
    }
    return evalLines(breakdown(chosen));
}

vector<string> dispatch(Store &store, History &history,
                        const vector<string> &tokens) {
    vector<string> out;
    const string &verb = tokens[0];
    vector<string> args;
    for (size_t i = 1; i < tokens.size(); i += 1) {
        args.push_back(tokens[i]);
    }
    if (verb == "INIT") {
        if (!args.empty()) {
            out.push_back("ERR ARGS");
            return out;
        }
        storeReset(store);
        historyReset(history);
        out.push_back("OK INIT");
        return out;
    }
    if (verb == "ADD") {
        return addHero(store, history, args);
    }
    if (verb == "UPD") {
        return updateHero(store, history, args);
    }
    if (verb == "DEL") {
        return deleteHero(store, history, args);
    }
    if (verb == "FORM") {
        return doForm(store, args);
    }
    if (verb == "EVAL") {
        if (!args.empty()) {
            out.push_back("ERR ARGS");
            return out;
        }
        return doEval(store);
    }
    if (verb == "UNDO") {
        return undoCommand(store, history, args);
    }
    if (verb == "QUERY") {
        return queryCommand(store, args);
    }
    if (verb == "STATS") {
        if (!args.empty()) {
            out.push_back("ERR ARGS");
            return out;
        }
        return statsLines(store);
    }
    out.push_back("ERR CMD");
    return out;
}

int run() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    Store store;
    storeReset(store);
    History history;
    historyReset(history);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            cout << "BYE\n";
            return 0;
        }
        vector<string> lines = dispatch(store, history, tokens);
        for (size_t i = 0; i < lines.size(); i += 1) {
            cout << lines[i] << "\n";
        }
    }
    return 0;
}

int main(void) {
    return run();
}
