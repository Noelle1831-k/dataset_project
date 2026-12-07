"use strict";

const KINDS = ["border", "frame", "ornament", "pattern"];
const MAX_ID = 20;
const MAX_COLOR = 16;

function tokenize(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  return stripped.split(/\s+/);
}

function isIdent(text) {
  if (text.length < 1 || text.length > MAX_ID) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (!(digit || upper || lower || code === 95)) {
      return false;
    }
  }
  return true;
}

function isColor(text) {
  if (text.length < 1 || text.length > MAX_COLOR) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 97 || code > 122) {
      return false;
    }
  }
  return true;
}

function parseIntBounded(text, low, high) {
  if (text.length === 0) {
    return null;
  }
  let pos = 0;
  let sign = 1;
  if (text[0] === "-" || text[0] === "+") {
    sign = text[0] === "-" ? -1 : 1;
    pos = 1;
  }
  if (pos >= text.length) {
    return null;
  }
  let value = 0;
  while (pos < text.length) {
    const code = text.charCodeAt(pos);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + code - 48;
    pos += 1;
  }
  value *= sign;
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parseMutation(fields) {
  const command = fields[0];
  if (command === "DEF") {
    if (fields.length !== 6) {
      return "ARGS";
    }
    const ident = fields[1];
    const kind = fields[2];
    const color = fields[5];
    if (!isIdent(ident) || !isColor(color)) {
      return "FORMAT";
    }
    if (!KINDS.includes(kind)) {
      return "KIND";
    }
    const width = parseIntBounded(fields[3], 1, 1000);
    const height = parseIntBounded(fields[4], 1, 1000);
    if (width === null || height === null) {
      return "RANGE";
    }
    return { command: command, args: [ident, kind, width, height, color] };
  }
  if (command === "ADD") {
    if (fields.length !== 6) {
      return "ARGS";
    }
    if (!isIdent(fields[1]) || !isIdent(fields[2])) {
      return "FORMAT";
    }
    const x = parseIntBounded(fields[3], 0, 1000000);
    const y = parseIntBounded(fields[4], 0, 1000000);
    const scale = parseIntBounded(fields[5], 1, 10);
    if (x === null || y === null || scale === null) {
      return "RANGE";
    }
    return { command: command, args: [fields[1], fields[2], x, y, scale] };
  }
  if (command === "MOVE") {
    if (fields.length !== 4) {
      return "ARGS";
    }
    if (!isIdent(fields[1])) {
      return "FORMAT";
    }
    const x = parseIntBounded(fields[2], 0, 1000000);
    const y = parseIntBounded(fields[3], 0, 1000000);
    if (x === null || y === null) {
      return "RANGE";
    }
    return { command: command, args: [fields[1], x, y] };
  }
  if (command === "SCALE") {
    if (fields.length !== 3) {
      return "ARGS";
    }
    if (!isIdent(fields[1])) {
      return "FORMAT";
    }
    const scale = parseIntBounded(fields[2], 1, 10);
    if (scale === null) {
      return "RANGE";
    }
    return { command: command, args: [fields[1], scale] };
  }
  if (command === "DEL") {
    if (fields.length !== 2) {
      return "ARGS";
    }
    if (!isIdent(fields[1])) {
      return "FORMAT";
    }
    return { command: command, args: [fields[1]] };
  }
  if (command === "UNDO") {
    if (fields.length !== 2) {
      return "ARGS";
    }
    const amount = parseIntBounded(fields[1], 1, 1000000);
    if (amount === null) {
      return "RANGE";
    }
    return { command: command, args: [amount] };
  }
  if (command === "QUERY") {
    return parseQuery(fields);
  }
  return "CMD";
}

function parseQuery(fields) {
  if (fields.length < 2) {
    return "ARGS";
  }
  const sub = fields[1];
  if (sub === "list" && fields.length === 2) {
    return { command: "QUERY", args: ["list"] };
  }
  if (sub === "stats" && fields.length === 2) {
    return { command: "QUERY", args: ["stats"] };
  }
  if (sub === "find" && fields.length === 3 && isIdent(fields[2])) {
    return { command: "QUERY", args: ["find", fields[2]] };
  }
  if (sub === "filter" && fields.length === 4) {
    if (!["kind", "color", "asset"].includes(fields[2])) {
      return "FIELD";
    }
    return { command: "QUERY", args: ["filter", fields[2], fields[3]] };
  }
  if (sub === "box" && fields.length === 6) {
    const coords = [];
    for (let i = 2; i < 6; i += 1) {
      const value = parseIntBounded(fields[i], 0, 1000000);
      if (value === null) {
        return "RANGE";
      }
      coords.push(value);
    }
    if (coords[0] > coords[2] || coords[1] > coords[3]) {
      return "RANGE";
    }
    return { command: "QUERY", args: ["box", coords[0], coords[1], coords[2], coords[3]] };
  }
  if (sub === "top" && (fields.length === 3 || fields.length === 4)) {
    const amount = parseIntBounded(fields[2], 1, 1000000);
    if (amount === null) {
      return "RANGE";
    }
    if (fields.length === 3) {
      return { command: "QUERY", args: ["top", amount, ""] };
    }
    if (!KINDS.includes(fields[3])) {
      return "KIND";
    }
    return { command: "QUERY", args: ["top", amount, fields[3]] };
  }
  if (sub === "hist" && fields.length === 3 && (fields[2] === "kind" || fields[2] === "color")) {
    return { command: "QUERY", args: ["hist", fields[2]] };
  }
  return "ARGS";
}

module.exports = { KINDS, tokenize, isIdent, isColor, parseIntBounded, parseMutation, parseQuery };
