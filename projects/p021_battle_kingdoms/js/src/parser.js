"use strict";

const INT_MIN = -2147483648;
const INT_MAX = 2147483647;

function tokenize(line) {
  const parts = [];
  let current = "";
  for (const ch of line.trim()) {
    if (ch === " " || ch === "\t") {
      if (current.length > 0) {
        parts.push(current);
        current = "";
      }
    } else {
      current += ch;
    }
  }
  if (current.length > 0) {
    parts.push(current);
  }
  return parts;
}

function parseInteger(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  let body = text;
  if (body[0] === "-") {
    body = body.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  for (const ch of body) {
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = parseInt(text, 10);
  if (!Number.isFinite(value) || value < INT_MIN || value > INT_MAX) {
    return null;
  }
  return value;
}

function parseEnum(text, allowed) {
  const upper = text === undefined ? "" : text.toUpperCase();
  for (const name of allowed) {
    if (name === upper) {
      return name;
    }
  }
  return null;
}

function validName(text) {
  if (text === undefined || text === "" || text.length > 24) {
    return false;
  }
  for (const ch of text) {
    const ok = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z") ||
      (ch >= "0" && ch <= "9") || ch === "_" || ch === "-";
    if (!ok) {
      return false;
    }
  }
  return true;
}

module.exports = { tokenize, parseInteger, parseEnum, validName };
