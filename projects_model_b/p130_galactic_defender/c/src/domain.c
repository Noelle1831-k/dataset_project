#include "common.h"

int64_t dom_pilot_hull(int64_t ship) {
    return 120 + 30 * ship;
}

int64_t dom_sector_integrity(int64_t threat) {
    return 100 + 3 * threat;
}

int64_t dom_sector_reward(int64_t threat) {
    return 40 + 2 * threat;
}

Pilot dom_make_pilot(const char *ident, int64_t ship) {
    Pilot pilot;
    memset(&pilot, 0, sizeof(pilot));
    strncpy(pilot.ident, ident, MAX_ID);
    pilot.ident[MAX_ID] = '\0';
    pilot.ship = ship;
    pilot.hull = dom_pilot_hull(ship);
    pilot.max_hull = pilot.hull;
    pilot.status = PILOT_ACTIVE;
    return pilot;
}

Sector dom_make_sector(const char *ident, int64_t threat) {
    Sector sector;
    memset(&sector, 0, sizeof(sector));
    strncpy(sector.ident, ident, MAX_ID);
    sector.ident[MAX_ID] = '\0';
    sector.threat = threat;
    sector.integrity = dom_sector_integrity(threat);
    sector.max_integrity = sector.integrity;
    sector.reward = dom_sector_reward(threat);
    sector.status = SECTOR_OPEN;
    return sector;
}

int64_t dom_attack_power(int64_t ship, int64_t weapon) {
    return 25 + 8 * ship + 12 * weapon;
}

int64_t dom_sector_damage(int64_t power, int64_t threat) {
    int64_t value = power - threat / 10;
    return value < 5 ? 5 : value;
}

int64_t dom_counter_damage(int64_t threat, int64_t ship) {
    int64_t value = threat / 15 - 2 * ship;
    return value < 2 ? 2 : value;
}

bool dom_pilot_down(const Pilot *pilot) {
    return pilot->status == PILOT_DOWN || pilot->hull <= 0;
}

void dom_apply_counter(Pilot *pilot, int64_t amount) {
    pilot->hull -= amount;
    if (pilot->hull < 0) pilot->hull = 0;
    if (pilot->hull == 0) pilot->status = PILOT_DOWN;
}
