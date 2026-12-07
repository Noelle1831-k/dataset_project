#include "common.hpp"
using namespace std;
namespace engine {
Profile build_profile(const string& pid, int age, const string& city, const vector<string>& interests) {
    if (pid.size() < 2 || pid.size() > 12) throw LexError("BAD_ARG");
    if (age < MIN_AGE || age > MAX_AGE) throw LexError("BAD_ARG");
    if (city.size() < 2 || city.size() > 12) throw LexError("BAD_ARG");
    if (interests.empty() || interests.size() > static_cast<std::size_t>(MAX_INTERESTS))
        throw LexError("BAD_ARG");
    Profile profile;
    profile.pid = pid;
    profile.age = age;
    profile.city = city;
    profile.interests = interests;
    profile.status = "ACTIVE";
    return profile;
}
int shared_count(const Profile& left, const Profile& right) {
    int shared = 0;
    for (const string& value : left.interests) {
        if (find(right.interests.begin(), right.interests.end(), value) != right.interests.end()) shared += 1;
    }
    return shared;
}
pair<int, int> compatibility(const Profile& left, const Profile& right) {
    int shared = shared_count(left, right);
    int union_size = static_cast<int>(left.interests.size() + right.interests.size() - shared);
    int interest_bp = union_size == 0 ? 0 : (10000 * shared) / union_size;
    int gap = left.age > right.age ? left.age - right.age : right.age - left.age;
    int age_component = max(0, 3000 - 150 * gap);
    int city_component = left.city == right.city ? 1000 : 0;
    int score = (interest_bp * 60) / 100 + age_component + city_component;
    return {score, shared};
}
}
