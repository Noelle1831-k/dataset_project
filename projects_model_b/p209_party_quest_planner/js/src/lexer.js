"use strict";

const INT_PATTERN = /^[+-]?[0-9]+$/;
const TOKEN_PATTERN = /^[A-Za-z0-9_-]+$/;

function splitCommand(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return null;
  }
  const parts = trimmed.split(/\s+/);
  const command = parts[0].toUpperCase();
  const args = {};
  for (let i = 1; i < parts.length; i += 1) {
    const item = parts[i];
    const equals = item.indexOf("=");
    if (equals < 0 || equals !== item.lastIndexOf("=")) {
      return { cmd: command, args, error: "SYNTAX" };
    }
    const key = item.slice(0, equals).toLowerCase();
    const value = item.slice(equals + 1);
    if (key === "" || value === "" || Object.prototype.hasOwnProperty.call(args, key)) {
      return { cmd: command, args, error: "SYNTAX" };
    }
    args[key] = value;
  }
  return { cmd: command, args, error: null };
}

function decodeInt(raw, low, high) {
  if (typeof raw !== "string" || INT_PATTERN.test(raw) === false) {
    return { value: 0, error: "BAD_ARG" };
  }
  const value = Number.parseInt(raw, 10);
  if (Number.isSafeInteger(value) === false || value < low || value > high) {
    return { value: 0, error: "BAD_ARG" };
  }
  return { value, error: null };
}

function decodeToken(raw, maxLen = 24) {
  if (typeof raw !== "string" || raw.length > maxLen || TOKEN_PATTERN.test(raw) === false) {
    return { value: "", error: "BAD_ARG" };
  }
  return { value: raw.toUpperCase(), error: null };
}

function decodeRole(raw) {
  if (typeof raw !== "string") {
    return { value: "", error: "BAD_ARG" };
  }
  const role = raw.toLowerCase();
  if (!["tank", "healer", "dps", "support"].includes(role)) {
    return { value: "", error: "BAD_ARG" };
  }
  return { value: role, error: null };
}

function exactKeys(args, required) {
  const keys = Object.keys(args);
  if (keys.length !== required.length) {
    return "SYNTAX";
  }
  for (let i = 0; i < required.length; i += 1) {
    if (Object.prototype.hasOwnProperty.call(args, required[i]) === false) {
      return "SYNTAX";
    }
  }
  return null;
}

function optionalKeys(args, required, optional) {
  const allowed = new Set(required.concat(optional));
  for (let i = 0; i < required.length; i += 1) {
    if (Object.prototype.hasOwnProperty.call(args, required[i]) === false) {
      return "SYNTAX";
    }
  }
  const keys = Object.keys(args);
  for (let i = 0; i < keys.length; i += 1) {
    if (allowed.has(keys[i]) === false) {
      return "SYNTAX";
    }
  }
  return null;
}

module.exports = {
  splitCommand,
  decodeInt,
  decodeToken,
  decodeRole,
  exactKeys,
  optionalKeys,
};
