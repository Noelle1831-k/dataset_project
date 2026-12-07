#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool compareText(const string &left, const string &right) {
    return left < right;
}

}  // namespace

vector<Entry> engine::srch_filter(const Registry &registry, const string &user,
                                  optional<int> state, i64 minimum,
                                  const string &sortKey, bool descending) {
    vector<Entry> rows;
    for (const Entry &entry : registry.entriesFor(user)) {
        if (state.has_value() && entry.status != state.value()) {
            continue;
        }
        if (entry.pages < minimum) {
            continue;
        }
        rows.push_back(entry);
    }
    sort(rows.begin(), rows.end(), [&](const Entry &left, const Entry &right) {
        if (sortKey == "title") {
            if (left.title != right.title) {
                return descending ? left.title > right.title : left.title < right.title;
            }
        } else if (sortKey == "progress") {
            i64 leftPct = dom_entry_pct(left);
            i64 rightPct = dom_entry_pct(right);
            if (leftPct != rightPct) {
                return descending ? leftPct > rightPct : leftPct < rightPct;
            }
            if (left.pages != right.pages) {
                return descending ? left.pages > right.pages : left.pages < right.pages;
            }
        } else if (left.book != right.book) {
            return descending ? left.book > right.book : left.book < right.book;
        }
        return compareText(left.book, right.book);
    });
    return rows;
}

vector<pair<Profile, UserStats>> engine::srch_leaderboard(const Registry &registry,
                                                          i64 top) {
    vector<pair<Profile, UserStats>> rows;
    for (const Profile &profile : registry.allProfiles()) {
        rows.emplace_back(profile, met_user_stats(registry, profile.user));
    }
    sort(rows.begin(), rows.end(), [](const pair<Profile, UserStats> &left,
                                      const pair<Profile, UserStats> &right) {
        if (left.second.score != right.second.score) {
            return left.second.score > right.second.score;
        }
        if (left.second.read != right.second.read) {
            return left.second.read > right.second.read;
        }
        return left.first.user < right.first.user;
    });
    if (top >= 0 && static_cast<i64>(rows.size()) > top) {
        rows.resize(static_cast<size_t>(top));
    }
    return rows;
}
