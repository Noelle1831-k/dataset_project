#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool valid_filter_keys(const Args &args) {
    for (const auto &entry : args) {
        const string &key = entry.first;
        if (key != "min_score" && key != "max_score" && key != "sort" &&
            key != "order" && key != "limit") {
            return false;
        }
    }
    return true;
}

bool name_ascending(const Team *left, const Team *right) {
    return left->team < right->team;
}
}  // namespace

vector<string> engine::run_filter(const Registry &registry, const Args &args) {
    if (!valid_filter_keys(args)) {
        return vector<string>{"ERR ARG"};
    }
    const string low_text = args.count("min_score") ? args.at("min_score") : "0";
    const string high_text = args.count("max_score") ? args.at("max_score") : to_string(MAX_SCORE);
    const string limit_text = args.count("limit") ? args.at("limit") : to_string(MAX_TEAMS);
    const string sort_key = args.count("sort") ? args.at("sort") : "name";
    const string order = args.count("order") ? args.at("order") : "asc";
    i64 low = 0;
    i64 high = 0;
    i64 limit = 0;
    if (!parse_int(low_text, 0, MAX_SCORE, low) ||
        !parse_int(high_text, 0, MAX_SCORE, high) ||
        !parse_int(limit_text, 0, static_cast<i64>(MAX_TEAMS), limit)) {
        return vector<string>{"ERR ARG"};
    }
    if (low > high) {
        return vector<string>{"ERR ARG"};
    }
    if (sort_key != "name" && sort_key != "score" && sort_key != "ticks") {
        return vector<string>{"ERR ARG"};
    }
    if (order != "asc" && order != "desc") {
        return vector<string>{"ERR ARG"};
    }
    vector<const Team *> rows = registry.all_teams();
    rows.erase(remove_if(rows.begin(), rows.end(), [low, high](const Team *team) {
        return team->score < low || team->score > high;
    }), rows.end());
    if (sort_key == "name") {
        sort(rows.begin(), rows.end(), name_ascending);
        if (order == "desc") {
            reverse(rows.begin(), rows.end());
        }
    } else {
        sort(rows.begin(), rows.end(), [sort_key, order](const Team *left, const Team *right) {
            const i64 left_value = sort_key == "score" ? left->score : left->ticks;
            const i64 right_value = sort_key == "score" ? right->score : right->ticks;
            if (left_value != right_value) {
                return order == "asc" ? left_value < right_value : left_value > right_value;
            }
            return left->team < right->team;
        });
    }
    const size_t visible = static_cast<size_t>(min(limit, static_cast<i64>(rows.size())));
    vector<string> lines;
    for (size_t index = 0; index < visible; ++index) {
        const Team *team = rows[index];
        lines.push_back("TEAM team=" + team->team + " score=" + to_string(team->score) +
                        " ticks=" + to_string(team->ticks) + " updates=" +
                        to_string(team->updates));
    }
    lines.push_back("FILTER count=" + to_string(visible));
    return lines;
}

vector<string> engine::run_leaderboard(const Registry &registry, const Args &args) {
    for (const auto &entry : args) {
        if (entry.first != "top") {
            return vector<string>{"ERR ARG"};
        }
    }
    const string top_text = args.count("top") ? args.at("top") : "3";
    i64 top = 0;
    if (!parse_int(top_text, 1, static_cast<i64>(MAX_TEAMS), top)) {
        return vector<string>{"ERR ARG"};
    }
    vector<const Team *> rows = registry.all_teams();
    sort(rows.begin(), rows.end(), [](const Team *left, const Team *right) {
        if (left->score != right->score) {
            return left->score > right->score;
        }
        if (left->ticks != right->ticks) {
            return left->ticks > right->ticks;
        }
        return left->team < right->team;
    });
    const size_t visible = static_cast<size_t>(min(top, static_cast<i64>(rows.size())));
    vector<string> lines;
    for (size_t index = 0; index < visible; ++index) {
        const Team *team = rows[index];
        lines.push_back("RANK rank=" + to_string(index + 1) + " team=" + team->team +
                        " score=" + to_string(team->score) + " ticks=" + to_string(team->ticks));
    }
    lines.push_back("LEADERBOARD count=" + to_string(visible));
    return lines;
}
