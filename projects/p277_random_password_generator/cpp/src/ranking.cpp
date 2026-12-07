#include "app.hpp"

using namespace std;

int floor_log2(int value) {
    int bits = 0;
    int current = value;
    while (current > 1) {
        current = current / 2;
        bits += 1;
    }
    return bits;
}

int ranking_capacity(const Profile &profile) {
    int size = pool_size(profile.classes, profile.noambig);
    int bits = floor_log2(size);
    return profile.length * bits + bits;
}

vector<Profile> ranking_top(Store &store, int limit) {
    vector<Profile> entries = store.profiles;
    sort(entries.begin(), entries.end(), [](const Profile &left, const Profile &right) {
        int left_capacity = ranking_capacity(left);
        int right_capacity = ranking_capacity(right);
        if (left_capacity != right_capacity) {
            return left_capacity > right_capacity;
        }
        return left.name < right.name;
    });
    vector<Profile> result;
    for (size_t index = 0; index < entries.size(); index += 1) {
        if (static_cast<int>(result.size()) >= limit) {
            break;
        }
        result.push_back(entries[index]);
    }
    return result;
}
