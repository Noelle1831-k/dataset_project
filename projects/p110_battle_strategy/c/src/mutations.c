#include "app.h"

int cmd_deploy(World *world, char *tokens[], int count) {
  if (count != 6) {
    printf("ERR ARGS\n");
    return -1;
  }
  int unit_id = 0;
  if (!parse_positive(tokens[1], &unit_id) || unit_id > 1000000) {
    printf("ERR ID\n");
    return -1;
  }
  if (!valid_name(tokens[2])) {
    printf("ERR NAME\n");
    return -1;
  }
  int power = 0;
  if (!parse_positive(tokens[3], &power) || power > 1000) {
    printf("ERR POWER\n");
    return -1;
  }
  int sector = 0;
  if (!parse_positive(tokens[4], &sector) || sector > world->sectors) {
    printf("ERR SECTOR\n");
    return -1;
  }
  int cost = 0;
  if (!parse_non_negative(tokens[5], &cost)) {
    printf("ERR COST\n");
    return -1;
  }
  if (find_unit(world, unit_id) != NULL) {
    printf("ERR DUP\n");
    return -1;
  }
  if (cost > world->supply_left) {
    printf("ERR SUPPLY\n");
    return -1;
  }
  if (world->unit_count >= MAX_UNITS) {
    printf("ERR CAPACITY\n");
    return -1;
  }
  Unit *unit = add_unit(world, unit_id, tokens[2], power, sector, cost);
  printf("OK DEPLOY %d %s\n", unit->id, unit->name);
  return 0;
}

int cmd_move(World *world, char *tokens[], int count) {
  if (count != 3) {
    printf("ERR ARGS\n");
    return -1;
  }
  int unit_id = 0;
  if (!parse_positive(tokens[1], &unit_id)) {
    printf("ERR ID\n");
    return -1;
  }
  Unit *unit = find_unit(world, unit_id);
  if (unit == NULL) {
    printf("ERR ID\n");
    return -1;
  }
  if (unit->status != ACTIVE) {
    printf("ERR STATUS\n");
    return -1;
  }
  int sector = 0;
  if (!parse_positive(tokens[2], &sector) || sector > world->sectors) {
    printf("ERR SECTOR\n");
    return -1;
  }
  if (sector == unit->sector) {
    printf("ERR SAME\n");
    return -1;
  }
  unit->sector = sector;
  printf("OK MOVE %d %d\n", unit->id, sector);
  return 0;
}

const char *resolve_combat(Unit *attacker, Unit *target) {
  int diff = attacker->power - target->power;
  if (diff > 2) {
    int cut = target->power / 5;
    target->status = DEFEATED;
    attacker->power = attacker->power - cut;
    if (attacker->power < 1) {
      attacker->power = 1;
    }
    return "WIN";
  } else if (diff >= -2) {
    attacker->power -= 5;
    target->power -= 5;
    if (attacker->power < 1) {
      attacker->power = 1;
    }
    if (target->power < 1) {
      target->power = 1;
    }
    return "DRAW";
  } else {
    attacker->power -= 15;
    if (attacker->power < 1) {
      attacker->power = 1;
    }
    return "LOSE";
  }
}

int cmd_act(World *world, char *tokens[], int count) {
  if (count != 3) {
    printf("ERR ARGS\n");
    return -1;
  }
  int attacker_id = 0;
  int target_id = 0;
  if (!parse_positive(tokens[1], &attacker_id) || !parse_positive(tokens[2], &target_id)) {
    printf("ERR ID\n");
    return -1;
  }
  Unit *attacker = find_unit(world, attacker_id);
  Unit *target = find_unit(world, target_id);
  if (attacker == NULL || target == NULL) {
    printf("ERR ID\n");
    return -1;
  }
  if (attacker_id == target_id) {
    printf("ERR TARGET\n");
    return -1;
  }
  if (attacker->status != ACTIVE || target->status != ACTIVE) {
    printf("ERR STATUS\n");
    return -1;
  }
  if (attacker->sector != target->sector) {
    printf("ERR RANGE\n");
    return -1;
  }
  const char *result = resolve_combat(attacker, target);
  printf("OK ACT %d %d %s\n", attacker_id, target_id, result);
  return 0;
}
