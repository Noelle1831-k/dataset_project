#include "app.hpp"
#include <set>
using namespace std;

string computeStats(const Store &store) {
    vector<Profile> profiles = allProfiles(store);
    int users = (int)profiles.size();
    if (users == 0) {
        return "STATS users=0 avg_age=0 avg_interests=0 cities=0 "
               "top_interest=- top_count=0";
    }
    int total_age = 0;
    int total_interests = 0;
    set<string> cities;
    for (size_t i = 0; i < profiles.size(); ++i) {
        total_age += profiles[i].age;
        total_interests += (int)profiles[i].interests.size();
        cities.insert(profiles[i].city);
    }
    string top_interest = "-";
    int top_count = 0;
    for (size_t i = 0; i < profiles.size(); ++i) {
        for (size_t j = 0; j < profiles[i].interests.size(); ++j) {
            string tag = profiles[i].interests[j];
            int count = 0;
            for (size_t k = 0; k < profiles.size(); ++k) {
                if (containsInterest(profiles[k], tag)) {
                    count += 1;
                }
            }
            if (count > top_count ||
                (count == top_count &&
                 (top_interest == "-" || tag < top_interest))) {
                top_interest = tag;
                top_count = count;
            }
        }
    }
    string line = "STATS users=" + to_string(users);
    line += " avg_age=" + to_string(total_age / users);
    line += " avg_interests=" + to_string(total_interests / users);
    line += " cities=" + to_string((int)cities.size());
    line += " top_interest=" + top_interest;
    line += " top_count=" + to_string(top_count);
    return line;
}
