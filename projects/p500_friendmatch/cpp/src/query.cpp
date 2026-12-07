#include "app.hpp"
using namespace std;

int commonInterestCount(const Profile &profile,
                        const vector<string> &tags) {
    int count = 0;
    for (size_t i = 0; i < tags.size(); ++i) {
        if (containsInterest(profile, tags[i])) {
            count += 1;
        }
    }
    return count;
}

int sameCityCount(const Profile &left, const Profile &right) {
    return left.city == right.city ? 1 : 0;
}

int ageGap(const Profile &left, const Profile &right) {
    int gap = left.age - right.age;
    return gap < 0 ? -gap : gap;
}

vector<SearchResult> searchCandidates(const Store &store,
                                       const vector<string> &tags,
                                       int min_age, int max_age) {
    vector<SearchResult> results;
    vector<Profile> profiles = allProfiles(store);
    for (size_t i = 0; i < profiles.size(); ++i) {
        if (profiles[i].age < min_age || profiles[i].age > max_age) {
            continue;
        }
        int shared = commonInterestCount(profiles[i], tags);
        if (shared == 0) {
            continue;
        }
        SearchResult row;
        row.id = profiles[i].id;
        row.age = profiles[i].age;
        row.city = profiles[i].city;
        row.shared = shared;
        results.push_back(row);
    }
    return results;
}
