"use strict";

const ID_RE = /^[A-Za-z0-9_-]{1,12}$/;
const NAME_RE = /^[A-Za-z0-9_.-]{1,20}$/;
const ARITY = {
  CREATE: 2,
  ADD: 3,
  DEL: 2,
  LIST: 0,
  RANGE: 3,
  STATS: 1,
  TREND: 1,
  FORECAST: 2,
  RANK: 1,
  UNDO: 0,
};

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(text, low, high) {
  if (typeof text !== "string" || text.length === 0 || text.length > 12) {
    return null;
  }
  if (!/^[+-]?[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function validId(text) {
  return ID_RE.test(text);
}

function validName(text) {
  return NAME_RE.test(text);
}

function makeError(code) {
  return { err: code };
}

function parseLine(line) {
  const parts = tokenize(line);
  if (parts.length === 0) {
    return null;
  }
  const cmd = parts[0];
  if (!Object.prototype.hasOwnProperty.call(ARITY, cmd)) {
    return makeError("UNKNOWN");
  }
  if (parts.length - 1 !== ARITY[cmd]) {
    return makeError("SYNTAX");
  }
  const out = { cmd: cmd };
  if (["CREATE", "ADD", "DEL", "RANGE", "STATS", "TREND", "FORECAST"].includes(cmd)) {
    if (!validId(parts[1])) {
      return makeError("ID");
    }
    out.id = parts[1];
  }
  if (cmd === "CREATE") {
    if (!validName(parts[2])) {
      return makeError("ARGS");
    }
    out.label = parts[2];
  } else if (cmd === "ADD") {
    const x = parseInteger(parts[2], 0, 10000);
    const y = parseInteger(parts[3], -1000000, 1000000);
    if (x === null || y === null) {
      return makeError("ARGS");
    }
    out.x = x;
    out.y = y;
  } else if (cmd === "DEL") {
    const x = parseInteger(parts[2], 0, 10000);
    if (x === null) {
      return makeError("ARGS");
    }
    out.x = x;
  } else if (cmd === "RANGE") {
    const low = parseInteger(parts[2], 0, 10000);
    const high = parseInteger(parts[3], 0, 10000);
    if (low === null || high === null) {
      return makeError("ARGS");
    }
    if (low > high) {
      return makeError("RANGE");
    }
    out.lo = low;
    out.hi = high;
  } else if (cmd === "FORECAST") {
    const steps = parseInteger(parts[2], 1, 100);
    if (steps === null) {
      return makeError("ARGS");
    }
    out.steps = steps;
  } else if (cmd === "RANK") {
    const count = parseInteger(parts[1], 0, 100);
    if (count === null) {
      return makeError("ARGS");
    }
    out.k = count;
  }
  return out;
}

module.exports = { tokenize, parseInteger, validId, validName, parseLine };
