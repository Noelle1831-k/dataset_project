#include "app.hpp"

using namespace std;

vector<Record> gather(Store &store, const string &project) {
    vector<Record> pool;
    vector<int> ids = store_ids(store);
    for (size_t i = 0; i < ids.size(); ++i) {
        Record *rec = store_get(store, ids[i]);
        if (project != "*" && rec->project != project) {
            continue;
        }
        pool.push_back(*rec);
    }
    return pool;
}

long long median_weight(vector<long long> weights) {
    size_t total = weights.size();
    if (total == 0) {
        return 0;
    }
    size_t middle = total / 2;
    if (total % 2 == 1) {
        return weights[middle];
    }
    return (weights[middle - 1] + weights[middle]) / 2;
}

vector<string> cmd_stats(Store &store, const vector<string> &tokens) {
    vector<string> lines;
    if (tokens.size() != 2) {
        lines.push_back("ERR ARG");
        return lines;
    }
    const string &project = tokens[1];
    if (project != "*" && !valid_slug(project, 32)) {
        lines.push_back("ERR PROJ");
        return lines;
    }
    vector<Record> pool = gather(store, project);
    long long opened = 0;
    long long resolved = 0;
    long long sumw = 0;
    long long maxw = 0;
    long long tagged = 0;
    vector<long long> weights;
    for (size_t i = 0; i < pool.size(); ++i) {
        const Record &rec = pool[i];
        long long weight = severity_weight(rec.sev);
        sumw += weight;
        if (weight > maxw) {
            maxw = weight;
        }
        if (rec.tags.size() > 0) {
            tagged += 1;
        }
        weights.push_back(weight);
        if (rec.status == "open") {
            opened += 1;
        } else {
            resolved += 1;
        }
    }
    long long total = static_cast<long long>(pool.size());
    long long meanw = 0;
    if (total > 0) {
        meanw = sumw / total;
    }
    sort(weights.begin(), weights.end());
    long long medianw = median_weight(weights);
    char buffer[256];
    snprintf(buffer, sizeof(buffer), "STATS %lld %lld %lld %lld %lld %lld %lld %lld", total, opened,
             resolved, sumw, meanw, medianw, maxw, tagged);
    lines.push_back(string(buffer));
    const Record *top = best_record(pool);
    if (top == NULL) {
        lines.push_back("TOP -1 0");
    } else {
        snprintf(buffer, sizeof(buffer), "TOP %d %d", top->id, record_score(*top));
        lines.push_back(string(buffer));
    }
    vector<string> names;
    for (size_t i = 0; i < pool.size(); ++i) {
        bool seen = false;
        for (size_t j = 0; j < names.size(); ++j) {
            if (names[j] == pool[i].project) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            names.push_back(pool[i].project);
        }
    }
    sort(names.begin(), names.end());
    for (size_t i = 0; i < names.size(); ++i) {
        long long count = 0;
        long long open_count = 0;
        for (size_t j = 0; j < pool.size(); ++j) {
            if (pool[j].project != names[i]) {
                continue;
            }
            count += 1;
            if (pool[j].status == "open") {
                open_count += 1;
            }
        }
        snprintf(buffer, sizeof(buffer), "P %s %lld %lld", names[i].c_str(), count, open_count);
        lines.push_back(string(buffer));
    }
    return lines;
}
