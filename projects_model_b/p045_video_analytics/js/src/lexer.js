"use strict";

const MAX_FIELDS = 12;
const LABEL_LEN = 16;
const LABEL_RE = /^[A-Za-z0-9_-]+$/;

function lexError(code, detail) {
  const error = new Error(detail || code);
  error.code = code;
  error.detail = detail || "";
  return error;
}

function renderError(error) {
  if (!error || !error.code) {
    return "ERR SYNTAX";
  }
  return error.detail ? `${error.code} ${error.detail}` : error.code;
}

function splitFields(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    throw lexError("ERR SYNTAX");
  }
  const cmd = parts[0].toUpperCase();
  if (!/^[A-Z]+$/.test(cmd)) {
    throw lexError("ERR SYNTAX");
  }
  const fields = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const at = token.indexOf("=");
    if (at <= 0 || at === token.length - 1) {
      throw lexError("ERR SYNTAX");
    }
    const key = token.slice(0, at);
    const raw = token.slice(at + 1);
    if (key !== key.toLowerCase() || Object.prototype.hasOwnProperty.call(fields, key)) {
      throw lexError("ERR SYNTAX");
    }
    fields[key] = raw;
  }
  if (Object.keys(fields).length > MAX_FIELDS) {
    throw lexError("ERR SYNTAX");
  }
  return { cmd, fields };
}

function decodeInt(raw, low, high, field) {
  if (!/^-?[0-9]+$/.test(raw)) {
    throw lexError("ERR BAD_ARG", `field=${field}`);
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw lexError("ERR BAD_ARG", `field=${field}`);
  }
  return value;
}

function decodeLabel(raw, field) {
  if (raw.length < 1 || raw.length > LABEL_LEN || !LABEL_RE.test(raw)) {
    throw lexError("ERR BAD_ARG", `field=${field}`);
  }
  return raw;
}

function checkKeys(fields, allowed) {
  const keys = Object.keys(fields);
  for (let index = 0; index < keys.length; index += 1) {
    if (!allowed.includes(keys[index])) {
      throw lexError("ERR SYNTAX");
    }
  }
}

function take(fields, key) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    throw lexError("ERR SYNTAX");
  }
  return fields[key];
}

module.exports = { splitFields, decodeInt, decodeLabel, checkKeys, take, lexError, renderError };
