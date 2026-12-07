"use strict";

// State transitions for BUILD, RESEARCH, COLONY and RAID.

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function finishTick(game) {
  game.tick += 1;
  game.credits += store.income(game);
  return game.tick;
}

function cmdBuild(game, tokens) {
  if (!parser.arity(tokens, 3)) {
    return "ERR SYNTAX";
  }
  const sid = parser.parseStrictInt(tokens[1], 1, store.MAX_SHIP_ID);
  if (sid === null) {
    return "ERR ARG";
  }
  const cls = parser.classIndex(tokens[2]);
  if (cls < 0) {
    return "ERR CLASS";
  }
  if (game.ships[sid] !== undefined) {
    return "ERR DUP";
  }
  const row = store.shipClass(cls);
  if (game.credits < row[1]) {
    return "ERR CREDITS";
  }
  history.push(game);
  game.credits -= row[1];
  game.ships[sid] = {
    id: sid,
    cls: cls,
    hull: row[2] + store.techLevel(game, 3) * store.TECHS[2][2],
  };
  finishTick(game);
  return "OK BUILD id=" + sid + " class=" + row[0] + " credits=" + game.credits;
}

function cmdResearch(game, tokens) {
  if (!parser.arity(tokens, 3)) {
    return "ERR SYNTAX";
  }
  const tid = parser.parseStrictInt(tokens[1], 1, 3);
  const tier = parser.parseStrictInt(tokens[2], 1, 3);
  if (tid === null || tier === null) {
    return "ERR ARG";
  }
  const level = store.techLevel(game, tid);
  if (tier !== level + 1) {
    return "ERR SEQ";
  }
  const row = store.TECHS[tid - 1];
  const cost = row[1] * tier;
  if (game.credits < cost) {
    return "ERR CREDITS";
  }
  history.push(game);
  game.credits -= cost;
  game.tech[tid] = tier;
  if (tid === 3) {
    for (const sid of Object.keys(game.ships)) {
      game.ships[sid].hull += row[2];
    }
  }
  finishTick(game);
  return "OK RESEARCH tech=" + row[0] + " level=" + tier + " credits=" + game.credits;
}

function cmdColony(game, tokens) {
  if (!parser.arity(tokens, 4)) {
    return "ERR SYNTAX";
  }
  const pid = parser.parseStrictInt(tokens[1], 1, 6);
  const sid = parser.parseStrictInt(tokens[2], 1, store.MAX_SHIP_ID);
  const pop = parser.parseStrictInt(tokens[3], 1, 500);
  if (pid === null || sid === null || pop === null) {
    return "ERR ARG";
  }
  const row = store.planet(pid);
  if (row === null) {
    return "ERR PLANET";
  }
  if (game.ships[sid] === undefined) {
    return "ERR NOENT";
  }
  if (game.colonies[pid] !== undefined) {
    return "ERR EXISTS";
  }
  const fuelCost = row[2] + Math.floor((pop + 9) / 10);
  const supply = 40 + pop * 5;
  if (game.fuel < fuelCost) {
    return "ERR FUEL";
  }
  if (game.credits < supply) {
    return "ERR CREDITS";
  }
  history.push(game);
  game.fuel -= fuelCost;
  game.credits -= supply;
  game.colonies[pid] = { pid: pid, sid: sid, pop: pop };
  finishTick(game);
  return (
    "OK COLONY planet=" + row[1] + " pid=" + pid + " pop=" + pop +
    " credits=" + game.credits + " fuel=" + game.fuel
  );
}

function cmdRaid(game, tokens) {
  if (!parser.arity(tokens, 3)) {
    return "ERR SYNTAX";
  }
  const pid = parser.parseStrictInt(tokens[1], 1, 6);
  const sid = parser.parseStrictInt(tokens[2], 1, store.MAX_SHIP_ID);
  if (pid === null || sid === null) {
    return "ERR ARG";
  }
  const row = store.planet(pid);
  if (row === null) {
    return "ERR PLANET";
  }
  if (game.ships[sid] === undefined) {
    return "ERR NOENT";
  }
  if (game.colonies[pid] !== undefined) {
    return "ERR EXISTS";
  }
  const fuelCost = Math.floor(row[2] / 2) + 1;
  if (game.fuel < fuelCost) {
    return "ERR FUEL";
  }
  history.push(game);
  game.fuel -= fuelCost;
  const ship = game.ships[sid];
  const attack = store.power(game, ship);
  let damage = 0;
  let reward = 0;
  let result = "LOSE";
  if (attack >= row[3]) {
    result = "WIN";
    reward = row[4] * 2;
    damage = Math.floor(row[3] / 4);
    game.credits += reward;
  } else {
    damage = row[3] - attack;
  }
  ship.hull -= damage;
  let status = "ALIVE";
  if (ship.hull <= 0) {
    delete game.ships[sid];
    status = "DESTROYED";
  }
  finishTick(game);
  return (
    "OK RAID planet=" + row[1] + " result=" + result + " damage=" + damage +
    " reward=" + reward + " credits=" + game.credits + " ship=" + status
  );
}

module.exports = { finishTick, cmdBuild, cmdResearch, cmdColony, cmdRaid };
