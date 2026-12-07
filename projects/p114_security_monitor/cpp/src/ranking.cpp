#include "app.hpp"

using namespace std;

vector<RankRow> aggregate_sources(const Engine &engine) {
    map<string, RankRow> stats;
    map<string, string> event_sources;
    for (const Event &event : engine.events) {
        event_sources[event.id] = event.src;
        if (stats.count(event.src) == 0) {
            RankRow row{event.src, 0, 0, 0, 0, 0, 0};
            stats[event.src] = row;
        }
        RankRow &row = stats[event.src];
        row.bytes += event.bytes;
        if (event.deny) {
            row.denied += 1;
        }
    }
    for (const Alert &alert : engine.alerts) {
        map<string, string>::const_iterator found =
            event_sources.find(alert.event_id);
        if (found == event_sources.end()) {
            continue;
        }
        const string &source = found->second;
        if (stats.count(source) == 0) {
            continue;
        }
        RankRow &row = stats[source];
        row.alerts += 1;
        row.severity += alert.severity;
        if (!alert.acked) {
            row.pending += 1;
        }
    }
    vector<RankRow> rows;
    for (auto &entry : stats) {
        RankRow row = entry.second;
        row.score = row.bytes / 1000;
        row.score += row.denied * 20;
        row.score += row.pending * 10;
        row.score += row.severity * 25;
        rows.push_back(row);
    }
    return rows;
}

void rank_rows(vector<RankRow> &rows) {
    sort(rows.begin(), rows.end(), [](const RankRow &left,
                                      const RankRow &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.pending != right.pending) {
            return left.pending > right.pending;
        }
        return left.src < right.src;
    });
}

void cmd_rank(Engine &engine, const vector<string> &tokens,
              vector<string> &out) {
    if (tokens.size() != 2) {
        out.push_back("ERR SYNTAX");
        return;
    }
    long long limit = 0;
    if (!parse_integer(tokens[1], 1, 1000000, limit)) {
        out.push_back("ERR ARG");
        return;
    }
    vector<RankRow> rows = aggregate_sources(engine);
    rank_rows(rows);
    size_t count = static_cast<size_t>(limit);
    if (count > rows.size()) {
        count = rows.size();
    }
    out.push_back("OK RANK " + to_string(count));
    for (size_t position = 0; position < count; position += 1) {
        const RankRow &row = rows[position];
        out.push_back("R " + to_string(position + 1) + " " + row.src + " " +
                      to_string(row.score) + " " + to_string(row.alerts) +
                      " " + to_string(row.pending) + " " +
                      to_string(row.bytes));
    }
}
