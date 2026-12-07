"use strict";

function tokenize(line) {
  return line.trim().split(/\s+/);
}

function splitKv(tokens) {
  const out = {};
  for (const token of tokens) {
    const parts = token.split("=");
    if (parts.length !== 2 || !parts[0] || !parts[1]) return null;
    if (Object.prototype.hasOwnProperty.call(out, parts[0])) return null;
    out[parts[0]] = parts[1];
  }
  return out;
}

function parseIntStrict(text) {
  if (!text) return undefined;
  let sign = 1;
  let start = 0;
  if (text[0] === "-") {
    sign = -1;
    start = 1;
  }
  if (start === text.length) return undefined;
  for (let i = start; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) return undefined;
  }
  return sign * Number(text.slice(start));
}

function boundedInt(text, low, high) {
  const value = parseIntStrict(text);
  if (value === undefined || value < low || value > high) return undefined;
  return value;
}

function validAtom(text) {
  if (!text || text.length > 40) return false;
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (!(digit || upper || lower || code === 95 || code === 45)) return false;
  }
  return true;
}

function decodeCommand(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0 || tokens[0] === "") return { command: "", args: [] };
  return { command: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

module.exports = { tokenize, splitKv, parseIntStrict, boundedInt, validAtom, decodeCommand };
