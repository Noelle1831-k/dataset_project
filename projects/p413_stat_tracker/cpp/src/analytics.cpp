#include "app.hpp"

using namespace std;

Totals compute_totals(const Store &store) {
    Totals aggregate;
    aggregate.goals = 0;
    aggregate.assists = 0;
    aggregate.saves = 0;
    vector<Player> roster = store.all_players();
    for (size_t index = 0; index < roster.size(); ++index) {
        aggregate.goals += roster[index].goals;
        aggregate.assists += roster[index].assists;
        aggregate.saves += roster[index].saves;
    }
    aggregate.points = aggregate.goals + aggregate.assists + aggregate.saves;
    return aggregate;
}

vector<string> format_stats(Store &store, const vector<string> &args) {
    if (!args.empty()) {
        throw InputError("ERR SYNTAX");
    }
    int count = store.count();
    Totals aggregate = compute_totals(store);
    if (count == 0) {
        return vector<string>(1, "STATS 0 0 0 0 0 0 0 0 0");
    }
    long long avg_goals = aggregate.goals / count;
    long long avg_assists = aggregate.assists / count;
    long long avg_saves = aggregate.saves / count;
    long long avg_points = aggregate.points / count;
    string line = "STATS " + to_string(count) + " " +
                  to_string(aggregate.goals) + " " +
                  to_string(aggregate.assists) + " " +
                  to_string(aggregate.saves) + " " +
                  to_string(aggregate.points) + " " +
                  to_string(avg_goals) + " " +
                  to_string(avg_assists) + " " +
                  to_string(avg_saves) + " " +
                  to_string(avg_points);
    return vector<string>(1, line);
}
