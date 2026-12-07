"use strict";

const SPORTS = new Set(["running", "soccer", "basketball", "swimming", "cycling", "tennis"]);

function parseLine(line) {
  const text = line.trim();
  if (text === "") {
    return { command: "BLANK", args: {}, err: null };
  }
  const parts = text.split(/\s+/);
  const command = parts[0].toUpperCase();
  const args = {};
  for (let index = 1; index < parts.length; index += 1) {
    const part = parts[index];
    const split = part.indexOf("=");
    if (split < 0) {
      return { command, args: {}, err: "SYNTAX" };
    }
    const key = part.slice(0, split).toLowerCase();
    const value = part.slice(split + 1);
    if (key === "" || value === "" || Object.prototype.hasOwnProperty.call(args, key)) {
      return { command, args: {}, err: "SYNTAX" };
    }
    args[key] = value;
  }
  return { command, args, err: null };
}

function unknownArg(args, allowed) {
  const keys = Object.keys(args);
  for (let index = 0; index < keys.length; index += 1) {
    if (!allowed.has(keys[index])) {
      return keys[index];
    }
  }
  return null;
}

function asInt(args, key, low, high, required = true) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    return { value: null, err: required ? "MISSING_ARG" : null };
  }
  const raw = args[key];
  if (!/^\d+$/.test(raw)) {
    return { value: null, err: "BAD_INT" };
  }
  const value = parseInt(raw, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return { value: null, err: "BAD_RANGE" };
  }
  return { value, err: null };
}

function asSport(args) {
  if (!Object.prototype.hasOwnProperty.call(args, "sport")) {
    return { value: null, err: "MISSING_ARG" };
  }
  const value = args.sport.toLowerCase();
  if (!SPORTS.has(value)) {
    return { value: null, err: "BAD_SPORT" };
  }
  return { value, err: null };
}

function asToken(args, key) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    return { value: null, err: "MISSING_ARG" };
  }
  const value = args[key];
  if (!/^[A-Za-z0-9_]{1,16}$/.test(value)) {
    return { value: null, err: "BAD_TOKEN" };
  }
  return { value, err: null };
}

module.exports = { SPORTS, parseLine, unknownArg, asInt, asSport, asToken };
