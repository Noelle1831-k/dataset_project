#include "app.hpp"

#include <algorithm>

using namespace std;

int numeric_key(const Player &player) {
    int value = 0;
    for (size_t index = 1; index < player.pid.size(); index += 1) {
        char ch = player.pid[index];
        if (ch >= '0' && ch <= '9') {
            value = value * 10 + (ch - '0');
        }
    }
    return value;
}

static int pid_number(const string &pid) {
    int value = 0;
    for (size_t index = 1; index < pid.size(); index += 1) {
        char ch = pid[index];
        if (ch >= '0' && ch <= '9') {
            value = value * 10 + (ch - '0');
        }
    }
    return value;
}

static bool pid_less(const pair<string, int> &left, const pair<string, int> &right) {
    return pid_number(left.first) < pid_number(right.first);
}

bool compare_int(int left, const string &op, int right) {
    if (op == "<") {
        return left < right;
    }
    if (op == "<=") {
        return left <= right;
    }
    if (op == ">") {
        return left > right;
    }
    if (op == ">=") {
        return left >= right;
    }
    if (op == "==") {
        return left == right;
    }
    if (op == "!=") {
        return left != right;
    }
    return false;
}

vector<pair<string, int> > select_players(
        const Game &game, const string &field, const string &op, int value) {
    vector<pair<string, int> > picked;
    for (size_t index = 0; index < game.players.size(); index += 1) {
        const Player &player = game.players[index];
        int left = 0;
        if (!player_field(player, field, left)) {
            continue;
        }
        if (compare_int(left, op, value)) {
            picked.push_back(make_pair(player.pid, left));
        }
    }
    sort(picked.begin(), picked.end(), pid_less);
    return picked;
}

vector<string> cmd_query(Game &game, const vector<string> &tokens) {
    vector<string> lines;
    if (!game.ready) {
        lines.push_back("ERR NO_INIT");
        return lines;
    }
    if (!arity(tokens, 4)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    string field = lower_token(tokens[1]);
    string op = tokens[2];
    int value = 0;
    bool valid = parse_int(tokens[3], 0, 10000, value);
    bool known_field = is_field(field) || field == "score";
    if (!known_field) {
        lines.push_back("ERR BAD_FIELD");
        return lines;
    }
    if (op != "<" && op != "<=" && op != ">" && op != ">=" && op != "==" && op != "!=") {
        lines.push_back("ERR BAD_OP");
        return lines;
    }
    if (!valid) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    vector<pair<string, int> > hits = select_players(game, field, op, value);
    lines.push_back("QUERY " + to_string(hits.size()));
    for (size_t index = 0; index < hits.size(); index += 1) {
        lines.push_back("Q " + hits[index].first + " " + to_string(hits[index].second));
    }
    return lines;
}
