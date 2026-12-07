"use strict";

const INT_RE = /^[+-]?\d+$/;
const ID_RE = /^[A-Za-z0-9_-]+$/;

function splitFields(line) {
  return line.trim().split(/\s+/);
}

function parseIntToken(token, low, high) {
  if (typeof token !== "string" || !INT_RE.test(token)) {
    return { value: 0, error: "ARG" };
  }
  const value = Number(token);
  if (!Number.isInteger(value) || value < low || value > high) {
    return { value: 0, error: "ARG" };
  }
  return { value, error: null };
}

function validId(token) {
  return typeof token === "string" && token.length >= 1 &&
    token.length <= 24 && ID_RE.test(token);
}

function validLabel(token) {
  return typeof token === "string" && token.length >= 1 && token.length <= 40;
}

function parseElement(args) {
  if (args.length !== 7) {
    return { item: null, error: "SYNTAX" };
  }
  const ident = args[0];
  if (!validId(ident)) {
    return { item: null, error: "ARG" };
  }
  const limits = [[-10000, 10000], [-10000, 10000], [1, 10000],
    [1, 10000], [0, 999]];
  const nums = [];
  for (let index = 0; index < limits.length; index += 1) {
    const parsed = parseIntToken(args[index + 1], limits[index][0], limits[index][1]);
    if (parsed.error !== null) {
      return { item: null, error: parsed.error };
    }
    nums.push(parsed.value);
  }
  const label = args[6];
  if (!validLabel(label)) {
    return { item: null, error: "ARG" };
  }
  const item = { id: ident, x: nums[0], y: nums[1], w: nums[2],
    h: nums[3], layer: nums[4], label };
  return { item, error: null };
}

function parseLayer(args) {
  if (args.length === 0 || (args.length === 1 && args[0] === "*")) {
    return { layer: -1, error: null };
  }
  if (args.length !== 1) {
    return { layer: -1, error: "SYNTAX" };
  }
  const parsed = parseIntToken(args[0], 0, 999);
  if (parsed.error !== null) {
    return { layer: -1, error: parsed.error };
  }
  return { layer: parsed.value, error: null };
}

function parseRank(args) {
  if (args.length !== 1) {
    return { limit: 0, error: "SYNTAX" };
  }
  const parsed = parseIntToken(args[0], 1, 100000);
  if (parsed.error !== null) {
    return { limit: 0, error: parsed.error };
  }
  return { limit: parsed.value, error: null };
}

module.exports = { splitFields, parseIntToken, validId, validLabel,
  parseElement, parseLayer, parseRank };
