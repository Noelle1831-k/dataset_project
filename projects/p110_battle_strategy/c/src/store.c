#include "app.h"

void world_init(World *world) {
  world->ready = false;
  world->sectors = 0;
  world->supply_total = 0;
  world->supply_left = 0;
  world->unit_count = 0;
  memset(world->units, 0, sizeof(world->units));
}

void world_reset(World *world, int sectors, int supply) {
  world->ready = true;
  world->sectors = sectors;
  world->supply_total = supply;
  world->supply_left = supply;
  world->unit_count = 0;
}

Unit *find_unit(World *world, int unit_id) {
  int i = 0;
  while (i < world->unit_count) {
    if (world->units[i].id == unit_id) {
      return &world->units[i];
    }
    i += 1;
  }
  return NULL;
}

Unit *add_unit(World *world, int unit_id, const char *name, int power, int sector, int cost) {
  if (world->unit_count >= MAX_UNITS) {
    return NULL;
  }
  Unit *unit = &world->units[world->unit_count];
  unit->id = unit_id;
  copy_text(unit->name, sizeof(unit->name), name);
  unit->power = power;
  unit->sector = sector;
  unit->cost = cost;
  unit->status = ACTIVE;
  world->unit_count += 1;
  world->supply_left -= cost;
  return unit;
}

int count_status(const World *world, int status) {
  int total = 0;
  int i = 0;
  while (i < world->unit_count) {
    if (world->units[i].status == status) {
      total += 1;
    }
    i += 1;
  }
  return total;
}

int distinct_sectors(const World *world) {
  int seen[MAX_SECTORS + 1];
  int count = 0;
  int i = 0;
  memset(seen, 0, sizeof(seen));
  while (i < world->unit_count) {
    int sector = world->units[i].sector;
    if (sector >= 0 && sector <= MAX_SECTORS && seen[sector] == 0) {
      seen[sector] = 1;
      count += 1;
    }
    i += 1;
  }
  return count;
}

const char *status_name(int status) {
  if (status == DEFEATED) {
    return "DEFEATED";
  }
  return "ACTIVE";
}
