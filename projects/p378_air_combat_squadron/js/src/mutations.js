"use strict";

const { parseInteger, parseWord, validClass, validStatField, MAX_STAT } = require("./parser");
const { Plane } = require("./store");

const ADD_COST_LIMIT = 100000;
const UPGRADE_UNIT_COST = 12;
const MISSION_ROUND_LIMIT = 24;

function maxOf(a, b) {
  return a > b ? a : b;
}

function resolveDogfight(plane, enemyHp, enemyAtk, enemyDef) {
  let planeHp = 100 + plane.defense;
  let hpLeft = enemyHp;
  let rounds = 0;
  while (rounds < MISSION_ROUND_LIMIT && hpLeft > 0 && planeHp > 0) {
    rounds += 1;
    hpLeft -= maxOf(1, plane.atk * 2 - enemyDef);
    if (hpLeft <= 0) {
      break;
    }
    planeHp -= maxOf(1, enemyAtk - Math.floor(plane.defense / 2));
  }
  let damage = 100 + plane.defense - planeHp;
  if (damage < 0) {
    damage = 0;
  }
  const win = hpLeft <= 0;
  return { win, rounds, damage };
}

function cmdAdd(sq, args, hist) {
  if (!sq.active) {
    return "ERR NO_INIT";
  }
  if (args.length !== 7) {
    return "ERR ARG";
  }
  const pid = parseWord(args[1], 16);
  const cls = validClass(args[2]);
  const atk = parseInteger(args[3], 0, MAX_STAT);
  const dfn = parseInteger(args[4], 0, MAX_STAT);
  const spd = parseInteger(args[5], 0, MAX_STAT);
  const cost = parseInteger(args[6], 1, ADD_COST_LIMIT);
  if (pid === null || cls === null) {
    return "ERR ARG";
  }
  if (atk === null || dfn === null || spd === null || cost === null) {
    return "ERR ARG";
  }
  if (sq.find(pid) !== null) {
    return "ERR DUP_ID";
  }
  if (cost > sq.credits) {
    return "ERR CREDITS";
  }
  hist.push(sq);
  sq.credits -= cost;
  sq.turn += 1;
  sq.insert(new Plane(pid, cls, atk, dfn, spd, cost));
  return "OK ADD " + pid + " " + sq.credits;
}

function cmdUpgrade(sq, args, hist) {
  if (!sq.active) {
    return "ERR NO_INIT";
  }
  if (args.length !== 4) {
    return "ERR ARG";
  }
  const pid = parseWord(args[1], 16);
  const field = validStatField(args[2]);
  const amount = parseInteger(args[3], 1, 20);
  if (pid === null || field === null || amount === null) {
    return "ERR ARG";
  }
  const plane = sq.find(pid);
  if (plane === null) {
    return "ERR NO_ID";
  }
  const current = plane.fieldValue(field);
  if (current + amount > MAX_STAT) {
    return "ERR LIMIT";
  }
  const price = amount * UPGRADE_UNIT_COST;
  if (price > sq.credits) {
    return "ERR CREDITS";
  }
  hist.push(sq);
  plane.setField(field, current + amount);
  sq.credits -= price;
  sq.turn += 1;
  return "OK UPGRADE " + pid + " " + field + " " + (current + amount) + " " + sq.credits;
}

function cmdMission(sq, args, hist) {
  if (!sq.active) {
    return "ERR NO_INIT";
  }
  if (args.length !== 5) {
    return "ERR ARG";
  }
  const pid = parseWord(args[1], 16);
  const enemyHp = parseInteger(args[2], 1, 1000);
  const enemyAtk = parseInteger(args[3], 0, 100);
  const enemyDef = parseInteger(args[4], 0, 100);
  if (pid === null || enemyHp === null) {
    return "ERR ARG";
  }
  if (enemyAtk === null || enemyDef === null) {
    return "ERR ARG";
  }
  const plane = sq.find(pid);
  if (plane === null) {
    return "ERR NO_ID";
  }
  const fuelCost = 12 + Math.floor(enemyHp / 10);
  if (sq.fuel < fuelCost) {
    return "ERR FUEL";
  }
  hist.push(sq);
  sq.fuel -= fuelCost;
  sq.turn += 1;
  plane.missions += 1;
  const result = resolveDogfight(plane, enemyHp, enemyAtk, enemyDef);
  let reward = 0;
  if (result.win) {
    plane.kills += 1;
    reward = 50 + Math.floor(enemyHp / 2);
    sq.credits += reward;
  }
  plane.damage += result.damage;
  const tag = result.win ? "WIN" : "LOSE";
  return "OK MISSION " + pid + " " + tag + " " + result.rounds + " " + result.damage + " " + reward;
}

module.exports = { cmdAdd, cmdUpgrade, cmdMission, resolveDogfight };
