#include "app.hpp"

using namespace std;

struct RankRow {
    int score;
    string ds_id;
};

static bool rank_before(const RankRow &left, const RankRow &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    return left.ds_id < right.ds_id;
}

vector<string> nearest(Store &store, const string &ds_id, int limit, const string &metric) {
    Dataset *source = store.get(ds_id);
    vector<RankRow> rows;
    for (const string &other_id : store.sorted_ids()) {
        if (other_id == ds_id) {
            continue;
        }
        RankRow row;
        row.score = sim_score(*source, *store.get(other_id), metric);
        row.ds_id = other_id;
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), rank_before);
    int count = limit;
    if (count > (int)rows.size()) {
        count = (int)rows.size();
    }
    vector<string> lines;
    lines.push_back("NEAR " + to_string(count));
    for (int index = 0; index < count; index += 1) {
        lines.push_back("RANK " + to_string(index + 1) + " " + rows[index].ds_id + " " +
                        to_string(rows[index].score));
    }
    return lines;
}

vector<string> do_near(Store &store, const vector<string> &args) {
    if (args.size() != 3) {
        vector<string> lines;
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    string ds_id = args[0];
    if (!is_valid_id(ds_id)) {
        vector<string> lines;
        lines.push_back("ERR ARG");
        return lines;
    }
    long long limit = 0;
    if (!parse_uint(args[1], &limit) || limit < 1 || limit > MAX_K) {
        vector<string> lines;
        lines.push_back("ERR ARG");
        return lines;
    }
    string metric = parse_metric(args[2]);
    if (metric.empty()) {
        vector<string> lines;
        lines.push_back("ERR ARG");
        return lines;
    }
    if (store.get(ds_id) == nullptr) {
        vector<string> lines;
        lines.push_back("ERR NOENT");
        return lines;
    }
    return nearest(store, ds_id, (int)limit, metric);
}
