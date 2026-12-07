"use strict";

const MODES = { WALK: 0, BIKE: 15, BUS: 40, CAR: 80 };
const FIELDS = ["MODE", "ORIGIN", "DEST", "DIST", "MINUTES", "COST", "TRAFFIC"];
const LIMITS = {
  DIST: [1, 1000000],
  MINUTES: [1, 10000],
  COST: [0, 1000000],
  TRAFFIC: [0, 100],
};

function validToken(text) {
  if (text.length < 1 || text.length > 24) {
    return false;
  }
  for (const ch of text) {
    if (!/[A-Za-z0-9_-]/.test(ch)) {
      return false;
    }
  }
  return true;
}

function parseInteger(text) {
  if (!text) {
    return null;
  }
  let start = 0;
  if (text[0] === "+" || text[0] === "-") {
    start = 1;
  }
  if (start === text.length) {
    return null;
  }
  for (let i = start; i < text.length; i += 1) {
    const ch = text[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < -1000000000000 || value > 1000000000000) {
    return null;
  }
  return value;
}

function parseBounded(text, low, high) {
  const value = parseInteger(text);
  if (value === null) {
    return [false, 0, "ARG"];
  }
  if (value < low || value > high) {
    return [false, 0, "RANGE"];
  }
  return [true, value, ""];
}

function modeCode(text) {
  const key = text.toUpperCase();
  return Object.prototype.hasOwnProperty.call(MODES, key) ? MODES[key] : -1;
}

function modeOk(text) {
  return text === "*" || modeCode(text) >= 0;
}

function fieldName(text) {
  const name = text.toUpperCase();
  return FIELDS.includes(name) ? name : "";
}

function parseRouteArgs(args) {
  if (args.length !== 8) {
    return [null, "SYNTAX"];
  }
  const [rid, mode, origin, dest, dist, minutes, cost, traffic] = args;
  if (!validToken(rid) || !validToken(origin) || !validToken(dest)) {
    return [null, "ARG"];
  }
  if (modeCode(mode) < 0) {
    return [null, "MODE"];
  }
  const values = {};
  const numeric = [["DIST", dist], ["MINUTES", minutes], ["COST", cost], ["TRAFFIC", traffic]];
  for (const [name, token] of numeric) {
    const [ok, value, code] = parseBounded(token, LIMITS[name][0], LIMITS[name][1]);
    if (!ok) {
      return [null, code];
    }
    values[name] = value;
  }
  return [{
    id: rid, mode: mode.toUpperCase(), origin, dest,
    dist: values.DIST, minutes: values.MINUTES,
    cost: values.COST, traffic: values.TRAFFIC,
  }, ""];
}

module.exports = {
  MODES, FIELDS, LIMITS, validToken, parseInteger, parseBounded,
  modeCode, modeOk, fieldName, parseRouteArgs,
};
