"use strict";

const parser = require("./parser");
const store = require("./store");

function doAdd(arena, history, args) {
  parser.requireArity(args, 3);
  const fid = parser.parseId(args[0]);
  if (arena.find(fid) !== undefined) {
    throw new parser.CmdError("DUP");
  }
  if (arena.fighters.length >= store.MAX_FIGHTERS) {
    throw new parser.CmdError("FULL");
  }
  const x = parser.parseIntStrict(args[1]);
  const y = parser.parseIntStrict(args[2]);
  if (x < 0 || y < 0 || x >= arena.width || y >= arena.height) {
    throw new parser.CmdError("RANGE");
  }
  history.push(arena);
  arena.add(fid, x, y);
  return ["OK ADD " + fid + " " + x + " " + y + " " + store.MAX_HP];
}

function doMove(arena, history, args) {
  parser.requireArity(args, 3);
  const fid = parser.parseId(args[0]);
  const fighter = arena.find(fid);
  if (fighter === undefined) {
    throw new parser.CmdError("ID");
  }
  if (!fighter.alive) {
    throw new parser.CmdError("DEAD");
  }
  const dx = parser.parseIntStrict(args[1]);
  const dy = parser.parseIntStrict(args[2]);
  if (dx < -8 || dx > 8 || dy < -8 || dy > 8) {
    throw new parser.CmdError("ARG");
  }
  let nx = fighter.x + dx;
  let ny = fighter.y + dy;
  if (nx < 0) {
    nx = 0;
  }
  if (ny < 0) {
    ny = 0;
  }
  if (nx >= arena.width) {
    nx = arena.width - 1;
  }
  if (ny >= arena.height) {
    ny = arena.height - 1;
  }
  history.push(arena);
  arena.tick += 1;
  arena.moves += 1;
  fighter.x = nx;
  fighter.y = ny;
  return ["OK MOVE " + fid + " " + nx + " " + ny];
}

function doAttack(arena, history, args) {
  parser.requireArity(args, 2);
  const aid = parser.parseId(args[0]);
  const tid = parser.parseId(args[1]);
  const attacker = arena.find(aid);
  if (attacker === undefined) {
    throw new parser.CmdError("ID");
  }
  const target = arena.find(tid);
  if (target === undefined) {
    throw new parser.CmdError("ID");
  }
  if (aid === tid) {
    throw new parser.CmdError("ARG");
  }
  if (!attacker.alive || !target.alive) {
    throw new parser.CmdError("DEAD");
  }
  const dist = store.manhattan(attacker.x, attacker.y, target.x, target.y);
  if (dist > store.weaponRange(attacker.weapon)) {
    throw new parser.CmdError("RANGE");
  }
  const raw = store.weaponDamage(attacker.weapon) + attacker.kills * 2;
  let absorbed = Math.floor(target.armor / 3);
  if (absorbed > Math.floor(raw / 3)) {
    absorbed = Math.floor(raw / 3);
  }
  const dealt = raw - absorbed;
  history.push(arena);
  arena.tick += 1;
  arena.attacks += 1;
  arena.damage += dealt;
  target.armor -= absorbed;
  target.hp -= dealt;
  const lines = [];
  if (target.hp <= 0) {
    target.hp = 0;
    target.alive = false;
    attacker.kills += 1;
    arena.kills += 1;
    lines.push("ELIM " + tid + " " + aid);
  }
  lines.unshift("OK ATTACK " + aid + " " + tid + " " + dealt + " " + target.hp);
  return lines;
}

function doPickup(arena, history, args) {
  parser.requireArity(args, 2);
  const fid = parser.parseId(args[0]);
  const kind = args[1];
  if (store.WEAPONS[kind] === undefined && kind !== "ARMOR" && kind !== "MEDKIT") {
    throw new parser.CmdError("ARG");
  }
  const fighter = arena.find(fid);
  if (fighter === undefined) {
    throw new parser.CmdError("ID");
  }
  if (!fighter.alive) {
    throw new parser.CmdError("DEAD");
  }
  history.push(arena);
  arena.tick += 1;
  arena.pickups += 1;
  if (kind === "ARMOR") {
    fighter.armor += 25;
    if (fighter.armor > store.MAX_ARMOR) {
      fighter.armor = store.MAX_ARMOR;
    }
  } else if (kind === "MEDKIT") {
    fighter.hp += 30;
    if (fighter.hp > store.MAX_HP) {
      fighter.hp = store.MAX_HP;
    }
  } else {
    fighter.weapon = kind;
  }
  return ["OK PICKUP " + fid + " " + kind + " " + fighter.hp + " " + fighter.armor + " " + fighter.weapon];
}

module.exports = { doAdd, doMove, doAttack, doPickup };
