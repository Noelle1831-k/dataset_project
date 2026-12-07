"use strict";

const TEAMS = ["A", "B"];
const MAX_ABS = 1000000000;

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInt10(text) {
  if (text === undefined || text === null || text === "") {
    return { ok: false, value: 0 };
  }
  let index = 0;
  let sign = 1;
  if (text[0] === "+" || text[0] === "-") {
    if (text.length === 1) {
      return { ok: false, value: 0 };
    }
    if (text[0] === "-") {
      sign = -1;
    }
    index = 1;
  }
  let value = 0;
  while (index < text.length) {
    const ch = text[index];
    if (ch < "0" || ch > "9") {
      return { ok: false, value: 0 };
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > MAX_ABS) {
      return { ok: false, value: 0 };
    }
    index += 1;
  }
  return { ok: true, value: sign * value };
}

function parseRanged(text, low, high) {
  const parsed = parseInt10(text);
  if (!parsed.ok) {
    return { ok: false, value: 0 };
  }
  if (parsed.value < low || parsed.value > high) {
    return { ok: false, value: 0 };
  }
  return { ok: true, value: parsed.value };
}

function parseTeam(text) {
  if (text === undefined || text === null) {
    return null;
  }
  const tag = text.toUpperCase();
  if (TEAMS.indexOf(tag) < 0) {
    return null;
  }
  return tag;
}

function validId(text) {
  if (text === undefined || text === null) {
    return false;
  }
  if (text.length === 0 || text.length > 16) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const letter = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    const digit = ch >= "0" && ch <= "9";
    if (letter || digit || ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function arity(tokens, expected) {
  return tokens.length === expected;
}

module.exports = { TEAMS, splitLine, parseInt10, parseRanged, parseTeam, validId, arity };
