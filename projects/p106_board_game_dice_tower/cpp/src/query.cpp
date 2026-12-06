#include "app.hpp"

using namespace std;

string formatRoll(const Roll &roll) {
    string body;
    for (size_t i = 0; i < roll.faces.size(); i += 1) {
        if (i > 0) {
            body += ",";
        }
        body += to_string(roll.faces[i]);
    }
    return "ROLL " + to_string(roll.id) + " " + body + " TOTAL " + to_string(roll.total);
}

vector<string> cmdQuery(State &state, const vector<string> &tokens) {
    vector<long long> values;
    if (!parseArgs(tokens, 1, values)) {
        return vector<string>{"ERR BAD_ARGS"};
    }
    Roll *roll = findRoll(state, values[0]);
    if (roll == nullptr) {
        return vector<string>{"ERR NO_ROLL"};
    }
    return vector<string>{formatRoll(*roll)};
}

vector<string> cmdList(State &state, const vector<string> &tokens) {
    vector<long long> values;
    if (!parseArgs(tokens, 1, values)) {
        return vector<string>{"ERR BAD_ARGS"};
    }
    long long threshold = values[0];
    vector<string> lines;
    int matched = 0;
    for (size_t i = 0; i < state.rolls.size(); i += 1) {
        const Roll &roll = state.rolls[i];
        if (roll.total < threshold) {
            continue;
        }
        string body;
        for (size_t j = 0; j < roll.faces.size(); j += 1) {
            if (j > 0) {
                body += ",";
            }
            body += to_string(roll.faces[j]);
        }
        lines.push_back("ROW " + to_string(roll.id) + " " + to_string(roll.total) + " " + body);
        matched += 1;
    }
    lines.push_back("END " + to_string(matched));
    return lines;
}
