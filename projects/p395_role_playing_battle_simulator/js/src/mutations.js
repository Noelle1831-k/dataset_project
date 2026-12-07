"use strict";

const { ParseError, parseAdd, parseUpdate, isId } = require("./parser");
const { Character, MAX_CHARS, idCompare } = require("./store");
const { record } = require("./history");

function add(battle, history, args) {
  const parsed = parseAdd(args);
  if (battle.find(parsed.id) >= 0) {
    throw new ParseError("ERR_DUP_ID");
  }
  if (battle.chars.length >= MAX_CHARS) {
    throw new ParseError("ERR_FULL");
  }
  record(history, battle, "ADD");
  battle.insert(new Character(parsed.id, parsed.team, parsed.hp,
    parsed.atk, parsed.def, parsed.spd));
  return "OK ADD " + parsed.id;
}

function update(battle, history, args) {
  const parsed = parseUpdate(args);
  const index = battle.find(parsed.id);
  if (index < 0) {
    throw new ParseError("ERR_NOT_FOUND");
  }
  record(history, battle, "UPDATE");
  const unit = battle.chars[index];
  if (parsed.field === "team") {
    unit.team = parsed.value;
  } else {
    unit[parsed.field] = parsed.value;
  }
  return "OK UPDATE " + parsed.id + " " + parsed.field + " " + parsed.value;
}

function remove(battle, history, args) {
  if (args.length !== 1) {
    throw new ParseError("ERR_ARG_COUNT");
  }
  if (!isId(args[0])) {
    throw new ParseError("ERR_ID");
  }
  const index = battle.find(args[0]);
  if (index < 0) {
    throw new ParseError("ERR_NOT_FOUND");
  }
  record(history, battle, "DELETE");
  battle.removeAt(index);
  return "OK DELETE " + args[0];
}

function step(battle, history, args) {
  if (args.length !== 0) {
    throw new ParseError("ERR_ARG_COUNT");
  }
  if (battle.living("A").length === 0 || battle.living("B").length === 0) {
    throw new ParseError("ERR_BATTLE");
  }
  record(history, battle, "STEP");
  const actors = battle.living().slice();
  actors.sort((left, right) => (right.spd - left.spd) || idCompare(left.id, right.id));
  let hits = 0;
  let knockouts = 0;
  for (const actor of actors) {
    if (actor.hp <= 0) {
      continue;
    }
    const targets = battle.chars.filter((unit) => unit.hp > 0 && unit.team !== actor.team);
    if (targets.length === 0) {
      break;
    }
    targets.sort((left, right) => (right.spd - left.spd)
      || (left.hp - right.hp) || idCompare(left.id, right.id));
    const target = targets[0];
    let damage = actor.atk - Math.floor(target.def / 2);
    if (damage < 1) {
      damage = 1;
    }
    target.hp -= damage;
    if (target.hp < 0) {
      target.hp = 0;
    }
    hits += 1;
    if (target.hp === 0) {
      knockouts += 1;
    }
  }
  battle.turn += 1;
  return "OK STEP " + battle.turn + " " + hits + " " + knockouts;
}

module.exports = { add, update, remove, step };
