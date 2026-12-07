#include "app.hpp"

using namespace std;

struct Row {
    string id;
    long long score;
    long long time;
};

static bool row_less(const Row &left, const Row &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.time != right.time) {
        return left.time < right.time;
    }
    return left.id < right.id;
}

static vector<Row> ranked_rows(Garage &garage) {
    map<string, pair<long long, long long> > table;
    vector<string> order;
    for (size_t i = 0; i < garage.races.size(); ++i) {
        const RaceEntry &entry = garage.races[i];
        map<string, pair<long long, long long> >::iterator it =
            table.find(entry.id);
        if (it == table.end()) {
            table[entry.id] = make_pair(entry.score, entry.time);
            order.push_back(entry.id);
            continue;
        }
        if (entry.score > it->second.first) {
            it->second.first = entry.score;
            it->second.second = entry.time;
        } else if (entry.score == it->second.first &&
                   entry.time < it->second.second) {
            it->second.second = entry.time;
        }
    }
    vector<Row> rows;
    for (size_t i = 0; i < order.size(); ++i) {
        Row row;
        row.id = order[i];
        row.score = table[order[i]].first;
        row.time = table[order[i]].second;
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), row_less);
    return rows;
}

string cmd_rank(Garage &garage, const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR BAD_ARG";
    }
    long long k = 0;
    if (!parse_int(args[0], k)) {
        return "ERR BAD_ARG";
    }
    if (!in_range(k, 1, 50)) {
        return "ERR BAD_ARG";
    }
    vector<Row> rows = ranked_rows(garage);
    long long limit = k;
    if (limit > static_cast<long long>(rows.size())) {
        limit = static_cast<long long>(rows.size());
    }
    vector<string> lines;
    long long index = 0;
    while (index < limit) {
        const Row &row = rows[static_cast<size_t>(index)];
        lines.push_back(to_string(index + 1) + " " + row.id + " " +
                        to_string(row.score) + " " + to_string(row.time));
        index += 1;
    }
    lines.push_back("END RANK " + to_string(limit));
    string out;
    for (size_t i = 0; i < lines.size(); ++i) {
        if (i > 0) {
            out += "\n";
        }
        out += lines[i];
    }
    return out;
}
