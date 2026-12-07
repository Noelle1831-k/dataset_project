#include "common.hpp"

using namespace std;

namespace engine {
struct SearchRow {
    Profile profile;
    i64 accepted;
    i64 declined;
    i64 score;
};

static vector<SearchRow> rankedRows(const Registry &registry, const string &role,
                                    const string &field, bool hasField,
                                    const string &city, bool hasCity, i64 minimumYoe) {
    vector<string> keys;
    for (const auto &item : registry.users) keys.push_back(item.first);
    sort(keys.begin(), keys.end());
    vector<SearchRow> matched;
    for (const string &uid : keys) {
        const Profile &profile = registry.users.at(uid);
        if (!profile.active || profile.role != role) continue;
        if (hasField && profile.field != field) continue;
        if (hasCity && profile.city != city) continue;
        if (profile.yoe < minimumYoe) continue;
        const i64 accepted = registry.acceptedFor(uid);
        const i64 declined = registry.declinedFor(uid);
        matched.push_back({profile, accepted, declined, profileScore(profile, accepted, declined)});
    }
    return matched;
}

vector<string> runSearch(const Registry &registry, const Args &args) {
    requireKeys(args, {}, {"role", "field", "city", "minyoe", "top"});
    const string role = decodeEnum(args.has("role") ? args.get("role") : ROLE_PRO,
                                   {ROLE_STUDENT, ROLE_PRO});
    const bool hasField = args.has("field");
    const bool hasCity = args.has("city");
    const string field = hasField ? decodeWord(args.get("field"), 16) : "";
    const string city = hasCity ? decodeWord(args.get("city"), 16) : "";
    const i64 minimumYoe = parseInt(args.has("minyoe") ? args.get("minyoe") : "0", 0, 60);
    const i64 top = parseInt(args.has("top") ? args.get("top") : "5", 1, 20);
    vector<SearchRow> matched = rankedRows(registry, role, field, hasField, city, hasCity, minimumYoe);
    sort(matched.begin(), matched.end(), [](const SearchRow &left, const SearchRow &right) {
        if (left.score != right.score) return left.score > right.score;
        if (left.profile.yoe != right.profile.yoe) return left.profile.yoe > right.profile.yoe;
        return left.profile.id < right.profile.id;
    });
    const size_t returned = min(matched.size(), static_cast<size_t>(top));
    vector<Profile> visible;
    vector<i64> scores;
    vector<string> lines;
    for (size_t index = 0; index < returned; ++index) {
        const SearchRow &row = matched[index];
        visible.push_back(row.profile);
        scores.push_back(row.score);
        lines.push_back("ROW " + profileRow(row.profile, row.accepted, row.declined));
    }
    lines.push_back(searchSummary(static_cast<i64>(matched.size()), static_cast<i64>(returned),
                                 visible, scores));
    return lines;
}
}  // namespace engine
