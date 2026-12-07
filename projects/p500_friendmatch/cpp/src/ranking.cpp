#include "app.hpp"
using namespace std;

int compatibilityScore(const Profile &target, const Profile &candidate,
                       int shared) {
    int score = shared * 50;
    score += sameCityCount(target, candidate) * 20;
    int gap = ageGap(target, candidate);
    if (gap < 20) {
        score += 20 - gap;
    }
    return score;
}

vector<MatchResult> rankMatches(const Store &store, const Profile &target,
                                int limit) {
    vector<MatchResult> rows;
    vector<Profile> profiles = allProfiles(store);
    for (size_t i = 0; i < profiles.size(); ++i) {
        if (profiles[i].id == target.id) {
            continue;
        }
        int shared = commonInterestCount(profiles[i], target.interests);
        int gap = ageGap(target, profiles[i]);
        MatchResult row;
        row.id = profiles[i].id;
        row.score = compatibilityScore(target, profiles[i], shared);
        row.shared = shared;
        row.same_city = sameCityCount(target, profiles[i]);
        row.age_gap = gap;
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), [](const MatchResult &left,
                                      const MatchResult &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.shared != right.shared) {
            return left.shared > right.shared;
        }
        if (left.age_gap != right.age_gap) {
            return left.age_gap < right.age_gap;
        }
        return compareIds(left.id, right.id) < 0;
    });
    if ((int)rows.size() > limit) {
        rows.resize((size_t)limit);
    }
    return rows;
}

void rankSearch(vector<SearchResult> &rows) {
    sort(rows.begin(), rows.end(), [](const SearchResult &left,
                                      const SearchResult &right) {
        if (left.shared != right.shared) {
            return left.shared > right.shared;
        }
        if (left.age != right.age) {
            return left.age < right.age;
        }
        return compareIds(left.id, right.id) < 0;
    });
}
