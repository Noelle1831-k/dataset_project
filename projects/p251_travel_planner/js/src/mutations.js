"use strict";

const history = require("./history");
const { parseInteger, parseMode, validName } = require("./parser");
const { cloneLeg } = require("./store");

const DIST_MIN = 1;
const DIST_MAX = 100000;
const COST_MIN = 0;
const COST_MAX = 100000000;
const MINS_MIN = 1;
const MINS_MAX = 1000000;
const TRAFFIC_MIN = 0;
const TRAFFIC_MAX = 10000;
const UPD_FIELDS = ["MODE", "DIST", "COST", "MINS", "TRAFFIC"];

function checkInt(token, low, high) {
  const value = parseInteger(token);
  if (value === null) {
    return [null, "ERR SYNTAX"];
  }
  if (value < low || value > high) {
    return [null, "ERR RANGE"];
  }
  return [value, null];
}

function buildLeg(legId, src, dst, mode, dist, cost, mins, traffic) {
  return { id: legId, src, dst, mode, dist, cost, mins, traffic };
}

function cmdAdd(store, args) {
  if (args.length !== 8) {
    return ["ERR ARGS"];
  }
  const legId = args[0];
  const src = args[1];
  const dst = args[2];
  if (!validName(legId) || !validName(src) || !validName(dst)) {
    return ["ERR SYNTAX"];
  }
  const mode = parseMode(args[3]);
  if (mode === null) {
    return ["ERR SYNTAX"];
  }
  if (src === dst) {
    return ["ERR RANGE"];
  }
  const fields = [
    [args[4], DIST_MIN, DIST_MAX],
    [args[5], COST_MIN, COST_MAX],
    [args[6], MINS_MIN, MINS_MAX],
    [args[7], TRAFFIC_MIN, TRAFFIC_MAX]
  ];
  const values = [];
  for (let i = 0; i < fields.length; i += 1) {
    const [value, code] = checkInt(fields[i][0], fields[i][1], fields[i][2]);
    if (code !== null) {
      return [code];
    }
    values.push(value);
  }
  if (store.has(legId)) {
    return ["ERR DUP_ID"];
  }
  const leg = buildLeg(legId, src, dst, mode, values[0], values[1], values[2], values[3]);
  store.put(leg);
  history.record(store, "ADD", null, leg);
  return ["OK ADD " + legId];
}

function cmdUpdate(store, args) {
  if (args.length !== 3) {
    return ["ERR ARGS"];
  }
  const legId = args[0];
  const field = args[1];
  const token = args[2];
  if (!validName(legId)) {
    return ["ERR SYNTAX"];
  }
  if (UPD_FIELDS.indexOf(field) < 0) {
    return ["ERR FIELD"];
  }
  if (!store.has(legId)) {
    return ["ERR NOT_FOUND"];
  }
  const current = store.get(legId);
  const updated = cloneLeg(current);
  if (field === "MODE") {
    const mode = parseMode(token);
    if (mode === null) {
      return ["ERR SYNTAX"];
    }
    updated.mode = mode;
  } else {
    const limits = {
      DIST: [DIST_MIN, DIST_MAX],
      COST: [COST_MIN, COST_MAX],
      MINS: [MINS_MIN, MINS_MAX],
      TRAFFIC: [TRAFFIC_MIN, TRAFFIC_MAX]
    };
    const pair = limits[field];
    const [value, code] = checkInt(token, pair[0], pair[1]);
    if (code !== null) {
      return [code];
    }
    updated[field.toLowerCase()] = value;
  }
  store.put(updated);
  history.record(store, "UPD", current, updated);
  return ["OK UPD " + legId];
}

function cmdDelete(store, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const legId = args[0];
  if (!validName(legId)) {
    return ["ERR SYNTAX"];
  }
  if (!store.has(legId)) {
    return ["ERR NOT_FOUND"];
  }
  const current = store.get(legId);
  store.drop(legId);
  history.record(store, "DEL", current, null);
  return ["OK DEL " + legId];
}

module.exports = { cmdAdd, cmdUpdate, cmdDelete, checkInt, buildLeg };
