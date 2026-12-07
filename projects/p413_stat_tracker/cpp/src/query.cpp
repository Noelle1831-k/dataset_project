#include "app.hpp"

using namespace std;

long long metric_value(const Player &player, const string &metric) {
    if (metric == "goals") {
        return player.goals;
    }
    if (metric == "assists") {
        return player.assists;
    }
    if (metric == "saves") {
        return player.saves;
    }
    return player.goals + player.assists + player.saves;
}

string format_player(const Player &player) {
    return "PLAYER " + to_string(player.id) + " " + player.name + " " +
           to_string(player.goals) + " " + to_string(player.assists) + " " +
           to_string(player.saves);
}

vector<string> query_range(Store &store, const vector<string> &args) {
    if (args.size() != 3) {
        throw InputError("ERR SYNTAX");
    }
    string metric = parse_metric(args[0]);
    long long low = parse_int(args[1], 0, kMaxMetric);
    long long high = parse_int(args[2], 0, kMaxMetric);
    if (low > high) {
        throw InputError("ERR ARG");
    }
    vector<string> results;
    vector<Player> roster = store.all_players();
    for (size_t index = 0; index < roster.size(); ++index) {
        long long value = metric_value(roster[index], metric);
        if (value < low) {
            continue;
        }
        if (value > high) {
            continue;
        }
        results.push_back(format_player(roster[index]));
    }
    if (results.empty()) {
        results.push_back("NONE");
    }
    return results;
}
