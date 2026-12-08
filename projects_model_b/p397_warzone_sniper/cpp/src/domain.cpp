#include "common.hpp"

#include <stdexcept>

using namespace std;

namespace engine {

bool domain_valid_ident(const string &text) {
    if (text.empty() || text.size() > 15) {
        return false;
    }
    const char first = text[0];
    const bool letter = (first >= 'A' && first <= 'Z') ||
                        (first >= 'a' && first <= 'z');
    if (!letter) {
        return false;
    }
    for (size_t index = 1; index < text.size(); ++index) {
        const char value = text[index];
        const bool alpha = (value >= 'A' && value <= 'Z') ||
                           (value >= 'a' && value <= 'z');
        const bool digit = value >= '0' && value <= '9';
        if (!alpha && !digit && value != '_' && value != '-') {
            return false;
        }
    }
    return true;
}

i64 domain_max_hp(i64 armor) {
    return 80 + armor * 15;
}

Target domain_build_target(const string &ident, i64 distance, i64 threat,
                           i64 priority, i64 armor) {
    if (!domain_valid_ident(ident)) {
        throw runtime_error("BAD_ARG");
    }
    if (distance < 100 || distance > 2500) {
        throw runtime_error("BAD_VALUE");
    }
    if (threat < 0 || threat > 100) {
        throw runtime_error("BAD_VALUE");
    }
    if (priority < 1 || priority > 5) {
        throw runtime_error("BAD_VALUE");
    }
    if (armor < 0 || armor > 20) {
        throw runtime_error("BAD_VALUE");
    }
    Target target;
    target.ident = ident;
    target.distance = distance;
    target.threat = threat;
    target.priority = priority;
    target.armor = armor;
    target.hp = domain_max_hp(armor);
    target.state = TargetState::Active;
    return target;
}

i64 domain_ident_checksum(const string &ident) {
    i64 total = 0;
    for (size_t index = 0; index < ident.size(); ++index) {
        total += static_cast<i64>(index + 1) * static_cast<i64>(ident[index]);
    }
    return total;
}

string domain_target_label(TargetState state) {
    return state == TargetState::Active ? "ACTIVE" : "ELIMINATED";
}

string domain_mission_label(MissionState state) {
    if (state == MissionState::Failed) {
        return "FAILED";
    }
    if (state == MissionState::Completed) {
        return "COMPLETED";
    }
    return "ACTIVE";
}

Mission domain_make_mission() {
    Mission mission;
    mission.initialized = false;
    mission.difficulty = 2;
    mission.wind = 0;
    mission.visibility = 80;
    mission.ammo = 30;
    mission.seed = 0;
    mission.state = MissionState::Active;
    return mission;
}

}  // namespace engine
