"use strict";

const LANGS = ["py", "js", "cpp", "c"];
const KINDS = ["core", "util", "test"];
const FIELDS = ["lang", "kind", "loc", "blank", "comment", "cplx"];
const METRICS = ["loc", "code", "blank", "comment", "cplx", "density", "risk"];
const NUM_LIMITS = {
  loc: [1, 20000],
  blank: [0, 20000],
  comment: [0, 20000],
  cplx: [0, 5000],
};
const MAX_FILES = 200;

function tokenOk(value, maxLen = 24) {
  if (!value || value.length > maxLen) {
    return false;
  }
  for (let i = 0; i < value.length; i += 1) {
    const code = value.charCodeAt(i);
    const alpha = (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
    const digit = code >= 48 && code <= 57;
    if (!alpha && !digit && value[i] !== "_" && value[i] !== "-" && value[i] !== ".") {
      return false;
    }
  }
  return true;
}

function readInt(tok, lo, hi) {
  if (!tok) {
    return ["ARGS", null];
  }
  const start = tok[0] === "-" ? 1 : 0;
  if (start >= tok.length) {
    return ["ARGS", null];
  }
  let value = 0;
  for (let i = start; i < tok.length; i += 1) {
    const code = tok.charCodeAt(i);
    if (code < 48 || code > 57) {
      return ["ARGS", null];
    }
    value = value * 10 + (code - 48);
    if (value > 100000000) {
      return ["ARGS", null];
    }
  }
  if (start === 1) {
    value = -value;
  }
  if (value < lo || value > hi) {
    return ["RANGE", null];
  }
  return [null, value];
}

function parseAdd(parts) {
  if (parts.length !== 8) {
    return ["ARGS", null];
  }
  const fid = parts[1];
  const lang = parts[2];
  const kind = parts[3];
  if (!tokenOk(fid)) {
    return ["ID", null];
  }
  if (!LANGS.includes(lang) || !KINDS.includes(kind)) {
    return ["ENUM", null];
  }
  const data = { id: fid, lang, kind };
  const tail = [["loc", 4], ["blank", 5], ["comment", 6], ["cplx", 7]];
  for (const [field, pos] of tail) {
    const bounds = NUM_LIMITS[field];
    const [err, value] = readInt(parts[pos], bounds[0], bounds[1]);
    if (err) {
      return [err, null];
    }
    data[field] = value;
  }
  return [null, data];
}

function parseSet(parts) {
  if (parts.length !== 4) {
    return ["ARGS", null];
  }
  const fid = parts[1];
  const field = parts[2];
  const raw = parts[3];
  if (!tokenOk(fid)) {
    return ["ID", null];
  }
  if (!FIELDS.includes(field)) {
    return ["FIELD", null];
  }
  let value = raw;
  if (field === "lang") {
    if (!LANGS.includes(raw)) {
      return ["ENUM", null];
    }
  } else if (field === "kind") {
    if (!KINDS.includes(raw)) {
      return ["ENUM", null];
    }
  } else {
    const bounds = NUM_LIMITS[field];
    const [err, parsed] = readInt(raw, bounds[0], bounds[1]);
    if (err) {
      return [err, null];
    }
    value = parsed;
  }
  return [null, [fid, field, value]];
}

function parseFilter(parts, allowEmpty = true) {
  const low = allowEmpty ? 1 : 2;
  if (parts.length < low || parts.length > 3) {
    return ["ARGS", null];
  }
  const lang = parts.length >= 2 ? parts[1] : "*";
  const kind = parts.length >= 3 ? parts[2] : "*";
  if (lang !== "*" && !LANGS.includes(lang)) {
    return ["ENUM", null];
  }
  if (kind !== "*" && !KINDS.includes(kind)) {
    return ["ENUM", null];
  }
  return [null, [lang, kind]];
}

function parseRank(parts) {
  if (parts.length !== 3) {
    return ["ARGS", null];
  }
  const [err, k] = readInt(parts[1], 1, 50);
  if (err) {
    return [err, null];
  }
  if (!METRICS.includes(parts[2])) {
    return ["ENUM", null];
  }
  return [null, [k, parts[2]]];
}

function parseCount(parts) {
  if (parts.length < 1 || parts.length > 2) {
    return ["ARGS", null];
  }
  if (parts.length === 1) {
    return [null, 1];
  }
  return readInt(parts[1], 1, 100);
}

function parseBatch(parts) {
  if (parts.length !== 2) {
    return ["ARGS", null];
  }
  if (!["BEGIN", "COMMIT", "ROLLBACK"].includes(parts[1])) {
    return ["ARGS", null];
  }
  return [null, parts[1]];
}

module.exports = {
  LANGS, KINDS, FIELDS, METRICS, NUM_LIMITS, MAX_FILES,
  tokenOk, readInt, parseAdd, parseSet, parseFilter, parseRank,
  parseCount, parseBatch,
};
