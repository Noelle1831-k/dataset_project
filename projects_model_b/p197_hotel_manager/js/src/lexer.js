"use strict";

// Strict scalar decoding and command-token extraction.
const INT_RE = /^[+-]?\d+$/;
const ID_RE = /^[A-Za-z0-9_-]{1,15}$/;

function parseLine(line) {
  const text = line.trim();
  if (text.length === 0) {
    return { command: null, fields: {} };
  }
  const parts = text.split(/\s+/);
  const command = parts[0].toUpperCase();
  const fields = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const split = token.indexOf("=");
    if (split <= 0 || split !== token.lastIndexOf("=")) {
      throw new Error("bad field token");
    }
    const key = token.slice(0, split).toLowerCase();
    const value = token.slice(split + 1);
    if (value.length === 0 || Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new Error("empty or duplicate field");
    }
    fields[key] = value;
  }
  return { command, fields };
}

function decodeInt(raw, low, high, name) {
  if (typeof raw !== "string" || !INT_RE.test(raw)) {
    throw new Error(`${name} is not an integer`);
  }
  const value = Number.parseInt(raw, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new Error(`${name} outside range`);
  }
  return value;
}

function decodeId(raw, name = "id") {
  if (typeof raw !== "string" || !ID_RE.test(raw)) {
    throw new Error(`${name} is invalid`);
  }
  return raw;
}

function requireFields(fields, required) {
  const keys = Object.keys(fields);
  if (keys.length !== required.length) {
    throw new Error("unexpected field count");
  }
  const values = [];
  for (let index = 0; index < required.length; index += 1) {
    const name = required[index];
    if (!Object.prototype.hasOwnProperty.call(fields, name)) {
      throw new Error(`missing ${name}`);
    }
    values.push(fields[name]);
  }
  return values;
}

function requireNoFields(fields) {
  if (Object.keys(fields).length !== 0) {
    throw new Error("unexpected arguments");
  }
}

function clamping(value, low, high) {
  return Math.max(low, Math.min(high, value));
}

module.exports = {
  parseLine,
  decodeInt,
  decodeId,
  requireFields,
  requireNoFields,
  clamping,
};
