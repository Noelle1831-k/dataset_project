#include "common.hpp"
using namespace std;
using namespace engine;

string Engine::execute(const vector<string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    const string &command = tokens[0];
    try {
        if (command == "REGISTER") {
            return handleRegister(tokens);
        } else if (command == "RESIZE") {
            return handleResize(tokens);
        } else if (command == "REMOVE") {
            return handleRemove(tokens);
        } else if (command == "ROLLBACK") {
            return handleRollback(tokens);
        } else if (command == "FILTER") {
            return handleFilter(tokens);
        } else if (command == "LEADERBOARD") {
            return handleLeaderboard(tokens);
        } else if (command == "REPORT") {
            return handleReport(tokens);
        }
    } catch (...) {
        return ERR_ARG;
    }
    return "ERR UNKNOWN_CMD";
}

string Engine::handleRegister(const vector<string> &tokens) {
    if (tokens.size() != 6 || !validId(tokens[1])) {
        return ERR_ARG;
    }
    i64 width = 0;
    i64 height = 0;
    string fmt = decodeEnum(tokens[4], FORMATS);
    string mode = decodeEnum(tokens[5], MODES);
    if (!decodeInt(tokens[2], 1, MAX_DIM, width) ||
        !decodeInt(tokens[3], 1, MAX_DIM, height) || fmt.empty() || mode.empty()) {
        return ERR_ARG;
    }
    if (registry_.find(tokens[1]) != nullptr) {
        return ERR_DUP;
    }
    ImageRecord record = buildRecord(tokens[1], width, height, fmt, mode);
    journal_.record("REGISTER", registry_);
    registry_.add(record);
    return "OK REGISTER " + record.ident;
}

string Engine::handleResize(const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return ERR_SYNTAX;
    }
    ImageRecord *record = registry_.find(tokens[1]);
    if (record == nullptr) {
        return ERR_MISSING;
    }
    i64 target_w = 0;
    i64 target_h = 0;
    if (!decodeInt(tokens[2], 1, MAX_DIM, target_w) ||
        !decodeInt(tokens[3], 1, MAX_DIM, target_h)) {
        return ERR_ARG;
    }
    pair<i64, i64> output = computeResize(*record, target_w, target_h);
    journal_.record("RESIZE", registry_);
    record->out_w = output.first;
    record->out_h = output.second;
    record->resized = true;
    return "OK RESIZE " + record->ident + " " + to_string(output.first) + " " +
           to_string(output.second);
}

string Engine::handleRemove(const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return ERR_SYNTAX;
    }
    if (registry_.find(tokens[1]) == nullptr) {
        return ERR_MISSING;
    }
    journal_.record("REMOVE", registry_);
    registry_.remove(tokens[1]);
    return "OK REMOVE " + tokens[1];
}

string Engine::handleRollback(const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return ERR_SYNTAX;
    }
    i64 steps = 0;
    if (!decodeInt(tokens[1], 0, 512, steps)) {
        return ERR_ARG;
    }
    if (!journal_.rewind(registry_, static_cast<size_t>(steps))) {
        return ERR_RANGE;
    }
    return "OK ROLLBACK " + to_string(steps);
}

string Engine::handleFilter(const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return ERR_SYNTAX;
    }
    vector<string> formats = FORMATS;
    formats.push_back("ANY");
    string fmt = decodeEnum(tokens[1], formats);
    i64 min_w = 0;
    i64 min_h = 0;
    if (fmt.empty() || !decodeInt(tokens[2], 0, MAX_DIM, min_w) ||
        !decodeInt(tokens[3], 0, MAX_DIM, min_h)) {
        return ERR_ARG;
    }
    vector<ImageRecord> rows = filterRecords(registry_.values(), fmt, min_w, min_h);
    string output = "OK FILTER " + to_string(rows.size());
    for (const ImageRecord &row : rows) {
        output += " " + row.ident;
    }
    return output;
}

string Engine::handleLeaderboard(const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return ERR_SYNTAX;
    }
    i64 limit = 0;
    if (!decodeInt(tokens[1], 1, 100, limit)) {
        return ERR_ARG;
    }
    vector<ImageRecord> rows = leaderboard(registry_.values(), limit);
    string output = "OK LEADERBOARD " + to_string(rows.size());
    for (const ImageRecord &row : rows) {
        output += " " + row.ident + ":" + to_string(row.area());
    }
    return output;
}

string Engine::handleReport(const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return ERR_SYNTAX;
    }
    return renderReport(registry_.values(), registry_.resizedCount());
}
