"use strict";

const lexer = require("./lexer");

const RANK_FIELDS = ["k", "type", "minposture", "maxrisk"];
const RANK_DEFAULT_K = 5;
const RANK_MAX_K = 50;
const RANK_TYPES = ["laptop", "mobile", "server"];

function matches(device, devType, minPosture, maxRisk) {
  if (devType !== null && device.devType !== devType) {
    return false;
  }
  if (minPosture !== null && device.posture < minPosture) {
    return false;
  }
  if (maxRisk !== null && device.risk > maxRisk) {
    return false;
  }
  return true;
}

function collect(devices, devType, minPosture, maxRisk) {
  const rows = [];
  for (let i = 0; i < devices.length; i += 1) {
    if (matches(devices[i], devType, minPosture, maxRisk)) {
      rows.push(devices[i]);
    }
  }
  return rows;
}

function compareRows(left, right) {
  if (left.risk !== right.risk) {
    return right.risk - left.risk;
  }
  if (left.threats !== right.threats) {
    return right.threats - left.threats;
  }
  if (left.devId < right.devId) {
    return -1;
  }
  if (left.devId > right.devId) {
    return 1;
  }
  return 0;
}

function order(rows) {
  return rows.slice().sort(compareRows);
}

function rank(devices, devType, minPosture, maxRisk, k) {
  const matched = collect(devices, devType, minPosture, maxRisk);
  const rows = order(matched).slice(0, k);
  return { rows, total: matched.length };
}

function parseBounds(fields) {
  const bounds = { type: null, minposture: null, maxrisk: null, k: RANK_DEFAULT_K };
  if (Object.prototype.hasOwnProperty.call(fields, "type")) {
    if (RANK_TYPES.indexOf(fields.type) < 0) {
      return { bounds: null, err: "ARG" };
    }
    bounds.type = fields.type;
  }
  const bounded = [
    ["minposture", 100],
    ["maxrisk", 10000],
  ];
  for (let i = 0; i < bounded.length; i += 1) {
    const key = bounded[i][0];
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      const value = lexer.decodeInt(fields[key]);
      if (value === null) {
        return { bounds: null, err: "ARG" };
      }
      if (value > bounded[i][1]) {
        return { bounds: null, err: "RANGE" };
      }
      bounds[key] = value;
    }
  }
  if (Object.prototype.hasOwnProperty.call(fields, "k")) {
    const value = lexer.decodeInt(fields.k);
    if (value === null) {
      return { bounds: null, err: "ARG" };
    }
    if (value < 1 || value > RANK_MAX_K) {
      return { bounds: null, err: "RANGE" };
    }
    bounds.k = value;
  }
  return { bounds, err: null };
}

function render(rows, total) {
  if (rows.length === 0) {
    return ["RANK EMPTY"];
  }
  const lines = [];
  for (let i = 0; i < rows.length; i += 1) {
    const device = rows[i];
    lines.push(
      `RANK ${i + 1} id=${device.devId} risk=${device.risk} threats=${device.threats} posture=${device.posture}`
    );
  }
  lines.push(`RANK TOTAL ${total}`);
  return lines;
}

module.exports = {
  RANK_FIELDS,
  RANK_DEFAULT_K,
  RANK_MAX_K,
  matches,
  collect,
  order,
  rank,
  parseBounds,
  render,
};
