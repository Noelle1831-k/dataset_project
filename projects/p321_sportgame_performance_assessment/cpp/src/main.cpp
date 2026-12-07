#include "app.hpp"

#include <iostream>

static std::string handleScore(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR ARG_COUNT";
    }
    int rid = 0;
    if (!parseId(tokens[1], rid)) {
        return "ERR BAD_ARG";
    }
    PerformanceRecord *rec = store.findRecord(rid);
    if (rec == NULL) {
        return "ERR NO_RECORD";
    }
    int score = scoreOf(rec->goals, rec->assists, rec->minutes, rec->shots);
    return "SCORE " + std::to_string(rid) + " " + tierOf(score) + " " +
           std::to_string(bonusOf(rec->goals, rec->shots)) + " " +
           std::to_string(penaltyOf(rec->minutes));
}

static std::string handleTop(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR ARG_COUNT";
    }
    long long minTotal = 0;
    if (!parseInteger(tokens[1], minTotal)) {
        return "ERR BAD_ARG";
    }
    if (minTotal < 0 || minTotal > 10000000LL) {
        return "ERR RANGE";
    }
    long long parsedLimit = 0;
    if (!parseInteger(tokens[2], parsedLimit)) {
        return "ERR BAD_ARG";
    }
    if (parsedLimit < 1 || parsedLimit > 1000) {
        return "ERR RANGE";
    }
    int limit = static_cast<int>(parsedLimit);
    return formatTop(topRows(store, minTotal, limit));
}

static std::string handleStats(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 1) {
        return "ERR ARG_COUNT";
    }
    std::vector<PerformanceRecord> records = recordsOfSport(store);
    Stats agg = statsOf(records);
    int athletes = static_cast<int>(store.athletesOfSport(store.sport).size());
    return formatStats(athletes, agg);
}

std::string handleLine(Store &store, const std::string &line) {
    std::vector<std::string> tokens = tokenize(line);
    if (tokens.empty()) {
        return "";
    }
    std::string verb = commandOf(tokens);
    if (verb == "QUIT") {
        return "";
    }
    if (verb == "INIT") {
        return initSession(store, tokens);
    }
    if (!store.initialized) {
        return "ERR NO_INIT";
    }
    if (verb == "ADD") {
        return addAthlete(store, tokens);
    }
    if (verb == "RECORD") {
        return addRecord(store, tokens);
    }
    if (verb == "EDIT") {
        return editRecord(store, tokens);
    }
    if (verb == "DEL") {
        return deleteRecord(store, tokens);
    }
    if (verb == "UNDO") {
        if (tokens.size() != 1) {
            return "ERR ARG_COUNT";
        }
        return undoLast(store);
    }
    if (verb == "SCORE") {
        return handleScore(store, tokens);
    }
    if (verb == "TOP") {
        return handleTop(store, tokens);
    }
    if (verb == "STATS") {
        return handleStats(store, tokens);
    }
    return "ERR UNKNOWN";
}

int run() {
    Store store;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::string text = trimText(line);
        if (text.empty()) {
            continue;
        }
        std::string verb = commandOf(tokenize(text));
        if (verb == "QUIT") {
            break;
        }
        std::string result = handleLine(store, text);
        if (!result.empty()) {
            std::cout << result << "\n";
        }
    }
    return 0;
}

int main(void) {
    return run();
}
