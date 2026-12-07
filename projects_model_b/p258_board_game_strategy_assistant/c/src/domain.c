#include "common.h"

int out_append(char *buf, size_t cap, const char *text)
{
    size_t used;
    size_t need;
    if (buf == NULL || cap == 0) {
        return -1;
    }
    used = strlen(buf);
    need = strlen(text);
    if (used >= cap || need >= cap - used) {
        return -1;
    }
    memcpy(buf + used, text, need + 1);
    return 0;
}

Unit dom_make_unit(const char *id, char faction, int64_t x, int64_t y,
                   int64_t power, int64_t supply)
{
    Unit unit;
    memset(&unit, 0, sizeof(unit));
    snprintf(unit.id, sizeof(unit.id), "%s", id);
    unit.faction = faction;
    unit.x = x;
    unit.y = y;
    unit.power = power;
    unit.supply = supply;
    unit.status = US_ACTIVE;
    return unit;
}

bool dom_can_act(const Unit *unit)
{
    return unit != NULL && unit->status == US_ACTIVE;
}

UnitStatus dom_status_for_power(int64_t power)
{
    return power > 0 ? US_ACTIVE : US_ROUTED;
}

const char *dom_status_name(UnitStatus status)
{
    return status == US_ACTIVE ? "ACTIVE" : "ROUTED";
}

void dom_unit_line(const Unit *unit, char *buf, size_t cap)
{
    snprintf(buf, cap,
             "UNIT id=%s faction=%c x=%" PRId64 " y=%" PRId64
             " power=%" PRId64 " supply=%" PRId64 " status=%s",
             unit->id, unit->faction, unit->x, unit->y, unit->power,
             unit->supply, dom_status_name(unit->status));
}
