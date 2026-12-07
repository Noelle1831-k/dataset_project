#include "app.hpp"

using namespace std;

struct RankedPlayer {
    long long value;
    Player player;
};

static bool rank_before(const RankedPlayer &left, const RankedPlayer &right) {
    if (left.value != right.value) {
        return left.value > right.value;
    }
    return left.player.id < right.player.id;
}

vector<string> rank_players(Store &store, const vector<string> &args) {
    if (args.size() != 2) {
        throw InputError("ERR SYNTAX");
    }
    string metric = parse_metric(args[0]);
    long long limit = parse_int(args[1], 1, kMaxId);
    vector<Player> roster = store.all_players();
    if (roster.empty()) {
        return vector<string>(1, "NONE");
    }
    vector<RankedPlayer> decorated;
    for (size_t index = 0; index < roster.size(); ++index) {
        RankedPlayer entry;
        entry.value = metric_value(roster[index], metric);
        entry.player = roster[index];
        decorated.push_back(entry);
    }
    sort(decorated.begin(), decorated.end(), rank_before);
    vector<string> lines;
    long long position = 1;
    while (position <= limit && position <= static_cast<long long>(decorated.size())) {
        const RankedPlayer &entry = decorated[static_cast<size_t>(position - 1)];
        lines.push_back("RANK " + to_string(position) + " " +
                        to_string(entry.player.id) + " " + entry.player.name +
                        " " + to_string(entry.value));
        position += 1;
    }
    return lines;
}
