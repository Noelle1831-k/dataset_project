#include "common.hpp"

namespace engine {

using namespace std;

Metrics met_compute(const vector<i64> &values) {
    Metrics metrics;
    metrics.count = static_cast<i64>(values.size());
    if (metrics.count == 0) {
        return metrics;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    const i64 mid = metrics.count / 2;
    if (metrics.count % 2 == 1) {
        metrics.median = values[static_cast<size_t>(mid)];
    } else {
        metrics.median =
            (values[static_cast<size_t>(mid - 1)] + values[static_cast<size_t>(mid)]) / 2;
    }
    const i64 p90Index = ((metrics.count - 1) * 90) / 100;
    metrics.p90 = values[static_cast<size_t>(p90Index)];
    metrics.meanX100 = (total * 100) / metrics.count;
    metrics.maximum = values[static_cast<size_t>(metrics.count - 1)];
    metrics.minimum = values[0];
    return metrics;
}

string met_render(const Metrics &metrics) {
    return "METRIC count=" + to_string(metrics.count) + " mean_x100=" +
           to_string(metrics.meanX100) + " median=" + to_string(metrics.median) +
           " p90=" + to_string(metrics.p90) + " max=" + to_string(metrics.maximum) +
           " min=" + to_string(metrics.minimum);
}

string met_row(const Room &room) {
    return "ROW id=" + room.id + " tier=" + to_string(room.tier) + " reward=" +
           to_string(room.reward) + " state=" + room.state + " hints=" +
           to_string(room.hints) + " payout=" + to_string(room.payout);
}

vector<string> met_filter(const vector<Room> &rooms) {
    vector<string> lines;
    lines.push_back("OK FILTER count=" + to_string(rooms.size()));
    for (const Room &room : rooms) {
        lines.push_back(met_row(room));
    }
    return lines;
}

vector<string> met_stats(const Repository &repo) {
    i64 solved = 0;
    i64 openRooms = 0;
    i64 locked = 0;
    repo.counts(solved, openRooms, locked);
    const string head = "OK STATS rooms=" + to_string(repo.rooms.size()) + " solved=" +
                        to_string(solved) + " open=" + to_string(openRooms) + " locked=" +
                        to_string(locked) + " score=" + to_string(repo.score) + " turns=" +
                        to_string(repo.turns) + " hp=" + to_string(repo.hp) + " maxhp=" +
                        to_string(repo.maxhp);
    vector<i64> values;
    for (const auto &entry : repo.rooms) {
        if (entry.second.state == STATE_SOLVED) {
            values.push_back(entry.second.payout);
        }
    }
    sort(values.begin(), values.end());
    vector<string> lines;
    lines.push_back(head);
    lines.push_back(met_render(met_compute(values)));
    return lines;
}

}  // namespace engine
