#include "common.hpp"

using namespace std;

namespace engine {
Profile buildProfile(const string &uid, const string &name, const string &role,
                     const string &field, const string &city, i64 yoe, i64 capacity) {
    if (role == ROLE_STUDENT) {
        if (yoe != 0 || capacity != 0) throw CommandError("BAD_ARG");
    } else if (yoe < 0 || yoe > MAX_YOE || capacity < 0 || capacity > MAX_CAPACITY) {
        throw CommandError("BAD_ARG");
    }
    Profile profile;
    profile.id = uid;
    profile.name = name;
    profile.role = role;
    profile.field = field;
    profile.city = city;
    profile.yoe = yoe;
    profile.capacity = capacity;
    profile.active = true;
    return profile;
}

Request buildRequest(const string &rid, const string &mentor, const string &mentee) {
    Request request;
    request.rid = rid;
    request.mentor = mentor;
    request.mentee = mentee;
    request.status = REQUEST_PENDING;
    return request;
}

i64 profileScore(const Profile &profile, i64 accepted, i64 declined) {
    i64 value = 100 * profile.yoe + 10 * profile.capacity + 5 * accepted - 2 * declined;
    return value > 0 ? value : 0;
}

string profileRow(const Profile &profile, i64 accepted, i64 declined) {
    ostringstream out;
    out << "id=" << profile.id << " name=" << profile.name
        << " role=" << profile.role << " field=" << profile.field
        << " city=" << profile.city << " yoe=" << profile.yoe
        << " capacity=" << profile.capacity << " accepted=" << accepted
        << " declined=" << declined << " score="
        << profileScore(profile, accepted, declined);
    return out.str();
}
}  // namespace engine
