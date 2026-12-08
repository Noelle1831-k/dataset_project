"use strict";

const COMMANDS = new Set(["INIT", "REGISTER", "MOVE", "FIRE", "FILTER", "UNDO", "REPORT", "EXIT", "QUIT"]);
const KINDS = ["light", "medium", "heavy"];

function splitLine(raw) {
  const text = String(raw).trim();
  return text.length === 0 ? [] : text.split(/\s+/);
}

function parseKeyValues(tokens, allowed) {
  const args = {};
  for (let index = 1; index < tokens.length; index += 1) {
    const token = tokens[index];
    const at = token.indexOf("=");
    if (at < 0) return { args: null, error: "BAD_SYNTAX" };
    const key = token.slice(0, at).toLowerCase();
    const value = token.slice(at + 1);
    if (!key || !value || !allowed.has(key) || Object.prototype.hasOwnProperty.call(args, key)) {
      return { args: null, error: "BAD_ARG" };
    }
    args[key] = value;
  }
  return { args, error: null };
}

function decodeArgs(tokens, allowed, required) {
  const decoded = parseKeyValues(tokens, allowed);
  if (decoded.error) return decoded;
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(decoded.args, key)) {
      return { args: null, error: "BAD_ARG" };
    }
  }
  return decoded;
}

function parseIntValue(text, low, high) {
  if (typeof text !== "string" || !/^[+-]?\d+$/.test(text)) return null;
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) return null;
  return value;
}

function parseIdent(text) {
  if (typeof text !== "string" || text.length < 1 || text.length > 32) return null;
  return /^[A-Za-z0-9_-]+$/.test(text) ? text : null;
}

function parseKind(text) {
  const kind = String(text || "").toLowerCase();
  return KINDS.includes(kind) ? kind : null;
}

function parseBool(text) {
  const value = String(text || "").toLowerCase();
  if (value === "true") return true;
  if (value === "false") return false;
  return null;
}

module.exports = {
  COMMANDS,
  KINDS,
  splitLine,
  parseKeyValues,
  decodeArgs,
  parseIntValue,
  parseIdent,
  parseKind,
  parseBool,
};
