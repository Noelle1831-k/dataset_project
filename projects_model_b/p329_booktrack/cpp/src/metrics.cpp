#include "common.hpp"

using namespace std;
using namespace engine;

UserStats engine::met_user_stats(const Registry &registry, const string &user) {
    UserStats stats;
    const Profile *profile = registry.findProfile(user);
    if (profile == nullptr) {
        return stats;
    }
    auto entries = registry.entriesFor(user);
    for (const Entry &entry : entries) {
        stats.pages += entry.pages;
        stats.total += entry.total;
        if (entry.status == 2) {
            stats.read += 1;
        } else if (entry.status == 1) {
            stats.reading += 1;
        } else {
            stats.want += 1;
        }
    }
    stats.books = static_cast<i64>(entries.size());
    stats.pct = stats.total > 0 ? (stats.pages * 100) / stats.total : 0;
    stats.goalPct = (stats.pages * 100) / profile->goal;
    stats.mean = stats.books > 0 ? stats.pages / stats.books : 0;
    if (stats.books > 0) {
        vector<i64> pages;
        for (const Entry &entry : entries) {
            pages.push_back(entry.pages);
        }
        sort(pages.begin(), pages.end());
        size_t middle = pages.size() / 2;
        if (pages.size() % 2 == 1) {
            stats.median = pages[middle];
        } else {
            stats.median = (pages[middle - 1] + pages[middle]) / 2;
        }
    }
    stats.score = stats.pages * 100 + stats.read * 20 + stats.goalPct;
    return stats;
}

string engine::met_render_user(const string &user, const UserStats &stats) {
    return "OK REPORT user=" + user + " books=" + to_string(stats.books) +
           " read=" + to_string(stats.read) + " reading=" + to_string(stats.reading) +
           " want=" + to_string(stats.want) + " pages=" + to_string(stats.pages) +
           " total=" + to_string(stats.total) + " pct=" + to_string(stats.pct) +
           " goal_pct=" + to_string(stats.goalPct) + " mean=" + to_string(stats.mean) +
           " median=" + to_string(stats.median) + " score=" + to_string(stats.score);
}

string engine::met_render_row(const Entry &entry) {
    return "ROW book=" + entry.book + " title=" + entry.title +
           " state=" + dom_status_name(entry.status) + " progress=" +
           to_string(entry.pages) + "/" + to_string(entry.total) +
           " pct=" + to_string(dom_entry_pct(entry));
}

string engine::met_render_rank(i64 rank, const Profile &profile,
                               const UserStats &stats) {
    return "RANK rank=" + to_string(rank) + " user=" + profile.user +
           " books=" + to_string(stats.books) + " pages=" + to_string(stats.pages) +
           " read=" + to_string(stats.read) + " score=" + to_string(stats.score);
}
