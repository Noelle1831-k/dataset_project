"use strict";

function tokenize(line) {
  return line.trim().split(/\s+/).filter(Boolean);
}

function parseSize(token) {
  if (typeof token !== "string" || !/^\d+$/.test(token)) {
    return undefined;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value > 1e15) {
    return undefined;
  }
  return value;
}

function parseKind(token) {
  if (typeof token !== "string") {
    return undefined;
  }
  const kind = token.toUpperCase();
  return kind === "FILE" || kind === "DIR" ? kind : undefined;
}

function validPath(token) {
  if (!token || token.length > 120) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const code = token.charCodeAt(i);
    if (code < 33 || code > 126) {
      return false;
    }
  }
  return true;
}

module.exports = { tokenize, parseSize, parseKind, validPath };
