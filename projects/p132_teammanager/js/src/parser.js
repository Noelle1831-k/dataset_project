"use strict";

const ROLES = ["gk", "def", "mid", "fwd"];

function stripEdges(line) {
  let start = 0;
  let end = line.length;
  const blanks = " \t\r\n";
  while (start < end && blanks.indexOf(line[start]) >= 0) {
    start += 1;
  }
  while (end > start && blanks.indexOf(line[end - 1]) >= 0) {
    end -= 1;
  }
  return line.slice(start, end);
}

function tokenize(line) {
  const parts = [];
  let cur = "";
  const text = stripEdges(line);
  for (const ch of text) {
    if (ch === " " || ch === "\t") {
      if (cur.length > 0) {
        parts.push(cur);
        cur = "";
      }
    } else {
      cur += ch;
    }
  }
  if (cur.length > 0) {
    parts.push(cur);
  }
  return parts;
}

function parseArg(text, low, high) {
  if (text === undefined || text === null || text.length === 0) {
    return null;
  }
  let body = text;
  let sign = 1;
  if (body[0] === "-" || body[0] === "+") {
    if (body[0] === "-") {
      sign = -1;
    }
    body = body.slice(1);
  }
  if (body.length === 0 || body.length > 12) {
    return null;
  }
  for (const ch of body) {
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = sign * Number(body);
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parseRole(text) {
  for (const role of ROLES) {
    if (text === role) {
      return role;
    }
  }
  return null;
}

function validId(text, maxLen) {
  const limit = maxLen === undefined ? 16 : maxLen;
  if (text === undefined || text === null || text.length === 0) {
    return false;
  }
  if (text.length > limit) {
    return false;
  }
  for (const ch of text) {
    if (ch >= "a" && ch <= "z") {
      continue;
    }
    if (ch >= "A" && ch <= "Z") {
      continue;
    }
    if (ch >= "0" && ch <= "9") {
      continue;
    }
    if (ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function arity(tokens, count) {
  return tokens.length === count;
}

module.exports = { ROLES, tokenize, parseArg, parseRole, validId, arity };
