"use strict";

const SPORTS = ["SOCCER", "HOOPS", "TENNIS", "RELAY"];
const ID_PREFIX = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const ID_CHARS = ID_PREFIX + "0123456789_-";
const DIGITS = "0123456789";

function splitTokens(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function splitCommand(tokens) {
  if (tokens.length === 0) {
    return { command: null, pairs: null };
  }
  const command = tokens[0].toUpperCase();
  const pairs = {};
  for (let index = 1; index < tokens.length; index += 1) {
    const token = tokens[index];
    const eq = token.indexOf("=");
    if (eq < 0) {
      return { command, pairs: null };
    }
    const key = token.slice(0, eq).toLowerCase();
    if (key.length === 0 || Object.prototype.hasOwnProperty.call(pairs, key)) {
      return { command, pairs: null };
    }
    pairs[key] = token.slice(eq + 1);
  }
  return { command, pairs };
}

function decodeId(raw, limit = 16) {
  if (raw === undefined || raw === null) {
    return null;
  }
  if (raw.length < 1 || raw.length > limit) {
    return null;
  }
  if (ID_PREFIX.indexOf(raw[0]) < 0) {
    return null;
  }
  for (let index = 0; index < raw.length; index += 1) {
    if (ID_CHARS.indexOf(raw[index]) < 0) {
      return null;
    }
  }
  return raw;
}

function decodeInt(raw, low, high) {
  if (raw === undefined || raw === null || raw === "" || raw.length > 9) {
    return null;
  }
  for (let index = 0; index < raw.length; index += 1) {
    if (DIGITS.indexOf(raw[index]) < 0) {
      return null;
    }
  }
  const value = Number(raw);
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function decodeEnum(raw, allowed) {
  if (raw === undefined || raw === null) {
    return null;
  }
  const upper = raw.toUpperCase();
  return allowed.includes(upper) ? upper : null;
}

function keysOk(pairs, allowed, required) {
  if (pairs === null) {
    return false;
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
      return false;
    }
  }
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) {
      return false;
    }
  }
  return true;
}

module.exports = { SPORTS, splitTokens, splitCommand, decodeId, decodeInt, decodeEnum, keysOk };
