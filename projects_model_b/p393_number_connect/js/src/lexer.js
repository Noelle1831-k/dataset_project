"use strict";
// Line tokenizer and strict integer decoders for the number-connect protocol.
const LIMITS = {
  cap: [1, 4096], id: [1, 9999], num: [1, 999], pos: [-500, 500],
  undo: [1, 64], k: [1, 64], minlen: [1, 64],
};

function splitLine(raw) {
  const text = String(raw === undefined ? "" : raw).trim();
  if (!text) return [];
  return text.split(/\s+/);
}

function parseInteger(token) {
  if (typeof token !== "string" || token.length === 0) return null;
  let body = token;
  if (body[0] === "+" || body[0] === "-") body = body.slice(1);
  if (body.length === 0 || body.length > 18) return null;
  for (const ch of body) {
    if (ch < "0" || ch > "9") return null;
  }
  const value = Number(token);
  return Number.isSafeInteger(value) ? value : null;
}

function inBounds(value, key) {
  const range = LIMITS[key];
  if (!range || typeof value !== "number" || !Number.isInteger(value)) return false;
  return value >= range[0] && value <= range[1];
}

function decodeArgs(tokens, keys) {
  const values = [];
  for (let index = 0; index < keys.length; index += 1) {
    const token = tokens[index + 1];
    const value = parseInteger(token);
    if (!inBounds(value, keys[index])) return null;
    values.push(value);
  }
  return values;
}

function arityOk(tokens, count) {
  return tokens.length === count;
}

function commandOf(tokens) {
  if (!tokens.length) return "";
  return tokens[0].toUpperCase();
}

module.exports = { LIMITS, splitLine, parseInteger, inBounds, decodeArgs, arityOk, commandOf };
