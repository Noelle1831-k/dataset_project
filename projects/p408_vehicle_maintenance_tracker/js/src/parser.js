"use strict";

const ID_MAX = 20;
const MILE_CAP = 2000000000;
const SERVICE_TYPES = ["OIL", "TIRE", "BRAKE", "INSPECT"];

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/[ \t\r\n]+/);
}

function validId(text) {
  if (text.length === 0 || text.length > ID_MAX) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (!(digit || upper || lower || code === 95 || code === 45)) {
      return false;
    }
  }
  return true;
}

function parseInteger(text) {
  if (text.length === 0) {
    return null;
  }
  let pos = 0;
  let sign = 1;
  if (text[0] === "-") {
    sign = -1;
    pos = 1;
  } else if (text[0] === "+") {
    pos = 1;
  }
  if (pos === text.length) {
    return null;
  }
  let value = 0;
  while (pos < text.length) {
    const code = text.charCodeAt(pos);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    pos += 1;
  }
  return sign * value;
}

function integer(text, low, high) {
  const value = parseInteger(text);
  if (value === null) {
    return { err: "INT" };
  }
  if (value < low || value > high) {
    return { err: "RANGE" };
  }
  return { value: value };
}

function parseCommand(tokens) {
  if (tokens.length === 0) {
    return { cmd: "" };
  }
  const cmd = tokens[0];
  if (cmd === "QUIT") {
    if (tokens.length !== 1) {
      return { err: "ARGS" };
    }
    return { cmd: "QUIT" };
  }
  if (cmd === "ADD") {
    if (tokens.length !== 4) {
      return { err: "ARGS" };
    }
    if (!validId(tokens[1])) {
      return { err: "ID" };
    }
    const interval = integer(tokens[2], 1, 1000000);
    if (interval.err) {
      return { err: interval.err };
    }
    const odo = integer(tokens[3], 0, MILE_CAP);
    if (odo.err) {
      return { err: odo.err };
    }
    return { cmd: cmd, args: { vid: tokens[1], interval: interval.value,
      odometer: odo.value } };
  }
  if (cmd === "SERVICE") {
    if (tokens.length !== 5) {
      return { err: "ARGS" };
    }
    if (!validId(tokens[1])) {
      return { err: "ID" };
    }
    const mileage = integer(tokens[2], 0, MILE_CAP);
    if (mileage.err) {
      return { err: mileage.err };
    }
    const cost = integer(tokens[3], 0, 1000000000);
    if (cost.err) {
      return { err: cost.err };
    }
    if (SERVICE_TYPES.indexOf(tokens[4]) < 0) {
      return { err: "TYPE" };
    }
    return { cmd: cmd, args: { vid: tokens[1], mileage: mileage.value,
      cost: cost.value, stype: tokens[4] } };
  }
  if (cmd === "DRIVE") {
    if (tokens.length !== 3) {
      return { err: "ARGS" };
    }
    if (!validId(tokens[1])) {
      return { err: "ID" };
    }
    const miles = integer(tokens[2], 1, 1000000000);
    if (miles.err) {
      return { err: miles.err };
    }
    return { cmd: cmd, args: { vid: tokens[1], miles: miles.value } };
  }
  if (cmd === "DUE") {
    if (tokens.length !== 2) {
      return { err: "ARGS" };
    }
    const span = integer(tokens[1], 0, MILE_CAP);
    if (span.err) {
      return { err: span.err };
    }
    return { cmd: cmd, args: { span: span.value } };
  }
  if (cmd === "HIST") {
    if (tokens.length !== 2) {
      return { err: "ARGS" };
    }
    if (!validId(tokens[1])) {
      return { err: "ID" };
    }
    return { cmd: cmd, args: { vid: tokens[1] } };
  }
  if (cmd === "RANK") {
    if (tokens.length !== 2) {
      return { err: "ARGS" };
    }
    const top = integer(tokens[1], 1, 1000);
    if (top.err) {
      return { err: top.err };
    }
    return { cmd: cmd, args: { top: top.value } };
  }
  if (cmd === "UNDO") {
    if (tokens.length !== 1) {
      return { err: "ARGS" };
    }
    return { cmd: cmd, args: {} };
  }
  return { err: "CMD" };
}

module.exports = { splitLine, validId, parseInteger, integer, parseCommand,
  SERVICE_TYPES, MILE_CAP };
