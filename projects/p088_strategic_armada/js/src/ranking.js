"use strict";

const parser = require("./parser");

const DEFAULT_TOP = 5;
const MAX_TOP = 20;

function score_of(ship) {
  return ship.power * 10 + ship.hull * 3 + ship.upgrades * 7;
}

function rank_key(a, b) {
  const delta = score_of(b) - score_of(a);
  if (delta !== 0) {
    return delta;
  }
  if (a.sid < b.sid) {
    return -1;
  }
  if (a.sid > b.sid) {
    return 1;
  }
  return 0;
}

function rank_ships(state) {
  const ships = [];
  for (const sid of state.ordered_ids()) {
    ships.push(state.find(sid));
  }
  ships.sort(rank_key);
  return ships;
}

function cmd_rank(state, args) {
  if (args.length > 1) {
    return ["ERR SYNTAX"];
  }
  let limit = DEFAULT_TOP;
  if (args.length === 1) {
    const value = parser.parse_int(args[0]);
    if (value === null) {
      return ["ERR ARGS"];
    }
    if (value <= 0) {
      return ["ERR RANGE"];
    }
    limit = value;
  }
  if (limit > MAX_TOP) {
    limit = MAX_TOP;
  }
  const ships = rank_ships(state);
  if (ships.length < limit) {
    limit = ships.length;
  }
  const lines = [`OK RANK n=${limit}`];
  for (let index = 0; index < limit; index += 1) {
    const ship = ships[index];
    lines.push(`R ${index + 1} ${ship.sid} ${score_of(ship)}`);
  }
  return lines;
}

module.exports = { DEFAULT_TOP, MAX_TOP, score_of, rank_key, rank_ships, cmd_rank };
