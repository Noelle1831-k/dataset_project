"use strict";
// Strict line tokenization and scalar decoding for the War Command protocol.

const ID_RE = /^[A-Za-z0-9_]{1,16}$/;
const SECTOR_RE = /^[A-Za-z0-9_-]{1,24}$/;
const INT_RE = /^[+-]?[0-9]+$/;

function parseIntStrict(text, low, high) {
  if (typeof text !== "string" || !INT_RE.test(text)) {
    return { value: null, error: "BAD_ARG" };
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return { value: null, error: "BAD_ARG" };
  }
  return { value, error: "" };
}

function validId(text) {
  return typeof text === "string" && ID_RE.test(text);
}

function validSector(text) {
  return typeof text === "string" && SECTOR_RE.test(text);
}

function parseLine(raw) {
  const line = raw.trim();
  if (line.length === 0) {
    return null;
  }
  const parts = line.split(/\s+/);
  const command = parts[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") {
    return { command, args: {}, error: "" };
  }
  const args = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const equal = token.indexOf("=");
    if (equal < 0 || token.indexOf("=", equal + 1) >= 0) {
      return { command, args: {}, error: "SYNTAX" };
    }
    const key = token.slice(0, equal).toLowerCase();
    const value = token.slice(equal + 1);
    if (key.length === 0 || value.length === 0 || args[key] !== undefined) {
      return { command, args: {}, error: "SYNTAX" };
    }
    args[key] = value;
  }
  return { command, args, error: "" };
}

function requireKeys(parsed, required, optional) {
  const allowed = new Set(required);
  for (const key of optional || []) {
    allowed.add(key);
  }
  for (const key of Object.keys(parsed.args)) {
    if (!allowed.has(key)) {
      return "SYNTAX";
    }
  }
  for (const key of required) {
    if (parsed.args[key] === undefined) {
      return "SYNTAX";
    }
  }
  return "";
}

module.exports = { parseIntStrict, validId, validSector, parseLine, requireKeys };
