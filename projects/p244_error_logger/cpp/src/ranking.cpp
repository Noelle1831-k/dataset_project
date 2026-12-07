#include "app.hpp"

using namespace std;

int record_score(const Record &rec) {
    int weight = severity_weight(rec.sev);
    int base = weight * 100;
    if (rec.status == "open") {
        base += 50;
    }
    int tags = static_cast<int>(rec.tags.size());
    if (tags > 5) {
        tags = 5;
    }
    base += tags * 10;
    return base;
}

bool better_record(const Record &left, const Record &right) {
    int score_left = record_score(left);
    int score_right = record_score(right);
    if (score_left != score_right) {
        return score_left > score_right;
    }
    if (left.ts != right.ts) {
        return left.ts > right.ts;
    }
    return left.id < right.id;
}

vector<Record> sort_records(vector<Record> pool) {
    vector<Record> ordered = pool;
    sort(ordered.begin(), ordered.end(), better_record);
    return ordered;
}

const Record *best_record(const vector<Record> &pool) {
    if (pool.empty()) {
        return NULL;
    }
    size_t best = 0;
    for (size_t i = 1; i < pool.size(); ++i) {
        if (better_record(pool[i], pool[best])) {
            best = i;
        }
    }
    return &pool[best];
}

vector<string> cmd_rank(Store &store, const vector<string> &tokens) {
    vector<string> lines;
    if (tokens.size() != 3) {
        lines.push_back("ERR ARG");
        return lines;
    }
    const string &project = tokens[1];
    if (project != "*" && !valid_slug(project, 32)) {
        lines.push_back("ERR PROJ");
        return lines;
    }
    int limit = 0;
    if (!parse_pos_id(tokens[2], limit) || limit > 1000) {
        lines.push_back("ERR ARG");
        return lines;
    }
    vector<Record> pool;
    vector<int> ids = store_ids(store);
    for (size_t i = 0; i < ids.size(); ++i) {
        Record *rec = store_get(store, ids[i]);
        if (project != "*" && rec->project != project) {
            continue;
        }
        pool.push_back(*rec);
    }
    vector<Record> ordered = sort_records(pool);
    size_t shown = ordered.size();
    if (shown > static_cast<size_t>(limit)) {
        shown = static_cast<size_t>(limit);
    }
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "RANK %d", static_cast<int>(shown));
    lines.push_back(string(buffer));
    for (size_t i = 0; i < shown; ++i) {
        snprintf(buffer, sizeof(buffer), "%d %d %d", static_cast<int>(i) + 1, ordered[i].id,
                 record_score(ordered[i]));
        lines.push_back(string(buffer));
    }
    return lines;
}
