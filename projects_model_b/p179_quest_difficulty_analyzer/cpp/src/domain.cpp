#include "common.hpp"

using namespace std;

namespace engine {

i64 Quest::score() const {
    const i64 urgency = max<i64>(0, 720 - minutes) * 2;
    return base * 10 + enemy * 3 + skills * 90 + risk * 2 + urgency;
}

string Quest::tier() const {
    const i64 value = score();
    if (value < 1500) return "EASY";
    if (value < 3000) return "MODERATE";
    if (value < 4500) return "HARD";
    if (value < 6000) return "SEVERE";
    return "LEGENDARY";
}

string Quest::advice() const {
    const i64 value = score();
    if (value < 3000) return "READY";
    if (value < 5000) return "PREPARE";
    return "DEFER";
}

Quest Quest::withDynamic(i64 nextEnemy, i64 nextSkills, i64 nextMinutes) const {
    Quest copy = *this;
    copy.enemy = nextEnemy;
    copy.skills = nextSkills;
    copy.minutes = nextMinutes;
    return copy;
}

bool buildQuest(const string &qid, i64 base, i64 enemy, i64 skills,
                i64 minutes, i64 risk, Quest &out) {
    const bool valid = base >= 1 && base <= 100 && enemy >= 0 && enemy <= 1000 &&
                       skills >= 0 && skills <= 10 && minutes >= 1 && minutes <= 1440 &&
                       risk >= 0 && risk <= 100;
    if (!valid) {
        return false;
    }
    out.qid = qid;
    out.base = base;
    out.enemy = enemy;
    out.skills = skills;
    out.minutes = minutes;
    out.risk = risk;
    return true;
}

}  // namespace engine
