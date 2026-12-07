"use strict";

const MAX_INT = 2147483647;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseUint(text, lo, hi) {
  const low = lo === undefined ? 0 : lo;
  const high = hi === undefined ? MAX_INT : hi;
  if (text === undefined || text === null) {
    return null;
  }
  if (text.length === 0 || text.length > 12) {
    return null;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parseDur(text) {
  return parseUint(text, 1, 600000);
}

function parseTier(text) {
  return parseUint(text, 0, 4);
}

function parseTrans(text) {
  return parseUint(text, 0, 3);
}

function isIdent(text) {
  if (!text || text.length > 16) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    const digit = ch >= "0" && ch <= "9";
    if (lower || upper || digit || ch === "_") {
      continue;
    }
    return false;
  }
  return true;
}

function err(code) {
  return "ERR " + code;
}

function parseClipRecord(fields) {
  if (fields.length < 5) {
    return "ARGS";
  }
  const cid = fields[0];
  const src = fields[1];
  if (!isIdent(cid) || !isIdent(src)) {
    return "NUM";
  }
  const dur = parseDur(fields[2]);
  if (dur === null) {
    return "NUM";
  }
  const tier = parseTier(fields[3]);
  if (tier === null) {
    return "NUM";
  }
  const trans = parseTrans(fields[4]);
  if (trans === null) {
    return "NUM";
  }
  return { id: cid, src: src, dur: dur, tier: tier, trans: trans };
}

function parseSliceArgs(args) {
  if (args.length === 0) {
    return { start: 0, count: -1 };
  }
  if (args.length !== 2) {
    return "ARGS";
  }
  const start = parseUint(args[0], 0, MAX_INT);
  const count = parseUint(args[1], 0, MAX_INT);
  if (start === null || count === null) {
    return "NUM";
  }
  return { start: start, count: count };
}

module.exports = {
  MAX_INT,
  tokenize,
  parseUint,
  parseDur,
  parseTier,
  parseTrans,
  isIdent,
  err,
  parseClipRecord,
  parseSliceArgs,
};
