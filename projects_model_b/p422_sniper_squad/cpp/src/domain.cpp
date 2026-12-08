#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::sniperCost(int skill, int stealth, const string &weapon) {
    i64 gear = weapon == "heavy" ? 20 : 0;
    return 30 + 2LL * skill + stealth + gear;
}

int engine::shotPower(int skill, int stealth, const string &weapon) {
    int gear = weapon == "heavy" ? 18 : 10;
    return 2 * skill + stealth + gear;
}

int engine::missionTarget(int threat, int difficulty) {
    return threat + 8 * difficulty;
}

Sniper engine::buildSniper(const string &id, int skill, int stealth,
                           const string &weapon) {
    if (weapon != "light" && weapon != "heavy") fail("range");
    if (skill < 0 || skill > 100 || stealth < 0 || stealth > 100) fail("range");
    Sniper sniper;
    sniper.id = id;
    sniper.skill = skill;
    sniper.stealth = stealth;
    sniper.weapon = weapon;
    sniper.status = SniperStatus::Ready;
    sniper.cleared = 0;
    return sniper;
}

Mission engine::buildMission(const string &id, int threat, int difficulty, int reward) {
    if (threat < 10 || threat > 240) fail("range");
    if (difficulty < 1 || difficulty > 5) fail("range");
    if (reward < 0 || reward > 1000) fail("range");
    Mission mission;
    mission.id = id;
    mission.threat = threat;
    mission.difficulty = difficulty;
    mission.reward = reward;
    mission.status = MissionStatus::Open;
    mission.sniper.clear();
    mission.paired = false;
    return mission;
}

int engine::powerOf(const Sniper &sniper) {
    return shotPower(sniper.skill, sniper.stealth, sniper.weapon);
}

int engine::targetOf(const Mission &mission) {
    return missionTarget(mission.threat, mission.difficulty);
}

string engine::sniperStatusText(SniperStatus status) {
    return status == SniperStatus::Ready ? "READY" : "ASSIGNED";
}

string engine::missionStatusText(MissionStatus status) {
    if (status == MissionStatus::Open) return "OPEN";
    if (status == MissionStatus::Assigned) return "ASSIGNED";
    if (status == MissionStatus::Cleared) return "CLEARED";
    return "FAILED";
}
