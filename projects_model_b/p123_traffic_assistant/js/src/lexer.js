"use strict";

const ID_RE = /^[A-Za-z0-9_-]{1,24}$/;
const NODE_RE = /^[A-Za-z0-9_-]{1,16}$/;
const INT_RE = /^-?[0-9]{1,12}$/;
const REQUIRED = Symbol("required");

function splitFields(line) {
  const words = line.trim().split(/\s+/).filter((word) => word.length > 0);
  if (words.length === 0) {
    return null;
  }
  const verb = words[0].toUpperCase();
  const pairs = {};
  for (let i = 1; i < words.length; i += 1) {
    const word = words[i];
    const eq = word.indexOf("=");
    if (eq < 0) {
      return null;
    }
    const key = word.slice(0, eq).toLowerCase();
    const value = word.slice(eq + 1);
    if (key.length === 0 || Object.prototype.hasOwnProperty.call(pairs, key)) {
      return null;
    }
    pairs[key] = value;
  }
  return { verb, pairs };
}

function decodeInt(pairs, key, low, high, fallback = REQUIRED) {
  if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
    if (fallback === REQUIRED) {
      throw new Error("ERR ARG");
    }
    return fallback;
  }
  const raw = pairs[key];
  if (!INT_RE.test(raw)) {
    throw new Error("ERR ARG");
  }
  const value = Number(raw);
  if (value < low || value > high) {
    throw new Error("ERR RANGE");
  }
  return value;
}

function decodeName(pairs, key, node = false) {
  if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
    throw new Error("ERR ARG");
  }
  const raw = pairs[key];
  const pattern = node ? NODE_RE : ID_RE;
  if (!pattern.test(raw)) {
    throw new Error("ERR ARG");
  }
  return raw;
}

function decodeEnum(pairs, key, allowed, fallback = REQUIRED) {
  if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
    if (fallback === REQUIRED) {
      throw new Error("ERR ARG");
    }
    return fallback;
  }
  const value = pairs[key].toUpperCase();
  if (allowed.indexOf(value) < 0) {
    throw new Error("ERR ARG");
  }
  return value;
}

module.exports = { splitFields, decodeInt, decodeName, decodeEnum, REQUIRED };
