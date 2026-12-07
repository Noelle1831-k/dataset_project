#include "common.hpp"

using namespace std;
using namespace engine;

int engine::role_from_text(const string& text) {
    if (text == "adult") {
        return ROLE_ADULT;
    }
    if (text == "child") {
        return ROLE_CHILD;
    }
    if (text == "senior") {
        return ROLE_SENIOR;
    }
    return -1;
}

string engine::role_name(int role) {
    if (role == ROLE_ADULT) {
        return "adult";
    }
    if (role == ROLE_CHILD) {
        return "child";
    }
    if (role == ROLE_SENIOR) {
        return "senior";
    }
    return "unknown";
}

bool engine::profile_is_valid(const Member& member) {
    if (member.id.empty() || member.name.empty()) {
        return false;
    }
    if (member.age < 0 || member.age > 120) {
        return false;
    }
    if (member.role < ROLE_ADULT || member.role > ROLE_SENIOR) {
        return false;
    }
    if (member.weight10 < 100 || member.weight10 > 5000) {
        return false;
    }
    if (member.height_cm < 30 || member.height_cm > 250) {
        return false;
    }
    if (member.goal < 0 || member.goal > 50000) {
        return false;
    }
    return member.logs >= 0;
}
