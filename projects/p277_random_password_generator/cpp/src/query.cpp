#include "app.hpp"

using namespace std;

bool query_matches(const Profile &profile, const string &mode) {
    if (mode == "all") {
        return true;
    }
    if (mode == "clean") {
        return profile.noambig == 1;
    }
    int bit = 0;
    if (mode == "u") {
        bit = 1;
    } else if (mode == "l") {
        bit = 2;
    } else if (mode == "d") {
        bit = 4;
    } else if (mode == "s") {
        bit = 8;
    }
    return bit != 0 && (profile.classes & bit) != 0;
}

vector<Profile> query_filtered(Store &store, const string &mode) {
    vector<Profile> selected;
    for (size_t index = 0; index < store.profiles.size(); index += 1) {
        if (query_matches(store.profiles[index], mode)) {
            selected.push_back(store.profiles[index]);
        }
    }
    sort(selected.begin(), selected.end(), [](const Profile &left, const Profile &right) {
        return left.name < right.name;
    });
    return selected;
}

string format_item(const Profile &profile) {
    return "ITEM " + profile.name + " " + to_string(profile.length) + " " +
           classes_text(profile.classes) + " " + to_string(profile.noambig);
}
