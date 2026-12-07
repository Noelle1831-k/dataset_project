#include "app.hpp"

using namespace std;

bool isRankKey(const string &key) {
    return key == "size" || key == "dur" || key == "date" || key == "name";
}

bool rankLess(const Media &left, const Media &right, const string &key) {
    if (key == "name") {
        if (left.name != right.name) {
            return left.name < right.name;
        }
    } else if (key == "date") {
        if (left.date != right.date) {
            return left.date < right.date;
        }
    } else if (key == "size") {
        if (left.size != right.size) {
            return left.size > right.size;
        }
    } else {
        if (left.dur != right.dur) {
            return left.dur > right.dur;
        }
    }
    return left.id < right.id;
}

vector<Media> ordered(Store &store, const string &key) {
    vector<Media> pool = sortedItems(store);
    sort(pool.begin(), pool.end(), [key](const Media &left, const Media &right) {
        return rankLess(left, right, key);
    });
    return pool;
}

long long keyValue(const Media &rec, const string &key) {
    if (key == "size") {
        return rec.size;
    }
    if (key == "dur") {
        return rec.dur;
    }
    return rec.date;
}

vector<string> rankList(Store &store, const vector<string> &args) {
    requireArity(args, 2);
    long long want = 0;
    if (!parseInt(args[0], want)) {
        throw Reject{"ARG"};
    }
    if (want < 1 || want > 100) {
        throw Reject{"RANGE"};
    }
    const string &key = args[1];
    if (!isRankKey(key)) {
        throw Reject{"KEY"};
    }
    vector<Media> pool = ordered(store, key);
    size_t take = static_cast<size_t>(want);
    if (take > pool.size()) {
        take = pool.size();
    }
    vector<string> lines;
    lines.push_back("OK RANK " + to_string(take));
    for (size_t pos = 0; pos < take; ++pos) {
        const Media &rec = pool[pos];
        string shown = key == "name" ? rec.name : to_string(keyValue(rec, key));
        lines.push_back("R " + to_string(pos + 1) + " " + rec.id + " " + rec.name + " " + shown);
    }
    return lines;
}
