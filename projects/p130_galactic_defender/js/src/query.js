"use strict";

const { computeStats } = require("./analytics");
const { parseBounded, parseIntStrict } = require("./parser");
const { rankShips } = require("./ranking");
const { findShip, planetValue, shipIdsAt } = require("./store");

function queryShip(state, args) {
  if (args.length !== 1) {
    return "ERR BAD_ARG";
  }
  const shipId = parseBounded(args[0], 1, 999999);
  if (shipId === null) {
    return "ERR BAD_ARG";
  }
  const ship = findShip(state, shipId);
  if (ship === null) {
    return "ERR UNKNOWN_SHIP";
  }
  return "SHIP " + ship.id + " " + ship.planet + " " + ship.attack + " " +
    ship.hull + " " + ship.fuel + " " + ship.kills + " " + ship.alive;
}

function queryPlanet(state, args) {
  if (args.length !== 1) {
    return "ERR BAD_ARG";
  }
  const planet = parseIntStrict(args[0]);
  if (planet === null) {
    return "ERR BAD_ARG";
  }
  if (planet < 1 || planet > state.planetCount) {
    return "ERR PLANET";
  }
  const value = planetValue(planet, state.planetCount);
  const ids = shipIdsAt(state, planet);
  const parts = ["PLANET", String(planet), String(value), String(ids.length)];
  for (const shipId of ids) {
    parts.push(String(shipId));
  }
  return parts.join(" ");
}

function queryTop(state, args) {
  if (args.length !== 1) {
    return "ERR BAD_ARG";
  }
  const count = parseIntStrict(args[0]);
  if (count === null || count < 0 || count > 512) {
    return "ERR BAD_ARG";
  }
  const entries = rankShips(state);
  let limit = count;
  if (limit > entries.length) {
    limit = entries.length;
  }
  const lines = ["RANK " + limit];
  let index = 0;
  while (index < limit) {
    const item = entries[index];
    const score = item.kills * 1000 + item.attack * 10 + item.hull;
    lines.push("RANK " + (index + 1) + " " + item.id + " " + score + " " +
      item.kills + " " + item.attack + " " + item.hull + " " + item.planet);
    index += 1;
  }
  return lines.join("\n");
}

function queryStats(state, args) {
  if (args.length !== 0) {
    return "ERR BAD_ARG";
  }
  const stats = computeStats(state);
  return "STATS " + stats.ships + " " + stats.alive + " " + stats.totalAttack +
    " " + stats.totalHull + " " + stats.totalFuel + " " + stats.kills + " " +
    stats.meanAttack + " " + stats.medianAttack + " " + stats.bestPlanet +
    " " + stats.bestScore;
}

function handleQuery(state, args) {
  if (args.length < 1) {
    return "ERR BAD_ARG";
  }
  const kind = args[0].toUpperCase();
  const rest = args.slice(1);
  if (kind === "SHIP") {
    return queryShip(state, rest);
  }
  if (kind === "PLANET") {
    return queryPlanet(state, rest);
  }
  if (kind === "TOP") {
    return queryTop(state, rest);
  }
  if (kind === "STATS") {
    return queryStats(state, rest);
  }
  return "ERR BAD_SYNTAX";
}

module.exports = { handleQuery, queryShip, queryPlanet, queryTop, queryStats };
