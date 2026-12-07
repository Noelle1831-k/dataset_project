#include "app.h"

int terrain_bonus(int x, int y) {
  if ((x + y) % 3 == 0) {
    return 2;
  }
  if ((x * 7 + y * 5) % 5 == 0) {
    return 1;
  }
  return 0;
}

static MutResult make_error(const char *code) {
  MutResult res;
  memset(&res, 0, sizeof(res));
  snprintf(res.line, sizeof(res.line), "ERR %s", code);
  res.has_record = false;
  return res;
}

MutResult recruit_unit(Battlefield *bf, const Tokens *tokens) {
  MutResult res;
  memset(&res, 0, sizeof(res));
  if (tokens->count != 9) {
    return make_error("ARGS");
  }
  const char *uid = tokens->items[1];
  if (!valid_id(uid)) {
    return make_error("ARGS");
  }
  int side = parse_side(tokens->items[2]);
  if (side < 0) {
    return make_error("SIDE");
  }
  int kind = parse_kind(tokens->items[3]);
  if (kind < 0) {
    return make_error("KIND");
  }
  long long xv = 0;
  long long yv = 0;
  if (!parse_uint(tokens->items[4], &xv) ||
      !parse_uint(tokens->items[5], &yv)) {
    return make_error("BOUNDS");
  }
  if (xv >= bf->width || yv >= bf->height) {
    return make_error("BOUNDS");
  }
  long long hpv = 0;
  long long atkv = 0;
  long long movv = 0;
  if (!parse_uint(tokens->items[6], &hpv) ||
      !parse_uint(tokens->items[7], &atkv) ||
      !parse_uint(tokens->items[8], &movv)) {
    return make_error("ARGS");
  }
  if (hpv < 1 || hpv > 1000 || atkv > 200 || movv > 9) {
    return make_error("RANGE");
  }
  if (bf_exists(bf, uid)) {
    return make_error("DUP_ID");
  }
  if (bf->count >= bf->capacity) {
    return make_error("CAPACITY");
  }
  if (bf_occupants(bf, (int)xv, (int)yv) != NULL) {
    return make_error("OCCUPIED");
  }
  Unit unit;
  memset(&unit, 0, sizeof(unit));
  snprintf(unit.uid, sizeof(unit.uid), "%s", uid);
  unit.side = side;
  unit.kind = kind;
  unit.x = (int)xv;
  unit.y = (int)yv;
  unit.hp = (int)hpv;
  unit.atk = (int)atkv;
  unit.mov = (int)movv;
  unit.active = 0;
  bf_add(bf, &unit);
  snprintf(res.line, sizeof(res.line), "OK %s", uid);
  res.has_record = true;
  res.record.tag = 0;
  res.record.snap = unit;
  return res;
}

MutResult move_unit(Battlefield *bf, const Tokens *tokens) {
  MutResult res;
  memset(&res, 0, sizeof(res));
  if (tokens->count != 4) {
    return make_error("ARGS");
  }
  long long xv = 0;
  long long yv = 0;
  if (!parse_uint(tokens->items[2], &xv) ||
      !parse_uint(tokens->items[3], &yv)) {
    return make_error("ARGS");
  }
  const char *uid = tokens->items[1];
  Unit *unit = bf_get(bf, uid);
  if (unit == NULL) {
    return make_error("NO_UNIT");
  }
  if (xv >= bf->width || yv >= bf->height) {
    return make_error("BOUNDS");
  }
  int dist = chebyshev(unit->x, unit->y, (int)xv, (int)yv);
  if (dist > unit->mov) {
    return make_error("NO_MP");
  }
  Unit *other = bf_occupants(bf, (int)xv, (int)yv);
  if (other != NULL && strcmp(other->uid, uid) != 0) {
    return make_error("OCCUPIED");
  }
  res.record.tag = 1;
  snprintf(res.record.uid, sizeof(res.record.uid), "%s", unit->uid);
  res.record.px = unit->x;
  res.record.py = unit->y;
  res.record.pactive = unit->active;
  unit->x = (int)xv;
  unit->y = (int)yv;
  unit->active = 0;
  snprintf(res.line, sizeof(res.line), "OK %s", uid);
  res.has_record = true;
  return res;
}

MutResult act_unit(Battlefield *bf, const Tokens *tokens) {
  MutResult res;
  memset(&res, 0, sizeof(res));
  if (tokens->count != 3) {
    return make_error("ARGS");
  }
  const char *uid = tokens->items[1];
  const char *tuid = tokens->items[2];
  Unit *unit = bf_get(bf, uid);
  Unit *target = bf_get(bf, tuid);
  if (unit == NULL || target == NULL) {
    return make_error("NO_UNIT");
  }
  if (unit->side == target->side) {
    return make_error("SAME_SIDE");
  }
  int reach = 1 + (unit->kind == 2 ? 2 : 0);
  int dist = chebyshev(unit->x, unit->y, target->x, target->y);
  if (dist > reach) {
    return make_error("DISTANCE");
  }
  int damage = unit->atk + (unit->kind == 1 ? 2 : 0);
  damage += terrain_bonus(unit->x, unit->y);
  Unit snap = *target;
  char target_uid[MAX_ID];
  snprintf(target_uid, sizeof(target_uid), "%s", target->uid);
  int attacker_active = unit->active;
  target->hp -= damage;
  unit->active = 1;
  bool killed = false;
  if (target->hp <= 0) {
    bf_remove(bf, target_uid);
    bf->kills += 1;
    killed = true;
  }
  bf->tick += 1;
  snprintf(res.line, sizeof(res.line), "OK %d", bf->tick);
  res.has_record = true;
  res.record.tag = 2;
  snprintf(res.record.uid, sizeof(res.record.uid), "%s", uid);
  res.record.snap = snap;
  res.record.killed = killed;
  res.record.attacker_active = attacker_active;
  return res;
}
