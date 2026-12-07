#include "common.hpp"
using namespace std;
namespace engine {
vector<string> filter_items(const Registry& registry, const vector<string>& args) {
    if (args.size() != 3) {
        return {"ERR BAD_ARG"};
    }
    i64 threshold = 0;
    if (!parse_bound(args[2], 0, 100, threshold) ||
        (args[0] != "*" && !medium_ok(args[0]))) {
        return {"ERR BAD_ARG"};
    }
    vector<Item> found;
    for (const Item& item : registry.all()) {
        if (args[0] != "*" && item.medium != args[0]) {
            continue;
        }
        if (args[1] != "*" && item.culture != args[1]) {
            continue;
        }
        if (item.score < threshold) {
            continue;
        }
        found.push_back(item);
    }
    if (found.empty()) {
        return {"EMPTY"};
    }
    sort(found.begin(), found.end(), [](const Item& left, const Item& right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.id < right.id;
    });
    vector<string> lines;
    for (const Item& item : found) {
        lines.push_back(item.line());
    }
    return lines;
}

vector<string> leaderboard(const Registry& registry, const vector<string>& args) {
    i64 limit = 0;
    if (args.size() != 1 || !parse_bound(args[0], 1, 100, limit)) {
        return {"ERR BAD_ARG"};
    }
    vector<Item> ranked = registry.all();
    if (ranked.empty()) {
        return {"EMPTY"};
    }
    sort(ranked.begin(), ranked.end(), [](const Item& left, const Item& right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.year != right.year) {
            return left.year < right.year;
        }
        return left.id < right.id;
    });
    vector<string> lines;
    i64 take = min<i64>(limit, static_cast<i64>(ranked.size()));
    for (i64 index = 0; index < take; ++index) {
        const Item& item = ranked[static_cast<size_t>(index)];
        lines.push_back("RANK " + to_string(index + 1) + "|" + item.id + "|" +
            to_string(item.score));
    }
    return lines;
}
}
