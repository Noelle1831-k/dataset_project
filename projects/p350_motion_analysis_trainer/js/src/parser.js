"use strict";

const MAX_ID = 100000;
const MAX_SCORE = 1000;
const MAX_FRAMES = 100000;
const MAX_RECORDS = 128;
const MAX_BUDGET = 1000;
const HISTORY_CAP = 64;
const OUTLIER_DELTA = 200;
const SPORTS = ["run", "swim", "jump", "lift"];

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(token) {
  if (token === undefined || token.length === 0) {
    return { ok: false, value: 0 };
  }
  let body = token;
  let sign = 1;
  if (body.charAt(0) === "-") {
    sign = -1;
    body = body.slice(1);
  }
  if (body.length === 0) {
    return { ok: false, value: 0 };
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) {
      return { ok: false, value: 0 };
    }
    value = value * 10 + (code - 48);
    if (value > 1000000000) {
      return { ok: false, value: 0 };
    }
  }
  return { ok: true, value: sign * value };
}

function parseId(token) {
  const parsed = parseInteger(token);
  if (!parsed.ok) {
    return { code: "SYNTAX", value: 0 };
  }
  if (parsed.value < 1 || parsed.value > MAX_ID) {
    return { code: "ID_RANGE", value: 0 };
  }
  return { code: "", value: parsed.value };
}

function parseScore(token) {
  const parsed = parseInteger(token);
  if (!parsed.ok) {
    return { code: "SYNTAX", value: 0 };
  }
  if (parsed.value < 0 || parsed.value > MAX_SCORE) {
    return { code: "RANGE", value: 0 };
  }
  return { code: "", value: parsed.value };
}

function parseFrames(token) {
  const parsed = parseInteger(token);
  if (!parsed.ok) {
    return { code: "SYNTAX", value: 0 };
  }
  if (parsed.value < 0 || parsed.value > MAX_FRAMES) {
    return { code: "RANGE", value: 0 };
  }
  return { code: "", value: parsed.value };
}

function parseSport(token) {
  for (const name of SPORTS) {
    if (name === token) {
      return { code: "", value: name };
    }
  }
  return { code: "SPORT", value: "" };
}

function parseBudget(token) {
  const parsed = parseInteger(token);
  if (!parsed.ok) {
    return { code: "SYNTAX", value: 0 };
  }
  if (parsed.value < 0 || parsed.value > MAX_BUDGET) {
    return { code: "RANGE", value: 0 };
  }
  return { code: "", value: parsed.value };
}

function validAthlete(token) {
  if (token === undefined || token.length === 0 || token.length > 32) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token.charAt(i);
    const code = token.charCodeAt(i);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (digit || upper || lower || ch === "_") {
      continue;
    }
    return false;
  }
  return true;
}

module.exports = {
  MAX_ID,
  MAX_SCORE,
  MAX_FRAMES,
  MAX_RECORDS,
  MAX_BUDGET,
  HISTORY_CAP,
  OUTLIER_DELTA,
  SPORTS,
  tokenize,
  parseInteger,
  parseId,
  parseScore,
  parseFrames,
  parseSport,
  parseBudget,
  validAthlete
};
