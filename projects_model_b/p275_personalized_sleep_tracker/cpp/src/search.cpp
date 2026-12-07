#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
int uidOrder(const User &left, const User &right) {
    if (left.uid < right.uid) return -1;
    return left.uid > right.uid ? 1 : 0;
}

int sortValue(const User &user, const string &key) {
    if (key == "score") return domScore(user);
    if (key == "quality") return user.quality;
    return domDuration(user.bed, user.wake);
}

vector<User> rankedUsers(const vector<User> &source, const string &key, bool descending) {
    vector<User> copy = source;
    sort(copy.begin(), copy.end(), [&](const User &left, const User &right) {
        if (key == "user") {
            const int order = uidOrder(left, right);
            return descending ? order > 0 : order < 0;
        }
        int difference = sortValue(left, key) - sortValue(right, key);
        if (descending) difference = -difference;
        return difference != 0 ? difference < 0 : uidOrder(left, right) < 0;
    });
    return copy;
}
}

vector<string> engine::srchQuery(const Registry &registry, const Parsed &parsed) {
    lexRequire(parsed, {}, {"user", "scope", "sort", "order", "limit", "min_quality", "max_caffeine"});
    if (parsed.has("user")) {
        if (parsed.has("scope") || parsed.pairs.size() != 1) throw ProtoError("ERR SYNTAX");
        const string uid = lexUser(parsed.pairs.at("user"));
        const User *user = registry.find(uid);
        if (user == nullptr) throw ProtoError("ERR NOT_FOUND");
        return {"USER user=" + uid + " bed=" + domEncodeHhmm(user->bed) +
                " wake=" + domEncodeHhmm(user->wake) + " goal=" + to_string(user->goal) +
                " logs=" + to_string(user->logs) + " score=" + to_string(domScore(*user)) +
                " duration=" + to_string(domDuration(user->bed, user->wake)) +
                " quality=" + to_string(user->quality) + " caffeine=" + to_string(user->caffeine) +
                " exercise=" + to_string(user->exercise) + " advice=" + domAdvice(*user)};
    }
    if (!parsed.has("scope") || parsed.pairs.at("scope") != "all") throw ProtoError("ERR SYNTAX");
    const string sortKey = parsed.has("sort") ? parsed.pairs.at("sort") : "score";
    const string order = parsed.has("order") ? parsed.pairs.at("order") : "desc";
    if ((sortKey != "score" && sortKey != "quality" && sortKey != "duration" && sortKey != "user") ||
        (order != "asc" && order != "desc")) throw ProtoError("ERR FIELD");
    const int limit = static_cast<int>(lexRangeInt(parsed.has("limit") ? parsed.pairs.at("limit") : "10", 1, 50));
    const int minQuality = static_cast<int>(lexRangeInt(parsed.has("min_quality") ? parsed.pairs.at("min_quality") : "0", 0, 100));
    const int maxCaffeine = static_cast<int>(lexRangeInt(parsed.has("max_caffeine") ? parsed.pairs.at("max_caffeine") : "10", 0, 10));
    vector<User> selected;
    for (const auto &item : registry.users()) {
        if (item.second.quality >= minQuality && item.second.caffeine <= maxCaffeine) {
            selected.push_back(item.second);
        }
    }
    if (selected.empty()) throw ProtoError("ERR EMPTY");
    const vector<User> ranked = rankedUsers(selected, sortKey, order == "desc");
    const int shown = min(limit, static_cast<int>(ranked.size()));
    vector<string> lines = {"QUERY count=" + to_string(shown)};
    for (int index = 0; index < shown; ++index) {
        const User &user = ranked[static_cast<size_t>(index)];
        lines.push_back("RANK " + to_string(index + 1) + " user=" + user.uid +
                        " score=" + to_string(domScore(user)) + " quality=" + to_string(user.quality) +
                        " duration=" + to_string(domDuration(user.bed, user.wake)));
    }
    return lines;
}
