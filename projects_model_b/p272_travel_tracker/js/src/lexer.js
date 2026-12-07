"use strict";

const COMMANDS = new Set(["ADD", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "LEADERBOARD", "REPORT", "EXIT", "QUIT"]);

function isIntText(text) {
  const body = text.startsWith("-") ? text.slice(1) : text;
  if (!body) return false;
  for (const ch of body) {
    if (ch < "0" || ch > "9") return false;
  }
  return true;
}

function decodeInt(text, low, high) {
  if (typeof text !== "string" || !isIntText(text)) return { value: null, error: "BAD_INT" };
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return { value: null, error: "RANGE" };
  }
  return { value, error: "" };
}

function decodeWord(text, maxLen) {
  if (!text || text.length > maxLen) return { value: null, error: "BAD_ARG" };
  for (const ch of text) {
    const code = ch.charCodeAt(0);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (!(digit || upper || lower || ch === "_" || ch === "-")) {
      return { value: null, error: "BAD_ARG" };
    }
  }
  return { value: text, error: "" };
}

function parseFields(tokens) {
  const fields = {};
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at < 0) return { fields: null, error: "SYNTAX" };
    const key = token.slice(0, at);
    const value = token.slice(at + 1);
    if (!key || !value) return { fields: null, error: "SYNTAX" };
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      return { fields: null, error: "DUP_FIELD" };
    }
    fields[key] = value;
  }
  return { fields, error: "" };
}

function parseLine(raw) {
  const text = raw.trim();
  if (!text) return null;
  const tokens = text.split(/\s+/);
  const name = tokens[0].toUpperCase();
  if (!COMMANDS.has(name)) return { name, fields: {}, error: "BAD_CMD" };
  const parsed = parseFields(tokens.slice(1));
  return { name, fields: parsed.fields || {}, error: parsed.error };
}

module.exports = { COMMANDS, decodeInt, decodeWord, parseLine };
