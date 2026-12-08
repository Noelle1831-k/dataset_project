"use strict";

const {
  DEPLOYED, DESTROYED, MOVE_COST, applyDamage, buildUnit, isLive, powerOf,
} = require("./domain");
const {
  fail, decodeFront, decodeId, decodeKind, decodeUint,
} = require("./lexer");

function requireArity(tokens, count) {
  if (tokens.length !== count) {
    throw fail("SYNTAX");
  }
}

function applyRegister(reg, journal, tokens) {
  requireArity(tokens, 4);
  const uid = decodeId(tokens[0]);
  const kind = decodeKind(tokens[1]);
  const strength = decodeUint(tokens[2], 0, 10000);
  const supply = decodeUint(tokens[3], 0, 10000);
  if (reg.get(uid) !== undefined) {
    throw fail("DUP_ID");
  }
  journal.record(reg);
  const unit = buildUnit(uid, kind, strength, supply);
  if (!reg.add(unit)) {
    throw fail("CAPACITY");
  }
  return ["OK REGISTER " + uid + " " + powerOf(unit)];
}

function applyMobilize(reg, journal, tokens) {
  requireArity(tokens, 2);
  const uid = decodeId(tokens[0]);
  const front = decodeFront(tokens[1]);
  const unit = reg.get(uid);
  if (unit === undefined) {
    throw fail("NOT_FOUND");
  }
  if (unit.status === DESTROYED) {
    throw fail("DESTROYED");
  }
  const cost = MOVE_COST[unit.kind];
  if (unit.supply < cost) {
    throw fail("SUPPLY_LOW");
  }
  journal.record(reg);
  unit.supply -= cost;
  unit.front = front;
  unit.status = DEPLOYED;
  return ["OK MOBILIZE " + uid + " " + front + " " + unit.supply];
}

function frontUnits(reg, front) {
  return reg.ordered().filter((unit) => (
    unit.front === front && unit.status === DEPLOYED && isLive(unit)
  ));
}

function applyEngage(reg, journal, tokens) {
  requireArity(tokens, 2);
  const front = decodeFront(tokens[0]);
  const intensity = decodeUint(tokens[1], 1, 500);
  const targets = frontUnits(reg, front);
  if (targets.length === 0) {
    throw fail("EMPTY_FRONT");
  }
  let attack = 0;
  for (const unit of targets) {
    attack += powerOf(unit);
  }
  const defense = intensity * 100;
  const victory = attack >= defense;
  const damage = victory ? Math.floor(intensity / 3) : Math.floor(intensity / 2) + 1;
  const drain = Math.floor(intensity / 4) + 1;
  journal.record(reg);
  for (const unit of targets) {
    const wasLive = isLive(unit);
    applyDamage(unit, damage, drain);
    if (wasLive && unit.status === DESTROYED) {
      reg.noteDestroyed();
    }
  }
  return ["OK ENGAGE " + front + " " + (victory ? "WIN" : "LOSS") + " "
    + attack + " " + defense + " " + damage];
}

module.exports = { applyRegister, applyMobilize, applyEngage };
