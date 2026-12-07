"use strict";

const MAX_ID_LEN = 16;
const ID_PATTERN = /^[a-z0-9_]+$/;
const NAME_PATTERN = /^[A-Za-z0-9_-]+$/;
const GOALS = ["strength", "cardio", "mobility"];
const EQUIPS = ["none", "bands", "dumbbell", "bike"];
const MUSCLES = ["legs", "core", "arms", "back", "cardio"];

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function parseIntToken(text) {
  const body = text[0] === "+" || text[0] === "-" ? text.slice(1) : text;
  if (!body || !/^\d+$/.test(body) || body.length > 9) {
    return { value: 0, ok: false };
  }
  const value = Number(text);
  return { value, ok: Number.isSafeInteger(value) };
}

function parseId(text) {
  if (!text || text.length > MAX_ID_LEN) return undefined;
  const lower = text.toLowerCase();
  return ID_PATTERN.test(lower) ? lower : undefined;
}

function parseEnum(text, allowed) {
  const lower = text.toLowerCase();
  return allowed.indexOf(lower) >= 0 ? lower : undefined;
}

function parseName(text) {
  if (!text || text.length > 24 || !NAME_PATTERN.test(text)) return undefined;
  return text;
}

function inRange(value, low, high) {
  return value >= low && value <= high;
}

module.exports = {
  GOALS, EQUIPS, MUSCLES, MAX_ID_LEN,
  tokenize, parseIntToken, parseId, parseEnum, parseName, inRange
};
