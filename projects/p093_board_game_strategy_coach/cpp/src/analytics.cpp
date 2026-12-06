#include "app.hpp"

#include <algorithm>

using namespace std;

static const char *PLAN_ORDER[4] = {"BUILD", "EXPAND", "RECRUIT", "TRADE"};

int project_delta(const string &action, int amount) {
    if (action == "BUILD") {
        return 200 * amount;
    }
    if (action == "TRADE") {
        return 7 * amount;
    }
    if (action == "RECRUIT") {
        return 94 * amount;
    }
    if (action == "EXPAND") {
        return 487 * amount;
    }
    return 0;
}

Plan best_plan(const Player &player, int cap) {
    Plan best;
    best.action = PLAN_ORDER[0];
    best.amount = 0;
    best.delta = 0;
    for (int index = 0; index < 4; index += 1) {
        string action = PLAN_ORDER[index];
        int amount = affordable(player, action);
        if (amount > cap) {
            amount = cap;
        }
        if (amount < 0) {
            amount = 0;
        }
        int delta = project_delta(action, amount);
        if (delta > best.delta) {
            best.action = action;
            best.amount = amount;
            best.delta = delta;
        } else if (delta == best.delta && action < best.action) {
            best.action = action;
            best.amount = amount;
            best.delta = delta;
        }
    }
    return best;
}

int median_value(const vector<int> &values) {
    size_t count = values.size();
    if (count == 0) {
        return 0;
    }
    size_t middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

vector<string> cmd_eval(Game &game, const vector<string> &tokens) {
    vector<string> lines;
    if (!game.ready) {
        lines.push_back("ERR NO_INIT");
        return lines;
    }
    if (!arity(tokens, 2)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    string pid;
    if (!parse_pid(tokens[1], pid)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    Player *player = game.find(pid);
    if (player == NULL) {
        lines.push_back("ERR NO_PLAYER");
        return lines;
    }
    Plan plan = best_plan(*player, 5);
    lines.push_back("EVAL " + pid + " " + to_string(score_of(*player)) + " " +
                    plan.action + " " + to_string(plan.amount) + " " +
                    to_string(plan.delta));
    return lines;
}

vector<string> cmd_stats(Game &game, const vector<string> &tokens) {
    (void)tokens;
    vector<string> lines;
    if (!game.ready) {
        lines.push_back("ERR NO_INIT");
        return lines;
    }
    vector<int> scores;
    long long total = 0;
    for (size_t index = 0; index < game.players.size(); index += 1) {
        int value = score_of(game.players[index]);
        scores.push_back(value);
        total += value;
    }
    sort(scores.begin(), scores.end());
    size_t count = scores.size();
    int mean = 0;
    if (count > 0) {
        mean = static_cast<int>(total / static_cast<long long>(count));
    }
    int median = median_value(scores);
    int high = count > 0 ? scores[count - 1] : 0;
    int low = count > 0 ? scores[0] : 0;
    lines.push_back("STATS " + to_string(count) + " " + to_string(total) + " " +
                    to_string(mean) + " " + to_string(median) + " " +
                    to_string(high) + " " + to_string(low));
    for (int index = 0; index < 4; index += 1) {
        lines.push_back("ACT " + string(action_name(index)) + " " +
                        to_string(game.action_counts[index]));
    }
    lines.push_back("OPS " + to_string(game.moves) + " " + to_string(game.undos) +
                    " " + to_string(game.sets));
    return lines;
}
