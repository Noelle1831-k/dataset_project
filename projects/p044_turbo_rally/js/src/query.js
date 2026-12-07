"use strict";

const { STATUS_NAMES, parseCount, parseWord } = require("./parser");
const { READY, RACING, RETIRED, ERR_ARGS, ERR_ID, ERR_NOENT } = require("./mutations");

function statusName(vehicle) {
  const code = vehicle.status;
  if (code < 0 || code >= STATUS_NAMES.length) {
    return "unknown";
  }
  return STATUS_NAMES[code];
}

function isActive(vehicle) {
  return vehicle.status === RACING || vehicle.status === READY;
}

function progress(vehicle, cap) {
  if (cap <= 0) {
    return 0;
  }
  let value = Math.floor((vehicle.done * 10000) / cap);
  if (value > 10000) {
    return 10000;
  }
  return value;
}

function describe(vehicle) {
  return `VEH ${vehicle.vid} ${vehicle.name} ${vehicle.power} ${vehicle.mass} ${vehicle.tire} ${vehicle.damage} ${vehicle.done} ${vehicle.total_ms} ${statusName(vehicle)}`;
}

function doQuery(store, tokens) {
  if (!parseCount(tokens, 2, 2)) {
    return [[ERR_ARGS], false];
  }
  if (!parseWord(tokens[1], 16)) {
    return [[ERR_ID], false];
  }
  const index = store.find(tokens[1]);
  if (index < 0) {
    return [[ERR_NOENT], false];
  }
  return [[describe(store.vehicles[index])], false];
}

function listReady(store) {
  const out = [];
  for (const vehicle of store.vehicles) {
    if (vehicle.status === READY) {
      out.push(vehicle.vid);
    }
  }
  return out;
}

function retiredCount(store) {
  let total = 0;
  for (const vehicle of store.vehicles) {
    if (vehicle.status === RETIRED) {
      total += 1;
    }
  }
  return total;
}

module.exports = {
  statusName, isActive, progress, describe, doQuery, listReady, retiredCount,
};
