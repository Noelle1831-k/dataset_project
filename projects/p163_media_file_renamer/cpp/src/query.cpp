#include "app.hpp"

using namespace std;

long long parseBound(const string &token) {
    long long value = 0;
    if (!parseInt(token, value)) {
        throw Reject{"ARG"};
    }
    if (value < 0 || value > SIZE_LIMIT) {
        throw Reject{"RANGE"};
    }
    return value;
}

bool acceptSize(const Media &rec, long long low, long long high) {
    return rec.size >= low && rec.size <= high;
}

vector<string> listFiles(Store &store, const vector<string> &args) {
    requireArity(args, 3);
    const string &kind = args[0];
    if (kind != "ALL" && !validKind(kind)) {
        throw Reject{"KIND"};
    }
    long long low = parseBound(args[1]);
    long long high = parseBound(args[2]);
    if (low > high) {
        throw Reject{"RANGE"};
    }
    vector<Media> pool = byKind(store, kind);
    vector<Media> hits;
    for (size_t i = 0; i < pool.size(); ++i) {
        if (!acceptSize(pool[i], low, high)) {
            continue;
        }
        hits.push_back(pool[i]);
    }
    vector<string> lines;
    lines.push_back("OK LIST " + to_string(hits.size()));
    for (size_t i = 0; i < hits.size(); ++i) {
        const Media &rec = hits[i];
        lines.push_back("FILE " + rec.id + " " + rec.name + " " + rec.kind + " " +
                        to_string(rec.dur) + " " + to_string(rec.size) + " " +
                        to_string(rec.date));
    }
    return lines;
}
