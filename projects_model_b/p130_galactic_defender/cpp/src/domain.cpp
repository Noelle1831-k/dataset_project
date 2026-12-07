#include "common.hpp"

#include <cmath>

using namespace std;

namespace engine {

i64 dom_pilot_hull(i64 ship) {
    return 120 + 30 * ship;
}

i64 dom_sector_integrity(i64 threat) {
    return 100 + 3 * threat;
}

i64 dom_sector_reward(i64 threat) {
    return 40 + 2 * threat;
}

Pilot dom_make_pilot(const string &ident, i64 ship) {
    Pilot pilot;
    pilot.ident = ident;
    pilot.ship = ship;
    pilot.hull = dom_pilot_hull(ship);
    pilot.max_hull = pilot.hull;
    pilot.status = PilotState::Active;
    return pilot;
}

Sector dom_make_sector(const string &ident, i64 threat) {
    Sector sector;
    sector.ident = ident;
    sector.threat = threat;
    sector.integrity = dom_sector_integrity(threat);
    sector.max_integrity = sector.integrity;
    sector.reward = dom_sector_reward(threat);
    sector.status = SectorState::Open;
    return sector;
}

i64 dom_attack_power(i64 ship, i64 weapon) {
    return 25 + 8 * ship + 12 * weapon;
}

i64 dom_sector_damage(i64 power, i64 threat) {
    return max<i64>(5, power - threat / 10);
}

i64 dom_counter_damage(i64 threat, i64 ship) {
    return max<i64>(2, threat / 15 - 2 * ship);
}

bool dom_pilot_down(const Pilot &pilot) {
    return pilot.status == PilotState::Down || pilot.hull <= 0;
}

void dom_apply_counter(Pilot &pilot, i64 amount) {
    pilot.hull = max<i64>(0, pilot.hull - amount);
    if (pilot.hull == 0) pilot.status = PilotState::Down;
}

}  // namespace engine
