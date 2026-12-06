"use strict";

const KINDS = ["food", "fashion", "tradition", "music"];
const FIELDS = ["title", "region", "kind", "quality", "popularity", "visits"];

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function validId(text) {
  if (text.length === 0 || text.length > 20) {
    return false;
  }
  return /^[A-Za-z0-9_]+$/.test(text);
}

function validTitle(text) {
  return text.length > 0 && text.length <= 40;
}

function validRegion(text) {
  if (text.length === 0 || text.length > 20) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(text);
}

function isKind(text) {
  return KINDS.indexOf(text) >= 0;
}

function parseInteger(text) {
  if (text.length === 0) {
    return null;
  }
  let start = 0;
  if (text[0] === "+") {
    start = 1;
    if (text.length === 1) {
      return null;
    }
  } else if (text[0] === "-") {
    return null;
  }
  for (let i = start; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function parseQuality(text) {
  const value = parseInteger(text);
  if (value === null) {
    return { ok: false, code: "BAD_INT" };
  }
  if (value < 0 || value > 100) {
    return { ok: false, code: "RANGE" };
  }
  return { ok: true, value };
}

function parseVisits(text) {
  const value = parseInteger(text);
  if (value === null) {
    return { ok: false, code: "BAD_INT" };
  }
  if (value < 0 || value > 1000000000) {
    return { ok: false, code: "RANGE" };
  }
  return { ok: true, value };
}

function parseFilterRegion(text) {
  if (text === "*") {
    return { ok: true, value: "*" };
  }
  if (!validRegion(text)) {
    return { ok: false, code: "BAD_REGION" };
  }
  return { ok: true, value: text };
}

function parseKindFilter(text) {
  if (text === "*" || isKind(text)) {
    return { ok: true, value: text };
  }
  return { ok: false, code: "BAD_KIND" };
}

function parseCount(text, upper) {
  const value = parseInteger(text);
  if (value === null) {
    return { ok: false, code: "BAD_INT" };
  }
  if (value < 0 || value > upper) {
    return { ok: false, code: "RANGE" };
  }
  return { ok: true, value };
}

module.exports = {
  KINDS, FIELDS, tokenize, validId, validTitle, validRegion, isKind,
  parseInteger, parseQuality, parseVisits, parseFilterRegion,
  parseKindFilter, parseCount,
};
