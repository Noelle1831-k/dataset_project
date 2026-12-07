#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

struct FilterMatch {
    int sortScore;
    string exId;
};

bool matchOrder(const FilterMatch &left, const FilterMatch &right) {
    if (left.sortScore != right.sortScore) {
        return left.sortScore < right.sortScore;
    }
    return lessText(left.exId, right.exId);
}

bool userOrder(const User *left, const User *right) {
    if (left->totalLoad != right->totalLoad) {
        return left->totalLoad > right->totalLoad;
    }
    if (left->sessions != right->sessions) {
        return left->sessions > right->sessions;
    }
    return lessText(left->uid, right->uid);
}

} // namespace

vector<string> engine::filterCatalog(const string &goalToken,
                                     const string &levelToken,
                                     const string &equipToken) {
    string goal = validateGoal(goalToken);
    i64 level = decodeInt(levelToken, "level");
    int safeLevel = validateLevel(level);
    i64 equipment = decodeInt(equipToken, "equip");
    int safeEquipment = validateEquipment(equipment);
    vector<FilterMatch> matches;
    for (const Exercise &item : exerciseCatalog()) {
        if (find(item.goals.begin(), item.goals.end(), goal) == item.goals.end()) {
            continue;
        }
        if ((item.equipment & safeEquipment) != item.equipment) {
            continue;
        }
        if (item.intensity > safeLevel) {
            continue;
        }
        int score = item.intensity * 10 + (7 - goalRank(goal, item.muscle)) * 4;
        matches.push_back({-score, item.exId});
    }
    sort(matches.begin(), matches.end(), matchOrder);
    if (matches.empty()) {
        return {"FILTER 0"};
    }
    string joined;
    for (size_t index = 0; index < matches.size(); index += 1) {
        if (index != 0) {
            joined += ",";
        }
        joined += matches[index].exId;
    }
    return {"FILTER " + to_string(matches.size()) + " " + joined};
}

vector<string> engine::leaderboard(const UserRegistry &registry,
                                   const string &countToken) {
    i64 limit = decodeInt(countToken, "k", true, 1, true, 20);
    if (registry.count() == 0) {
        throw EngineError(Status::Empty, "EMPTY", "users");
    }
    vector<const User *> users;
    for (const auto &pair : registry.users()) {
        users.push_back(&pair.second);
    }
    sort(users.begin(), users.end(), userOrder);
    size_t shown = static_cast<size_t>(min<i64>(limit, static_cast<i64>(users.size())));
    vector<string> lines{"LEADERBOARD " + to_string(shown)};
    for (size_t index = 0; index < shown; index += 1) {
        const User *user = users[index];
        lines.push_back("RANK " + to_string(index + 1) + " " + user->uid + " "
                        + to_string(user->totalLoad) + " " + to_string(user->sessions));
    }
    return lines;
}
