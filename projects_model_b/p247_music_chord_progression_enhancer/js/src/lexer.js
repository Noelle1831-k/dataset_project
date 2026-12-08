"use strict";

const ROOTS = ["C", "D", "E", "F", "G", "A", "B"];
const QUALITIES = ["maj", "min", "sus4", "min7", "dom7", "dim7"];
const FILTER_KEYS = ["root", "quality", "min_beats", "max_beats", "sort", "limit"];

function createError(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function parseId(token) {
  if (token.length < 1 || token.length > 16) {
    throw createError("ERR BAD_ID");
  }
  const normalized = token.toUpperCase();
  for (const char of normalized) {
    const ascii = (char >= "A" && char <= "Z") || (char >= "0" && char <= "9") || char === "_";
    if (!ascii) {
      throw createError("ERR BAD_ID");
    }
  }
  return normalized;
}

function parseRoot(token) {
  const root = token.toUpperCase();
  if (!ROOTS.includes(root)) {
    throw createError("ERR BAD_ROOT");
  }
  return root;
}

function parseQuality(token) {
  const quality = token.toLowerCase();
  if (!QUALITIES.includes(quality)) {
    throw createError("ERR BAD_QUALITY");
  }
  return quality;
}

function parseInteger(token, low, high, code) {
  if (!/^[0-9]+$/.test(token)) {
    throw createError(code);
  }
  const value = Number.parseInt(token, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw createError(code);
  }
  return value;
}

function parseBeats(token) {
  return parseInteger(token, 1, 16, "ERR BAD_BEATS");
}

function parseFilter(tokens) {
  const raw = {};
  for (const token of tokens) {
    const parts = token.split("=");
    if (parts.length !== 2 || !FILTER_KEYS.includes(parts[0]) || parts[1] === "") {
      throw createError("ERR BAD_FILTER");
    }
    if (Object.prototype.hasOwnProperty.call(raw, parts[0])) {
      throw createError("ERR BAD_FILTER");
    }
    raw[parts[0]] = parts[1];
  }
  const filters = {};
  if (raw.root !== undefined) {
    filters.root = parseRoot(raw.root);
  }
  if (raw.quality !== undefined) {
    filters.quality = parseQuality(raw.quality);
  }
  for (const key of ["min_beats", "max_beats"]) {
    if (raw[key] !== undefined) {
      filters[key] = parseInteger(raw[key], 1, 16, "ERR BAD_FILTER");
    }
  }
  if (raw.sort !== undefined) {
    if (raw.sort !== "id" && raw.sort !== "score") {
      throw createError("ERR BAD_FILTER");
    }
    filters.sort = raw.sort;
  }
  if (raw.limit !== undefined) {
    filters.limit = parseInteger(raw.limit, 1, 50, "ERR BAD_LIMIT");
  }
  const low = filters.min_beats === undefined ? 1 : filters.min_beats;
  const high = filters.max_beats === undefined ? 16 : filters.max_beats;
  if (low > high) {
    throw createError("ERR BAD_FILTER");
  }
  return filters;
}

module.exports = {
  ROOTS,
  QUALITIES,
  createError,
  tokenize,
  parseId,
  parseRoot,
  parseQuality,
  parseInteger,
  parseBeats,
  parseFilter,
};
