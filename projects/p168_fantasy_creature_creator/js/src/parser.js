"use strict";

// Tokenising and lexical validation for the creature workshop protocol.

const SLOTS = ["head", "body", "wings", "tail"];
const COLORS = ["red", "blue", "green", "violet", "gold", "silver"];
const PATTERNS = ["plain", "striped", "spotted", "swirl"];
const METRICS = ["power", "agility", "charm", "cost", "total"];

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseUint(tok) {
  if (tok === undefined || tok === null || tok === "") {
    return null;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const code = tok.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  return Number(tok);
}

function validId(tok) {
  if (tok === undefined || tok === null || tok.length < 1 || tok.length > 16) {
    return false;
  }
  if (tok[0] === "_") {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    const lower = ch >= "a" && ch <= "z";
    const digit = ch >= "0" && ch <= "9";
    if (!lower && !digit && ch !== "_") {
      return false;
    }
  }
  return true;
}

function validName(tok) {
  if (tok === undefined || tok === null || tok.length < 1 || tok.length > 12) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    const upper = ch >= "A" && ch <= "Z";
    const lower = ch >= "a" && ch <= "z";
    const digit = ch >= "0" && ch <= "9";
    if (!upper && !lower && !digit && ch !== "_") {
      return false;
    }
  }
  return true;
}

function parsePartChecked(tok) {
  if (tok === undefined || tok === null || !tok.includes(":")) {
    return { name: null, quality: 0, code: "DOMAIN" };
  }
  const sep = tok.lastIndexOf(":");
  const name = tok.slice(0, sep);
  const raw = tok.slice(sep + 1);
  if (!validName(name)) {
    return { name: null, quality: 0, code: "DOMAIN" };
  }
  const quality = parseUint(raw);
  if (quality === null) {
    return { name: null, quality: 0, code: "INT" };
  }
  if (quality < 1 || quality > 100) {
    return { name: name, quality: quality, code: "RANGE" };
  }
  return { name: name, quality: quality, code: null };
}

function slotIndex(tok) {
  return SLOTS.indexOf(tok);
}

function colorIndex(tok) {
  return COLORS.indexOf(tok);
}

function patternIndex(tok) {
  return PATTERNS.indexOf(tok);
}

function metricIndex(tok) {
  return METRICS.indexOf(tok);
}

function inRange(value, lo, hi) {
  return value !== null && value >= lo && value <= hi;
}

module.exports = {
  SLOTS, COLORS, PATTERNS, METRICS, tokenize, parseUint, validId, validName,
  parsePartChecked, slotIndex, colorIndex, patternIndex, metricIndex, inRange,
};
