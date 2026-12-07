"use strict";

const KINDS = ["LOGIC", "RIDDLE", "TRAP", "MAZE"];

function tokens(line) {
  const parts = line.trim().split(/\s+/);
  const out = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i] !== "") {
      out.push(parts[i]);
    }
  }
  return out;
}

function toInt(text) {
  if (text === undefined || text === null || text === "") {
    return { ok: false, value: 0 };
  }
  let body = text;
  let sign = 1;
  if (text[0] === "+" || text[0] === "-") {
    body = text.slice(1);
    if (text[0] === "-") {
      sign = -1;
    }
  }
  if (body === "") {
    return { ok: false, value: 0 };
  }
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) {
      return { ok: false, value: 0 };
    }
  }
  return { ok: true, value: sign * parseInt(body, 10) };
}

function toIntRange(text, low, high) {
  const parsed = toInt(text);
  if (!parsed.ok || parsed.value < low || parsed.value > high) {
    return { ok: false, value: 0 };
  }
  return parsed;
}

function isKind(text) {
  return KINDS.indexOf(text) >= 0;
}

function parseRoom(text, rooms) {
  return toIntRange(text, 1, rooms);
}

function arity(tok, expected) {
  return tok.length === expected;
}

module.exports = { KINDS, tokens, toInt, toIntRange, isKind, parseRoom, arity };
