"use strict";

const SHAPE_ALIASES = { S: "SQUARE", T: "TRIANGLE", C: "CIRCLE" };
const FULL_SHAPES = ["SQUARE", "TRIANGLE", "CIRCLE"];

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitLine(line) {
  const parts = line.trim().split(/\s+/).filter((part) => part.length > 0);
  if (parts.length === 0) return { command: "", tokens: [] };
  return { command: parts[0].toUpperCase(), tokens: parts.slice(1) };
}

function parsePairs(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at <= 0 || at === token.length - 1) throw new LexError("ARG");
    const key = token.slice(0, at).toLowerCase();
    const value = token.slice(at + 1);
    if (!key.replace(/_/g, "").match(/^[a-z0-9]+$/i) || value.length === 0) {
      throw new LexError("ARG");
    }
    if (Object.prototype.hasOwnProperty.call(pairs, key)) throw new LexError("ARG");
    pairs[key] = value;
  }
  return pairs;
}

function checkKeys(pairs, required, optional = []) {
  const allowed = new Set(required.concat(optional));
  for (const key of Object.keys(pairs)) {
    if (!allowed.has(key)) throw new LexError("ARG");
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) throw new LexError("ARG");
  }
}

function parseInteger(raw, low, high) {
  if (!/^-?\d+$/.test(raw)) throw new LexError("ARG");
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < low || value > high) throw new LexError("ARG");
  return value;
}

function parseShape(raw) {
  const name = raw.toUpperCase();
  if (Object.prototype.hasOwnProperty.call(SHAPE_ALIASES, name)) return SHAPE_ALIASES[name];
  if (FULL_SHAPES.includes(name)) return name;
  throw new LexError("SHAPE");
}

function decodePattern(raw, rows, cols) {
  const cells = raw.split(",");
  if (cells.length !== rows * cols) throw new LexError("ARG");
  const decoded = [];
  for (const cell of cells) {
    if (cell === ".") {
      decoded.push({ shape: null, rot: 0 });
      continue;
    }
    if (cell.length !== 2 || cell[1] < "0" || cell[1] > "3") throw new LexError("PATTERN");
    const name = cell[0].toUpperCase();
    if (!Object.prototype.hasOwnProperty.call(SHAPE_ALIASES, name)) throw new LexError("PATTERN");
    decoded.push({ shape: SHAPE_ALIASES[name], rot: parseInt(cell[1], 10) });
  }
  return decoded;
}

module.exports = { LexError, splitLine, parsePairs, checkKeys, parseInteger, parseShape, decodePattern };
