"use strict";

const { STATUS_NAMES, parseInteger, parseCount, inRange } = require("./parser");
const {
  READY, RACING, FINISHED, RETIRED,
  ERR_ARGS, ERR_NUM, ERR_RANGE,
} = require("./mutations");
const { CAPACITY } = require("./store");

function statusName(vehicle) {
  return STATUS_NAMES[vehicle.status];
}

function rankKey(vehicle) {
  const code = vehicle.status;
  if (code === FINISHED) {
    return [0, vehicle.total_ms, 0, vehicle.vid];
  }
  if (code === RACING) {
    return [1, -vehicle.done, vehicle.total_ms, vehicle.vid];
  }
  if (code === READY) {
    return [2, 0, 0, vehicle.vid];
  }
  return [3, -vehicle.done, 0, vehicle.vid];
}

function compareRank(left, right) {
  const a = rankKey(left);
  const b = rankKey(right);
  if (a[0] !== b[0]) {
    return a[0] - b[0];
  }
  if (a[1] !== b[1]) {
    return a[1] - b[1];
  }
  if (a[2] !== b[2]) {
    return a[2] - b[2];
  }
  if (a[3] < b[3]) {
    return -1;
  }
  if (a[3] > b[3]) {
    return 1;
  }
  return 0;
}

function ordered(store) {
  return store.vehicles.slice().sort(compareRank);
}

function top(store, limit) {
  const rows = ordered(store);
  if (rows.length > limit) {
    return rows.slice(0, limit);
  }
  return rows;
}

function formatRow(position, vehicle) {
  return `${position} ${vehicle.vid} ${statusName(vehicle)} ${vehicle.total_ms} ${vehicle.damage}`;
}

function doRank(store, tokens) {
  if (!parseCount(tokens, 1, 2)) {
    return [[ERR_ARGS], false];
  }
  let limit = CAPACITY;
  if (tokens.length === 2) {
    const [value, ok] = parseInteger(tokens[1]);
    if (!ok) {
      return [[ERR_NUM], false];
    }
    if (!inRange(value, 1, CAPACITY)) {
      return [[ERR_RANGE], false];
    }
    limit = value;
  }
  const rows = top(store, limit);
  const lines = [`RANK ${rows.length}`];
  let position = 1;
  for (const vehicle of rows) {
    lines.push(formatRow(position, vehicle));
    position += 1;
  }
  return [lines, false];
}

function finishedRows(store) {
  const out = [];
  for (const vehicle of ordered(store)) {
    if (vehicle.status === FINISHED) {
      out.push(vehicle);
    }
  }
  return out;
}

module.exports = {
  statusName, rankKey, compareRank, ordered, top, formatRow, doRank, finishedRows,
};
