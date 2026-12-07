"use strict";

// Deterministic multi-key ranking with explicit score/position/id tie-breaks.

const { arityOk, compareIds, parseInteger } = require("./parser");
const { vehicleScore } = require("./store");

const RANK_LIMIT = 1000;

function ordered(state) {
  const items = [];
  const keys = state.ids();
  for (let i = 0; i < keys.length; i += 1) {
    const veh = state.find(keys[i]);
    items.push({
      score: vehicleScore(veh, state.trackLen),
      pos: veh.pos,
      id: veh.id,
      speed: veh.speed,
    });
  }
  items.sort((a, b) => {
    if (a.score !== b.score) {
      return b.score - a.score;
    }
    if (a.pos !== b.pos) {
      return b.pos - a.pos;
    }
    return compareIds(a.id, b.id);
  });
  return items;
}

function leaderId(state) {
  if (state.vehicles.size === 0) {
    return "-";
  }
  const rows = ordered(state);
  return rows[0].id;
}

function applyRank(state, args) {
  if (args.length > 1) {
    return "ERR ARGS";
  }
  let limit = RANK_LIMIT;
  if (args.length === 1) {
    const val = parseInteger(args[0]);
    if (val === null) {
      return "ERR ARGS";
    }
    if (val < 1 || val > RANK_LIMIT) {
      return "ERR RANGE";
    }
    limit = val;
  }
  if (state.vehicles.size === 0) {
    return "ERR EMPTY";
  }
  const rows = ordered(state);
  const count = Math.min(limit, rows.length);
  const out = [`RANK ${count}`];
  let index = 0;
  for (let i = 0; i < rows.length; i += 1) {
    if (index >= limit) {
      break;
    }
    index += 1;
    const row = rows[i];
    out.push(`${index} ${row.id} ${row.score} ${row.pos} ${row.speed}`);
  }
  return out;
}

module.exports = {
  RANK_LIMIT,
  ordered,
  leaderId,
  applyRank,
};
