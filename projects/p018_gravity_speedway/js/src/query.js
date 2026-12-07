"use strict";

// Read-only queries: vehicle lookup, ordered listing and track summary.

const { arityOk, parseId } = require("./parser");
const { vehicleScore } = require("./store");

function findOrError(state, token) {
  const vid = parseId(token);
  if (vid === null) {
    return [null, "ERR ID"];
  }
  const veh = state.find(vid);
  if (!veh) {
    return [null, "ERR NOVEH"];
  }
  return [veh, null];
}

function applyQuery(state, args) {
  if (!arityOk(args, 1)) {
    return "ERR ARGS";
  }
  const found = findOrError(state, args[0]);
  if (found[1] !== null) {
    return found[1];
  }
  const veh = found[0];
  const score = vehicleScore(veh, state.trackLen);
  return `VEH ${veh.id} ${veh.pos} ${veh.speed} ${veh.energy} ${veh.accel} ` +
    `${veh.handling} ${veh.mass} ${veh.spins} ${veh.status} ${score}`;
}

function listRows(state) {
  const rows = [];
  const keys = state.ids();
  for (let i = 0; i < keys.length; i += 1) {
    const veh = state.find(keys[i]);
    rows.push(`ROW ${veh.id} ${veh.pos} ${veh.speed} ${veh.status}`);
  }
  return rows;
}

function applyList(state, args) {
  if (!arityOk(args, 0)) {
    return "ERR ARGS";
  }
  const rows = listRows(state);
  return [`LIST ${rows.length}`].concat(rows);
}

function applyTrack(state, args) {
  if (!arityOk(args, 0)) {
    return "ERR ARGS";
  }
  return `TRACK ${state.trackLen} ${state.baseEnergy} ${state.hazards.size} ` +
    `${state.vehicles.size} ${state.tick}`;
}

module.exports = {
  findOrError,
  applyQuery,
  listRows,
  applyList,
  applyTrack,
};
