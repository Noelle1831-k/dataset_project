"use strict";

const ALLOWED_STATES = ["learned", "maxed", "locked", "available", "all"];

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function parseInteger(token, low, high) {
  if (typeof token !== "string" || token.length === 0) return null;
  const negative = token[0] === "-";
  const body = negative ? token.slice(1) : token;
  if (body.length === 0) return null;
  let total = 0;
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) return null;
    total = total * 10 + (code - 48);
    if (total > high + 1) return null;
  }
  if (negative) {
    if (body === "0" || total === 0) return null;
    total = -total;
  }
  return total >= low && total <= high ? total : null;
}

function parseIdentifier(token) {
  if (typeof token !== "string" || token.length === 0 || token.length > 31) return null;
  for (let i = 0; i < token.length; i += 1) {
    const code = token.charCodeAt(i);
    const alpha = (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
    const digit = code >= 48 && code <= 57;
    if (!alpha && !digit && code !== 95) return null;
  }
  return token;
}

function parseState(token) {
  return ALLOWED_STATES.includes(token) ? token : null;
}

function decodePair(token, key) {
  const prefix = key + "=";
  if (!token.startsWith(prefix)) return null;
  return token.slice(prefix.length);
}

module.exports = { tokenize, parseInteger, parseIdentifier, parseState, decodePair };
