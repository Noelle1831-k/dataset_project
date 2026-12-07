#include "app.hpp"

#include <algorithm>

using namespace std;

static bool byScore(const Record &left, const Record &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.name != right.name) {
        return left.name < right.name;
    }
    return left.id < right.id;
}

static bool byName(const Record &left, const Record &right) {
    if (left.name != right.name) {
        return left.name < right.name;
    }
    if (left.score != right.score) {
        return left.score > right.score;
    }
    return left.id < right.id;
}

vector<string> rankRecords(const Store &store, const vector<string> &args) {
    if (args.size() != 2) {
        return {"ERR ARGS"};
    }
    if (args[0] != "score" && args[0] != "name") {
        return {"ERR ARGS"};
    }
    long long parsed = 0;
    if (!parseInteger(args[1], parsed) || parsed < 1 || parsed > 10000) {
        return {"ERR VALUE"};
    }
    int k = static_cast<int>(parsed);
    vector<Record> records = store.allRecords();
    if (args[0] == "score") {
        sort(records.begin(), records.end(), byScore);
    } else {
        sort(records.begin(), records.end(), byName);
    }
    size_t limit = records.size() < static_cast<size_t>(k) ? records.size() : static_cast<size_t>(k);
    vector<string> lines;
    for (size_t index = 0; index < limit; ++index) {
        const Record &record = records[index];
        lines.push_back("RANK " + to_string(index + 1) + " " + to_string(record.id) + " " +
            record.name + " " + to_string(record.score));
    }
    lines.push_back("COUNT " + to_string(limit));
    return lines;
}
