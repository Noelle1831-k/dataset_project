#include "app.hpp"

int terrainBonus(int x, int y) {
  if ((x + y) % 3 == 0) {
    return 2;
  }
  if ((x * 7 + y * 5) % 5 == 0) {
    return 1;
  }
  return 0;
}

MutResult recruit(Battlefield &bf, const std::vector<std::string> &args) {
  MutResult res;
  if (args.size() != 8) {
    res.line = "ERR ARGS";
    return res;
  }
  const std::string &uid = args[0];
  if (!validId(uid)) {
    res.line = "ERR ARGS";
    return res;
  }
  int side = parseSide(args[1]);
  if (side < 0) {
    res.line = "ERR SIDE";
    return res;
  }
  int kind = parseKind(args[2]);
  if (kind < 0) {
    res.line = "ERR KIND";
    return res;
  }
  long long xv = 0;
  long long yv = 0;
  if (!parseUInt(args[3], xv) || !parseUInt(args[4], yv)) {
    res.line = "ERR BOUNDS";
    return res;
  }
  if (xv >= bf.width || yv >= bf.height) {
    res.line = "ERR BOUNDS";
    return res;
  }
  long long hpv = 0;
  long long atkv = 0;
  long long movv = 0;
  if (!parseUInt(args[5], hpv) || !parseUInt(args[6], atkv) ||
      !parseUInt(args[7], movv)) {
    res.line = "ERR ARGS";
    return res;
  }
  if (hpv < 1 || hpv > 1000 || atkv > 200 || movv > 9) {
    res.line = "ERR RANGE";
    return res;
  }
  if (bf.exists(uid)) {
    res.line = "ERR DUP_ID";
    return res;
  }
  if (bf.size() >= bf.capacity) {
    res.line = "ERR CAPACITY";
    return res;
  }
  if (bf.occupants(static_cast<int>(xv), static_cast<int>(yv)) != nullptr) {
    res.line = "ERR OCCUPIED";
    return res;
  }
  Unit unit(uid, side, kind, static_cast<int>(xv), static_cast<int>(yv),
            static_cast<int>(hpv), static_cast<int>(atkv),
            static_cast<int>(movv));
  bf.add(unit);
  res.line = "OK " + uid;
  res.hasRecord = true;
  res.record.tag = 0;
  res.record.snap = unit;
  return res;
}

MutResult moveUnit(Battlefield &bf, const std::vector<std::string> &args) {
  MutResult res;
  if (args.size() != 3) {
    res.line = "ERR ARGS";
    return res;
  }
  long long xv = 0;
  long long yv = 0;
  if (!parseUInt(args[1], xv) || !parseUInt(args[2], yv)) {
    res.line = "ERR ARGS";
    return res;
  }
  const std::string &uid = args[0];
  Unit *unit = bf.get(uid);
  if (unit == nullptr) {
    res.line = "ERR NO_UNIT";
    return res;
  }
  if (xv >= bf.width || yv >= bf.height) {
    res.line = "ERR BOUNDS";
    return res;
  }
  int dist = chebyshev(unit->x, unit->y, static_cast<int>(xv),
                       static_cast<int>(yv));
  if (dist > unit->mov) {
    res.line = "ERR NO_MP";
    return res;
  }
  Unit *other = bf.occupants(static_cast<int>(xv), static_cast<int>(yv));
  if (other != nullptr && other->uid != uid) {
    res.line = "ERR OCCUPIED";
    return res;
  }
  res.record.tag = 1;
  res.record.uid = uid;
  res.record.px = unit->x;
  res.record.py = unit->y;
  res.record.pactive = unit->active;
  unit->x = static_cast<int>(xv);
  unit->y = static_cast<int>(yv);
  unit->active = 0;
  res.line = "OK " + uid;
  res.hasRecord = true;
  return res;
}

MutResult act(Battlefield &bf, const std::vector<std::string> &args) {
  MutResult res;
  if (args.size() != 2) {
    res.line = "ERR ARGS";
    return res;
  }
  const std::string &uid = args[0];
  const std::string &tuid = args[1];
  Unit *unit = bf.get(uid);
  Unit *target = bf.get(tuid);
  if (unit == nullptr || target == nullptr) {
    res.line = "ERR NO_UNIT";
    return res;
  }
  if (unit->side == target->side) {
    res.line = "ERR SAME_SIDE";
    return res;
  }
  int reach = 1 + (unit->kind == 2 ? 2 : 0);
  int dist = chebyshev(unit->x, unit->y, target->x, target->y);
  if (dist > reach) {
    res.line = "ERR DISTANCE";
    return res;
  }
  int damage = unit->atk + (unit->kind == 1 ? 2 : 0);
  damage += terrainBonus(unit->x, unit->y);
  Unit snap = *target;
  std::string targetUid = target->uid;
  int attackerActive = unit->active;
  target->hp -= damage;
  unit->active = 1;
  bool killed = false;
  if (target->hp <= 0) {
    bf.remove(targetUid);
    bf.kills += 1;
    killed = true;
  }
  bf.tick += 1;
  res.line = "OK " + std::to_string(bf.tick);
  res.hasRecord = true;
  res.record.tag = 2;
  res.record.uid = uid;
  res.record.snap = snap;
  res.record.killed = killed;
  res.record.attackerActive = attackerActive;
  return res;
}
