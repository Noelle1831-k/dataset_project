#include "app.hpp"

using namespace std;

static vector<string> execute(const vector<string> &tokens, Store &store,
                              History &history, bool &stop) {
    const string &command = tokens[0];
    if (command == "ADD") {
        if (tokens.size() != 6) {
            return {"ERR ARG"};
        }
        int athleteId = 0;
        if (!parseInteger(tokens[1], athleteId)) {
            return {"ERR ARG"};
        }
        if (athleteId < 1 || athleteId > 1000000) {
            return {"ERR RANGE"};
        }
        if (!validName(tokens[2])) {
            return {"ERR ARG"};
        }
        vector<int> values;
        for (size_t index = 3; index < tokens.size(); index += 1) {
            int value = 0;
            if (!parseInteger(tokens[index], value)) {
                return {"ERR ARG"};
            }
            if (value < 0 || value > 100) {
                return {"ERR RANGE"};
            }
            values.push_back(value);
        }
        string code = addMutation(store, history, athleteId, tokens[2],
                                  values[0], values[1], values[2]);
        if (!code.empty()) {
            return {"ERR " + code};
        }
        return {"OK ADD " + to_string(athleteId)};
    }

    if (command == "SET") {
        if (tokens.size() != 4) {
            return {"ERR ARG"};
        }
        int athleteId = 0;
        if (!parseInteger(tokens[1], athleteId)) {
            return {"ERR ARG"};
        }
        if (athleteId < 1 || athleteId > 1000000) {
            return {"ERR RANGE"};
        }
        int metric = -1;
        if (!parseMetric(tokens[2], metric, false)) {
            return {"ERR METRIC"};
        }
        int value = 0;
        if (!parseInteger(tokens[3], value)) {
            return {"ERR ARG"};
        }
        if (value < 0 || value > metricLimit(metric)) {
            return {"ERR RANGE"};
        }
        string code = setMutation(store, history, athleteId, metric, value);
        if (!code.empty()) {
            return {"ERR " + code};
        }
        return {"OK SET " + to_string(athleteId) + " " + metricName(metric) +
                " " + to_string(value)};
    }

    if (command == "DEL") {
        if (tokens.size() != 2) {
            return {"ERR ARG"};
        }
        int athleteId = 0;
        if (!parseInteger(tokens[1], athleteId)) {
            return {"ERR ARG"};
        }
        if (athleteId < 1 || athleteId > 1000000) {
            return {"ERR RANGE"};
        }
        string code = deleteMutation(store, history, athleteId);
        if (!code.empty()) {
            return {"ERR " + code};
        }
        return {"OK DEL " + to_string(athleteId)};
    }

    if (command == "UNDO") {
        if (tokens.size() != 1) {
            return {"ERR ARG"};
        }
        string kind;
        int athleteId = 0;
        if (!undoMutation(store, history, kind, athleteId)) {
            return {"ERR EMPTY"};
        }
        return {"OK UNDO " + kind + " " + to_string(athleteId)};
    }

    if (command == "LIST") {
        if (tokens.size() != 1 && tokens.size() != 3) {
            return {"ERR ARG"};
        }
        int metric = TOTAL;
        int minimum = 0;
        bool filtered = tokens.size() == 3;
        if (filtered) {
            if (!parseMetric(tokens[1], metric, true)) {
                return {"ERR METRIC"};
            }
            if (!parseInteger(tokens[2], minimum)) {
                return {"ERR ARG"};
            }
            if (minimum < 0 || minimum > metricLimit(metric)) {
                return {"ERR RANGE"};
            }
        }
        vector<Athlete> rows = queryList(store, metric, minimum, filtered);
        if (rows.empty()) {
            return {"NONE"};
        }
        vector<string> lines;
        for (const Athlete &athlete : rows) {
            lines.push_back("ATH " + to_string(athlete.id) + " " + athlete.name +
                            " " + to_string(athlete.speed) + " " +
                            to_string(athlete.agility) + " " +
                            to_string(athlete.accuracy) + " " +
                            to_string(athlete.total()));
        }
        return lines;
    }

    if (command == "TOP") {
        if (tokens.size() != 2 && tokens.size() != 3) {
            return {"ERR ARG"};
        }
        int limit = 0;
        if (!parseInteger(tokens[1], limit)) {
            return {"ERR ARG"};
        }
        if (limit < 1 || limit > 500) {
            return {"ERR RANGE"};
        }
        int metric = TOTAL;
        if (tokens.size() == 3 && !parseMetric(tokens[2], metric, true)) {
            return {"ERR METRIC"};
        }
        vector<RankRow> ranked = topRanking(store, limit, metric);
        if (ranked.empty()) {
            return {"NONE"};
        }
        vector<string> lines;
        int position = 0;
        for (const RankRow &row : ranked) {
            position += 1;
            lines.push_back("RANK " + to_string(position) + " " +
                            to_string(row.athlete.id) + " " + row.athlete.name +
                            " " + to_string(row.value));
        }
        return lines;
    }

    if (command == "STATS") {
        if (tokens.size() != 1 && tokens.size() != 2) {
            return {"ERR ARG"};
        }
        int metric = TOTAL;
        if (tokens.size() == 2 && !parseMetric(tokens[1], metric, true)) {
            return {"ERR METRIC"};
        }
        return {formatStats(summarize(store, metric))};
    }

    if (command == "QUIT") {
        if (tokens.size() != 1) {
            return {"ERR ARG"};
        }
        stop = true;
        return {};
    }

    return {"ERR SYNTAX"};
}

int main() {
    ios::sync_with_stdio(false);
    Store store;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        bool stop = false;
        vector<string> lines = execute(tokens, store, history, stop);
        for (const string &output : lines) {
            cout << output << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
