#include "app.hpp"

using namespace std;

Stats collect_stats(const Engine &engine) {
    Stats stats{0, 0, 0, 0, 0, 0, 0, 0};
    stats.events = static_cast<long long>(engine.events.size());
    stats.rules = static_cast<long long>(engine.rules.size());
    stats.alerts = static_cast<long long>(engine.alerts.size());
    long long denied = 0;
    for (const Event &event : engine.events) {
        stats.bytes += event.bytes;
        if (event.deny) {
            denied += 1;
        }
    }
    for (const Alert &alert : engine.alerts) {
        if (!alert.acked) {
            stats.pending += 1;
        }
    }
    stats.deny = denied;
    vector<long long> values;
    for (const Event &event : engine.events) {
        values.push_back(event.bytes);
    }
    sort(values.begin(), values.end());
    if (values.empty()) {
        stats.avg = 0;
        stats.median = 0;
    } else {
        stats.avg = stats.bytes / stats.events;
        stats.median = values[(values.size() - 1) / 2];
    }
    return stats;
}

string format_stats(const Stats &stats) {
    return "OK STATS events=" + to_string(stats.events) +
           " rules=" + to_string(stats.rules) +
           " alerts=" + to_string(stats.alerts) +
           " pending=" + to_string(stats.pending) +
           " bytes=" + to_string(stats.bytes) +
           " avg=" + to_string(stats.avg) +
           " median=" + to_string(stats.median) +
           " deny=" + to_string(stats.deny);
}

void cmd_stats(Engine &engine, const vector<string> &tokens,
               vector<string> &out) {
    if (tokens.size() != 1) {
        out.push_back("ERR SYNTAX");
        return;
    }
    out.push_back(format_stats(collect_stats(engine)));
}
