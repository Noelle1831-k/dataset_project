"use strict";

const parser = require("./parser");
const { Unit, CAV, ART } = require("./store");

function terrainBonus(x, y) {
  if ((x + y) % 3 === 0) {
    return 2;
  }
  if ((x * 7 + y * 5) % 5 === 0) {
    return 1;
  }
  return 0;
}

function recruit(bf, args) {
  if (args.length !== 8) {
    return { line: "ERR ARGS", record: null };
  }
  const uid = args[0];
  if (!parser.validId(uid)) {
    return { line: "ERR ARGS", record: null };
  }
  const side = parser.parseSide(args[1]);
  if (side === null || side < 0) {
    return { line: "ERR SIDE", record: null };
  }
  const kind = parser.parseKind(args[2]);
  if (kind === null || kind < 0) {
    return { line: "ERR KIND", record: null };
  }
  const x = parser.parseUInt(args[3]);
  const y = parser.parseUInt(args[4]);
  if (x === null || y === null || x >= bf.width || y >= bf.height) {
    return { line: "ERR BOUNDS", record: null };
  }
  const hp = parser.parseUInt(args[5]);
  const atk = parser.parseUInt(args[6]);
  const mov = parser.parseUInt(args[7]);
  if (hp === null || atk === null || mov === null) {
    return { line: "ERR ARGS", record: null };
  }
  if (hp < 1 || hp > 1000 || atk > 200 || mov > 9) {
    return { line: "ERR RANGE", record: null };
  }
  if (bf.exists(uid)) {
    return { line: "ERR DUP_ID", record: null };
  }
  if (bf.size() >= bf.capacity) {
    return { line: "ERR CAPACITY", record: null };
  }
  if (bf.occupants(x, y) !== null) {
    return { line: "ERR OCCUPIED", record: null };
  }
  const unit = new Unit(uid, side, kind, x, y, hp, atk, mov);
  bf.add(unit);
  return { line: "OK " + uid, record: { tag: "recruit", snap: unit.snapshot() } };
}

function move(bf, args) {
  if (args.length !== 3) {
    return { line: "ERR ARGS", record: null };
  }
  const uid = args[0];
  const x = parser.parseUInt(args[1]);
  const y = parser.parseUInt(args[2]);
  if (x === null || y === null) {
    return { line: "ERR ARGS", record: null };
  }
  const unit = bf.get(uid);
  if (unit === null) {
    return { line: "ERR NO_UNIT", record: null };
  }
  if (x >= bf.width || y >= bf.height) {
    return { line: "ERR BOUNDS", record: null };
  }
  const dist = parser.chebyshev(unit.x, unit.y, x, y);
  if (dist > unit.mov) {
    return { line: "ERR NO_MP", record: null };
  }
  const other = bf.occupants(x, y);
  if (other !== null && other.uid !== uid) {
    return { line: "ERR OCCUPIED", record: null };
  }
  const prev = [unit.x, unit.y, unit.active];
  unit.x = x;
  unit.y = y;
  unit.active = 0;
  return {
    line: "OK " + uid,
    record: { tag: "move", uid: unit.uid, px: prev[0], py: prev[1], pactive: prev[2] },
  };
}

function act(bf, args) {
  if (args.length !== 2) {
    return { line: "ERR ARGS", record: null };
  }
  const uid = args[0];
  const tuid = args[1];
  const unit = bf.get(uid);
  const target = bf.get(tuid);
  if (unit === null || target === null) {
    return { line: "ERR NO_UNIT", record: null };
  }
  if (unit.side === target.side) {
    return { line: "ERR SAME_SIDE", record: null };
  }
  const reach = 1 + (unit.kind === ART ? 2 : 0);
  if (parser.chebyshev(unit.x, unit.y, target.x, target.y) > reach) {
    return { line: "ERR DISTANCE", record: null };
  }
  let damage = unit.atk + (unit.kind === CAV ? 2 : 0);
  damage += terrainBonus(unit.x, unit.y);
  const snap = target.snapshot();
  const attackerActive = unit.active;
  target.hp -= damage;
  unit.active = 1;
  let killed = false;
  if (target.hp <= 0) {
    bf.remove(target.uid);
    bf.kills += 1;
    killed = true;
  }
  bf.tick += 1;
  return {
    line: "OK " + bf.tick,
    record: { tag: "act", uid, snap, killed, attackerActive },
  };
}

module.exports = { terrainBonus, recruit, move, act };
