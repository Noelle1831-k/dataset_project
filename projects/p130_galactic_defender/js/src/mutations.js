"use strict";

const { parseBounded, parseIntStrict } = require("./parser");
const { Ship, addShip, findShip, planetValue } = require("./store");

function deploy(state, history, args) {
  if (args.length !== 5) {
    return "ERR BAD_ARG";
  }
  const shipId = parseBounded(args[0], 1, 999999);
  const planet = parseBounded(args[1], 1, state.planetCount);
  const attack = parseBounded(args[2], 1, 999);
  const hull = parseBounded(args[3], 1, 999);
  const fuel = parseBounded(args[4], 0, 999);
  if (shipId === null || planet === null || attack === null || hull === null || fuel === null) {
    return "ERR BAD_ARG";
  }
  if (findShip(state, shipId) !== null) {
    return "ERR DUP_SHIP";
  }
  if (state.ships.length >= state.capacity()) {
    return "ERR CAPACITY";
  }
  history.record(state);
  addShip(state, new Ship(shipId, planet, attack, hull, fuel));
  return "OK DEPLOY " + shipId + " " + planet;
}

function move(state, history, args) {
  if (args.length !== 2) {
    return "ERR BAD_ARG";
  }
  const shipId = parseIntStrict(args[0]);
  const dest = parseIntStrict(args[1]);
  if (shipId === null || dest === null) {
    return "ERR BAD_ARG";
  }
  const ship = findShip(state, shipId);
  if (ship === null) {
    return "ERR UNKNOWN_SHIP";
  }
  if (dest < 1 || dest > state.planetCount) {
    return "ERR PLANET";
  }
  if (ship.alive !== 1) {
    return "ERR DEAD";
  }
  if (ship.planet === dest) {
    return "ERR SAME_PLANET";
  }
  const direct = Math.abs(ship.planet - dest);
  const hops = Math.min(direct, state.planetCount - direct);
  const cost = hops * 2 + 1;
  if (ship.fuel < cost) {
    return "ERR FUEL";
  }
  history.record(state);
  ship.fuel -= cost;
  ship.planet = dest;
  return "OK MOVE " + shipId + " " + dest + " " + cost;
}

function engage(state, history, args) {
  if (args.length !== 2) {
    return "ERR BAD_ARG";
  }
  const attackerId = parseIntStrict(args[0]);
  const targetId = parseIntStrict(args[1]);
  if (attackerId === null || targetId === null) {
    return "ERR BAD_ARG";
  }
  const attacker = findShip(state, attackerId);
  const target = findShip(state, targetId);
  if (attacker === null || target === null) {
    return "ERR UNKNOWN_SHIP";
  }
  if (attackerId === targetId) {
    return "ERR SELF";
  }
  if (attacker.alive !== 1 || target.alive !== 1) {
    return "ERR DEAD";
  }
  if (attacker.planet !== target.planet) {
    return "ERR RANGE";
  }
  history.record(state);
  const defense = Math.floor(planetValue(target.planet, state.planetCount) / 2);
  let damage = attacker.attack + attacker.kills * 2 - defense;
  if (damage < 1) {
    damage = 1;
  }
  target.hull -= damage;
  let destroyed = 0;
  if (target.hull <= 0) {
    target.hull = 0;
    target.alive = 0;
    attacker.kills += 1;
    destroyed = 1;
  }
  return "OK ENGAGE " + attackerId + " " + targetId + " " + damage + " " + destroyed;
}

module.exports = { deploy, move, engage };
