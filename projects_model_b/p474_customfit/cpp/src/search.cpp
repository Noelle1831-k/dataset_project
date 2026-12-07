#include "common.hpp"

using namespace std;

namespace engine {
namespace {
bool known_keys(const Args &args, const vector<string> &allowed) {
    for (const auto &item : args) {
        if (find(allowed.begin(), allowed.end(), item.first) == allowed.end()) {
            return false;
        }
    }
    return true;
}

string state_of(const User &user) {
    if (!user.plan.exists) return "NONE";
    return user.plan.revision == user.revision ? "ACTIVE" : "STALE";
}

i64 metric_value(const User &user, const string &key) {
    if (key == "adherence") return user.adherence;
    if (!user.plan.exists) return 0;
    if (key == "load") return user.plan.total_load;
    return user.plan.weekly_minutes;
}
} // namespace

vector<string> filter_users(const Registry &registry, const Args &args) {
    const vector<string> allowed = {"level", "goal", "days", "equipment",
                                    "min_adherence", "sort", "order", "limit"};
    if (!known_keys(args, allowed)) return {"ERR FIELD"};
    map<string, i64> numbers;
    map<string, string> words;
    struct Check { const char *name; i64 low; i64 high; };
    const Check checks[] = {{"level", 1, 5}, {"days", 2, 7},
                            {"min_adherence", 0, 100}, {"limit", 1, 20}};
    for (const Check &check : checks) {
        auto found = args.find(check.name);
        if (found == args.end()) continue;
        i64 value = 0;
        if (!parse_int(found->second, check.low, check.high, value)) return {"ERR VALUE"};
        numbers[check.name] = value;
    }
    for (const string &field : {"goal", "equipment"}) {
        auto found = args.find(field);
        if (found == args.end()) continue;
        string value;
        const vector<string> &choices = field == "goal" ? GOALS : EQUIPMENTS;
        if (!parse_choice(found->second, choices, value)) return {"ERR VALUE"};
        words[field] = value;
    }
    string sort_key = "id";
    if (args.count("sort") && !parse_choice(args.at("sort"), SORT_KEYS, sort_key)) {
        return {"ERR VALUE"};
    }
    string order = "asc";
    if (args.count("order") && !parse_choice(args.at("order"), {"asc", "desc"}, order)) {
        return {"ERR VALUE"};
    }
    const i64 limit = numbers.count("limit") ? numbers["limit"] : 20;

    vector<const User *> matched;
    for (const User *user : registry.values()) {
        if (numbers.count("level") && user->level != numbers["level"]) continue;
        if (numbers.count("days") && user->days != numbers["days"]) continue;
        if (numbers.count("min_adherence") && user->adherence < numbers["min_adherence"]) continue;
        if (words.count("goal") && user->goal != words["goal"]) continue;
        if (words.count("equipment") && user->equipment != words["equipment"]) continue;
        matched.push_back(user);
    }
    stable_sort(matched.begin(), matched.end(), [](const User *left, const User *right) {
        return left->user_id < right->user_id;
    });
    if (sort_key != "id") {
        stable_sort(matched.begin(), matched.end(), [&](const User *left, const User *right) {
            const i64 a = metric_value(*left, sort_key);
            const i64 b = metric_value(*right, sort_key);
            if (a == b) return false;
            return order == "desc" ? a > b : a < b;
        });
    } else if (order == "desc") {
        stable_sort(matched.begin(), matched.end(), [](const User *left, const User *right) {
            return left->user_id > right->user_id;
        });
    }
    vector<string> lines;
    lines.push_back("OK FILTER count=" + to_string(matched.size()));
    const size_t shown = min(matched.size(), static_cast<size_t>(limit));
    for (size_t i = 0; i < shown; ++i) {
        const User &user = *matched[i];
        const string plan_id = user.plan.exists ? user.plan.plan_id : "none";
        lines.push_back("FILTER id=" + user.user_id + " level=" + to_string(user.level) +
                        " goal=" + user.goal + " days=" + to_string(user.days) +
                        " minutes=" + to_string(user.minutes) + " equipment=" +
                        user.equipment + " adherence=" + to_string(user.adherence) +
                        " plan=" + plan_id + " state=" + state_of(user));
    }
    return lines;
}

vector<string> leaderboard(const Registry &registry, const Args &args) {
    const vector<string> allowed = {"metric", "top"};
    if (!known_keys(args, allowed)) return {"ERR FIELD"};
    if (!args.count("metric") || !args.count("top")) return {"ERR VALUE"};
    string metric;
    const vector<string> metrics = {"adherence", "load", "weekly"};
    if (!parse_choice(args.at("metric"), metrics, metric)) return {"ERR VALUE"};
    i64 top = 0;
    if (!parse_int(args.at("top"), 1, 20, top)) return {"ERR VALUE"};
    vector<const User *> ranked = registry.values();
    sort(ranked.begin(), ranked.end(), [&](const User *left, const User *right) {
        const i64 a = metric_value(*left, metric);
        const i64 b = metric_value(*right, metric);
        if (a != b) return a > b;
        return left->user_id < right->user_id;
    });
    const size_t count = min(ranked.size(), static_cast<size_t>(top));
    vector<string> lines;
    lines.push_back("OK LEADERBOARD metric=" + metric + " count=" + to_string(count));
    for (size_t i = 0; i < count; ++i) {
        lines.push_back("RANK " + to_string(i + 1) + " id=" + ranked[i]->user_id +
                        " value=" + to_string(metric_value(*ranked[i], metric)));
    }
    return lines;
}
} // namespace engine
