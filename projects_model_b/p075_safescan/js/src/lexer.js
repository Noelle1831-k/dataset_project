"use strict";

const VERBS = [
  "REGISTER", "UPDATE", "REMOVE", "ROLLBACK",
  "FILTER", "LEADERBOARD", "REPORT", "INSPECT", "EXIT", "QUIT",
];

function splitLine(raw) {
  const text = raw.trim();
  if (text === "" || text.length > 512) {
    return { verb: null, args: [] };
  }
  const parts = text.split(/\s+/);
  if (parts.length > 8) {
    return { verb: null, args: [] };
  }
  return { verb: parts[0].toUpperCase(), args: parts.slice(1) };
}

function parseUint(token, low, high) {
  if (token === undefined || token === null || token === "") {
    return null;
  }
  let body = token;
  if (body[0] === "+") {
    body = body.slice(1);
    if (body === "") return null;
  }
  if (body[0] === "-") return null;
  for (const ch of body) {
    if (ch < "0" || ch > "9") return null;
  }
  if (body.length > 1 && body[0] === "0") return null;
  const value = parseInt(body, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function parseId(token) {
  if (token === undefined || token === null || token.length < 1 || token.length > 16) {
    return null;
  }
  for (const ch of token) {
    const isDigit = ch >= "0" && ch <= "9";
    const isLower = ch >= "a" && ch <= "z";
    const isUpper = ch >= "A" && ch <= "Z";
    if (!isDigit && !isLower && !isUpper) return null;
  }
  return token;
}

function parsePath(token) {
  if (token === undefined || token === null || token.length < 1 || token.length > 48) {
    return null;
  }
  for (const ch of token) {
    const code = ch.charCodeAt(0);
    if (code < 33 || code > 126) return null;
  }
  return token;
}

function parseMode(token, allowed) {
  if (token === undefined || token === null) return null;
  const mode = token.toLowerCase();
  return allowed.indexOf(mode) >= 0 ? mode : null;
}

module.exports = { VERBS, splitLine, parseUint, parseId, parsePath, parseMode };
