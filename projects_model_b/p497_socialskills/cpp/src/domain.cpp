#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::buildMember(const string& id, const string& name, const string& track, Member& member) {
    string canonicalTrack;
    if (!parseWord(id) || !parseWord(name) || !parseTrack(track, canonicalTrack)) return false;
    member = Member{};
    member.id = id;
    member.name = name;
    member.track = canonicalTrack;
    return true;
}

int engine::skillIndex(const string& skill) {
    for (size_t index = 0; index < kSkills.size(); ++index) {
        if (kSkills[index] == skill) return static_cast<int>(index);
    }
    return -1;
}

i64 engine::scoreTotal(const Member& member) {
    i64 total = 0;
    for (i64 score : member.skills) total += score;
    return total;
}

bool engine::practiceAllowed(const Member& member, int index, i64 points) {
    return index >= 0 && points >= 0 && points <= 100 && member.skills[index] + points <= 1000;
}

bool engine::goalAllowed(i64 target) {
    return target >= 0 && target <= 1000;
}

bool engine::goalAchieved(const Member& member, int index) {
    return member.goals[index] > 0 && member.skills[index] >= member.goals[index];
}
