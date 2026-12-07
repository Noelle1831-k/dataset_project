"use strict";

const { parseRanged, parseTeam, validId } = require("./parser");
const { makeUnit, findUnit, isAlive, insertUnit, isFull } = require("./store");

const VETERAN_KILLS = 3;
const VETERAN_BONUS = 10;
const MAX_HP = 1000;
const MAX_ATK = 500;
const MAX_TICKS = 1000;

function damageOf(unit) {
  if (unit.kills >= VETERAN_KILLS) {
    return unit.atk + VETERAN_BONUS;
  }
  return unit.atk;
}

function pickTarget(arena, attacker) {
  let best = null;
  for (let i = 0; i < arena.order.length; i += 1) {
    const unit = arena.order[i];
    if (!isAlive(unit)) {
      continue;
    }
    if (unit.team === attacker.team) {
      continue;
    }
    if (best === null) {
      best = unit;
    } else if (unit.hp < best.hp) {
      best = unit;
    } else if (unit.hp === best.hp && unit.uid < best.uid) {
      best = unit;
    }
  }
  return best;
}

function applyAttack(arena, attacker, target) {
  const raw = damageOf(attacker);
  let applied = raw;
  if (applied > target.hp) {
    applied = target.hp;
  }
  target.hp = target.hp - applied;
  arena.damageTotal += applied;
  if (target.hp <= 0) {
    target.hp = 0;
    target.alive = false;
    attacker.kills += 1;
  }
  return applied;
}

function byUid(left, right) {
  if (left.uid < right.uid) {
    return -1;
  }
  if (left.uid > right.uid) {
    return 1;
  }
  return 0;
}

function cmdAdd(arena, history, tokens) {
  if (!arena.initialized) {
    return ["ERR NO_STATE"];
  }
  if (tokens.length !== 5) {
    return ["ERR SYNTAX"];
  }
  const uid = tokens[1];
  if (!validId(uid)) {
    return ["ERR ARG"];
  }
  const team = parseTeam(tokens[2]);
  if (team === null) {
    return ["ERR ARG"];
  }
  const hp = parseRanged(tokens[3], 1, MAX_HP);
  if (!hp.ok) {
    return ["ERR ARG"];
  }
  const atk = parseRanged(tokens[4], 1, MAX_ATK);
  if (!atk.ok) {
    return ["ERR ARG"];
  }
  if (findUnit(arena, uid) !== null) {
    return ["ERR DUP_ID"];
  }
  if (isFull(arena)) {
    return ["ERR CAPACITY"];
  }
  history.record(arena);
  insertUnit(arena, makeUnit(uid, team, hp.value, atk.value));
  return ["OK ADD " + uid + " " + team + " " + String(hp.value) + " " + String(atk.value)];
}

function cmdAct(arena, history, tokens) {
  if (!arena.initialized) {
    return ["ERR NO_STATE"];
  }
  if (tokens.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const attacker = findUnit(arena, tokens[1]);
  if (attacker === null || !validId(tokens[1])) {
    return ["ERR NO_UNIT"];
  }
  if (!validId(tokens[2])) {
    return ["ERR NO_TARGET"];
  }
  if (tokens[1] === tokens[2]) {
    return ["ERR SELF_TARGET"];
  }
  const target = findUnit(arena, tokens[2]);
  if (target === null || !isAlive(target)) {
    return ["ERR NO_TARGET"];
  }
  if (!isAlive(attacker)) {
    return ["ERR DEAD_ATTACKER"];
  }
  if (attacker.team === target.team) {
    return ["ERR FRIENDLY_FIRE"];
  }
  history.record(arena);
  const applied = applyAttack(arena, attacker, target);
  return ["OK ACT " + attacker.uid + " " + target.uid + " " + String(applied) + " "
    + String(target.hp) + " " + String(attacker.kills)];
}

function cmdStep(arena, history, tokens) {
  if (!arena.initialized) {
    return ["ERR NO_STATE"];
  }
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const parsed = parseRanged(tokens[1], 1, MAX_TICKS);
  if (!parsed.ok) {
    return ["ERR ARG"];
  }
  history.record(arena);
  const ticks = parsed.value;
  let ran = 0;
  let eliminated = 0;
  for (let tick = 0; tick < ticks; tick += 1) {
    const attackers = arena.order.filter(isAlive).sort(byUid);
    if (attackers.length === 0) {
      break;
    }
    if (pickTarget(arena, attackers[0]) === null) {
      break;
    }
    ran += 1;
    for (let i = 0; i < attackers.length; i += 1) {
      const attacker = attackers[i];
      if (!isAlive(attacker)) {
        continue;
      }
      const target = pickTarget(arena, attacker);
      if (target === null) {
        break;
      }
      const beforeHp = target.hp;
      applyAttack(arena, attacker, target);
      if (target.hp === 0 && beforeHp > 0) {
        eliminated += 1;
      }
    }
  }
  return ["OK STEP " + String(ticks) + " " + String(ran) + " " + String(eliminated)];
}

module.exports = { damageOf, pickTarget, applyAttack, cmdAdd, cmdAct, cmdStep };
