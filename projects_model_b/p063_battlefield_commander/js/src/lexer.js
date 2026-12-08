"use strict";

const MAX_ID_LEN = 8;
const MAX_CMD_LEN = 12;

function parseInteger(text) {
  if (!text) return undefined;
  let pos = 0;
  let sign = 1;
  if (text[0] === "-") {
    sign = -1;
    pos = 1;
  } else if (text[0] === "+") {
    return undefined;
  }
  if (pos >= text.length) return undefined;
  let value = 0;
  while (pos < text.length) {
    const code = text.charCodeAt(pos);
    if (code < 48 || code > 57) return undefined;
    value = value * 10 + (code - 48);
    if (value > Number.MAX_SAFE_INTEGER) return undefined;
    pos += 1;
  }
  return sign * value;
}

function inRange(value, low, high) {
  return value !== undefined && value >= low && value <= high;
}

function validId(text) {
  if (text.length < 1 || text.length > MAX_ID_LEN) return false;
  for (const ch of text) {
    const lower = ch >= "a" && ch <= "z";
    const digit = ch >= "0" && ch <= "9";
    if (!(lower || digit || ch === "_" || ch === "-")) return false;
  }
  return true;
}

function lexLine(line) {
  const parts = line.trim().split(/\s+/).filter(Boolean);
  if (parts.length === 0) return { ok: false, code: "SYNTAX", cmd: "", args: {} };
  const cmd = parts[0].toUpperCase();
  if (cmd.length > MAX_CMD_LEN || !/^[A-Z]+$/.test(cmd)) {
    return { ok: false, code: "SYNTAX", cmd: "", args: {} };
  }
  const args = {};
  for (const token of parts.slice(1)) {
    if (token.split("=").length !== 2) return { ok: false, code: "SYNTAX", cmd, args: {} };
    const [key, value] = token.split("=");
    if (!key || !value || key.length > 24) return { ok: false, code: "SYNTAX", cmd, args: {} };
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      return { ok: false, code: "ARG", cmd, args: {} };
    }
    args[key] = value;
  }
  return { ok: true, code: "", cmd, args };
}

function exactKeys(args, required, optional = []) {
  const keys = Object.keys(args);
  const allowed = new Set(required.concat(optional));
  return required.every((key) => key in args) && keys.every((key) => allowed.has(key));
}

function optionalInt(args, key, low, high) {
  if (!(key in args)) return [undefined, true];
  const value = parseInteger(args[key]);
  if (!inRange(value, low, high)) return [undefined, false];
  return [value, true];
}

module.exports = { parseInteger, inRange, validId, lexLine, exactKeys, optionalInt };
