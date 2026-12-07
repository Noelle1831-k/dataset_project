#include "app.hpp"

using namespace std;

static bool rankBefore(const Task *left, const Task *right) {
    if (left->elapsed != right->elapsed) {
        return left->elapsed > right->elapsed;
    }
    return left->tid < right->tid;
}

vector<Task *> topTasks(Store &store, long long limit) {
    vector<Task *> ordered = storeOrdered(store);
    sort(ordered.begin(), ordered.end(), rankBefore);
    vector<Task *> picked;
    size_t index = 0;
    while (index < ordered.size() && static_cast<long long>(index) < limit) {
        picked.push_back(ordered[index]);
        index += 1;
    }
    return picked;
}

Result runRank(Store &store, const vector<string> &args) {
    if (args.size() != 1) {
        return errResult("ERR ARGS");
    }
    long long limit = 0;
    string err;
    if (!parseRange(args[0], 0, RANK_LIMIT, limit, err)) {
        return errResult(err);
    }
    vector<Task *> picked = topTasks(store, limit);
    string out;
    for (size_t index = 0; index < picked.size(); index += 1) {
        out += "R " + to_string(index + 1) + " " + to_string(picked[index]->tid) +
               " " + to_string(picked[index]->elapsed) + "\n";
    }
    out += "END " + to_string(picked.size());
    return okResult(out);
}
