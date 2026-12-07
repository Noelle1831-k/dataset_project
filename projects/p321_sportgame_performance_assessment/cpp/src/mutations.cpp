#include "app.hpp"

static const int kLimits[4][2] = {{0, 99}, {0, 99}, {0, 999}, {0, 99}};

static std::string readMetrics(const std::vector<std::string> &tokens, std::size_t start, int values[4]) {
    for (std::size_t idx = 0; idx < 4; ++idx) {
        long long parsed = 0;
        if (!parseInteger(tokens[start + idx], parsed)) {
            return "ERR BAD_ARG";
        }
        int low = kLimits[idx][0];
        int high = kLimits[idx][1];
        if (parsed < low || parsed > high) {
            return "ERR RANGE";
        }
        values[idx] = static_cast<int>(parsed);
    }
    if (values[0] > values[3]) {
        return "ERR RANGE";
    }
    return "";
}

std::string initSession(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR ARG_COUNT";
    }
    long long capacity = 0;
    if (!isWord(tokens[1], 16)) {
        return "ERR BAD_ARG";
    }
    if (!parseInteger(tokens[2], capacity)) {
        return "ERR BAD_ARG";
    }
    if (capacity < 1 || capacity > 50000) {
        return "ERR RANGE";
    }
    store.reset(tokens[1], static_cast<int>(capacity));
    return "OK INIT " + tokens[1] + " " + std::to_string(capacity);
}

std::string addAthlete(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR ARG_COUNT";
    }
    if (!isWord(tokens[1], 24) || !isWord(tokens[2], 24)) {
        return "ERR BAD_ARG";
    }
    if (store.findAthlete(tokens[1]) != NULL) {
        return "ERR DUP_ID";
    }
    if (store.rosterSize() >= store.capacity) {
        return "ERR CAPACITY";
    }
    Athlete athlete(tokens[1], tokens[2], store.sport);
    store.athletes[tokens[1]] = athlete;
    UndoAction action;
    action.kind = "ADD";
    action.athId = tokens[1];
    pushAction(store, action);
    return "OK ADD " + tokens[1] + " " + tokens[2] + " " + store.sport;
}

std::string addRecord(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 7) {
        return "ERR ARG_COUNT";
    }
    int rid = 0;
    if (!parseId(tokens[1], rid)) {
        return "ERR BAD_ARG";
    }
    if (!isWord(tokens[2], 24)) {
        return "ERR BAD_ARG";
    }
    int values[4] = {0, 0, 0, 0};
    std::string code = readMetrics(tokens, 3, values);
    if (!code.empty()) {
        return code;
    }
    if (store.findRecord(rid) != NULL) {
        return "ERR DUP_RID";
    }
    if (store.findAthlete(tokens[2]) == NULL) {
        return "ERR NO_ATHLETE";
    }
    if (store.recordSize() >= store.capacity) {
        return "ERR CAPACITY";
    }
    PerformanceRecord rec(rid, tokens[2], values[0], values[1], values[2], values[3]);
    store.attachRecord(rec);
    UndoAction action;
    action.kind = "RECORD";
    action.rid = rid;
    pushAction(store, action);
    return "OK RECORD " + std::to_string(rid);
}

std::string editRecord(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 6) {
        return "ERR ARG_COUNT";
    }
    int rid = 0;
    if (!parseId(tokens[1], rid)) {
        return "ERR BAD_ARG";
    }
    int values[4] = {0, 0, 0, 0};
    std::string code = readMetrics(tokens, 2, values);
    if (!code.empty()) {
        return code;
    }
    PerformanceRecord *rec = store.findRecord(rid);
    if (rec == NULL) {
        return "ERR NO_RECORD";
    }
    UndoAction action;
    action.kind = "EDIT";
    action.rid = rid;
    action.prevGoals = rec->goals;
    action.prevAssists = rec->assists;
    action.prevMinutes = rec->minutes;
    action.prevShots = rec->shots;
    pushAction(store, action);
    rec->goals = values[0];
    rec->assists = values[1];
    rec->minutes = values[2];
    rec->shots = values[3];
    return "OK EDIT " + std::to_string(rid);
}

std::string deleteRecord(Store &store, const std::vector<std::string> &tokens) {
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
    UndoAction action;
    action.kind = "DEL";
    action.rid = rid;
    action.snap = *rec;
    store.detachRecord(rid);
    pushAction(store, action);
    return "OK DEL " + std::to_string(rid);
}
