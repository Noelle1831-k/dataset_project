#include "common.h"

int64_t dom_class_factor(const char *cls) {
    if (strcmp(cls, "scout") == 0) return 1;
    if (strcmp(cls, "frigate") == 0) return 2;
    if (strcmp(cls, "cruiser") == 0) return 3;
    if (strcmp(cls, "dread") == 0) return 4;
    return 0;
}

int64_t dom_registration_cost(const char *cls, int64_t attack, int64_t shield, int64_t speed) {
    return dom_class_factor(cls) * (attack * 4 + shield * 3 + speed * 2);
}

StatusCode dom_make_ship(const char *ident, const char *cls, int64_t attack, int64_t shield, int64_t speed, Ship *out) {
    if (attack < 0 || attack > 300 || shield < 0 || shield > 300 || speed < 1 || speed > 80) return ST_ARG;
    if (dom_class_factor(cls) == 0) return ST_ARG;
    char canonical[16];
    StatusCode status = lex_parse_identifier(ident, canonical);
    if (status != ST_OK) return status;
    memset(out, 0, sizeof(*out));
    snprintf(out->ident, sizeof(out->ident), "%s", canonical);
    snprintf(out->cls, sizeof(out->cls), "%s", cls);
    out->attack = attack; out->shield = shield; out->speed = speed;
    out->hull = 80 + shield * 2; out->max_hull = out->hull;
    out->status = SHIP_READY;
    return ST_OK;
}

StatusCode dom_upgrade_value(const Ship *ship, const char *stat, int64_t delta, int64_t *out) {
    int64_t current = 0;
    int64_t cap = 0;
    if (strcmp(stat, "attack") == 0) { current = ship->attack; cap = 300; }
    else if (strcmp(stat, "shield") == 0) { current = ship->shield; cap = 300; }
    else if (strcmp(stat, "speed") == 0) { current = ship->speed; cap = 80; }
    else return ST_ARG;
    if (current + delta > cap) return ST_LIMIT;
    *out = current + delta;
    return ST_OK;
}

int64_t dom_upgrade_cost(const Ship *ship, const char *stat, int64_t delta) {
    int64_t rate = strcmp(stat, "attack") == 0 ? 6 : (strcmp(stat, "shield") == 0 ? 5 : 4);
    return dom_class_factor(ship->cls) * delta * rate;
}

const char *dom_status_name(ShipStatus status) {
    if (status == SHIP_READY) return "ready";
    if (status == SHIP_DEPLOYED) return "deployed";
    return "destroyed";
}
