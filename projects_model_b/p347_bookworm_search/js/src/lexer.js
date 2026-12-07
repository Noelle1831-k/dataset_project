"use strict";

const FIELD_KEYS = ["title", "author", "year", "genre", "keywords", "rating", "pages", "status"];
const SORT_KEYS = ["rating_desc", "rating_asc", "year_desc", "year_asc", "title_asc", "pages_asc"];
const INT_RE = /^-?[0-9]+$/;
const ID_RE = /^[A-Za-z0-9_-]{1,64}$/;

class LexError extends Error {
  constructor(code, detail) {
    super(detail || code);
    this.code = code;
  }
}

function splitCommand(line) {
  const trimmed = line.trim();
  if (!trimmed) throw new LexError("SYNTAX", "blank");
  const gap = trimmed.search(/[ \t]/);
  if (gap < 0) return { verb: trimmed.toUpperCase(), tail: "" };
  return { verb: trimmed.slice(0, gap).toUpperCase(), tail: trimmed.slice(gap + 1).trim() };
}

function splitPipe(tail) {
  if (!tail.includes("|")) throw new LexError("SYNTAX", "expected pipe record");
  return tail.split("|").map((seg) => seg.trim());
}

function parseInteger(text, low, high, name) {
  const raw = String(text).trim();
  if (!INT_RE.test(raw)) throw new LexError("BAD_ARG", name);
  const value = Number(raw);
  if (!Number.isSafeInteger(value)) throw new LexError("RANGE", name);
  if (value < low || value > high) throw new LexError("RANGE", name);
  return value;
}

function parsePairs(tokens, allowed) {
  const out = {};
  for (const token of tokens) {
    const eq = token.indexOf("=");
    if (eq < 0) throw new LexError("SYNTAX", token);
    const key = token.slice(0, eq).trim().toLowerCase();
    const value = token.slice(eq + 1).trim();
    if (!allowed.includes(key)) throw new LexError("BAD_ARG", key);
    if (Object.prototype.hasOwnProperty.call(out, key)) throw new LexError("BAD_ARG", key);
    out[key] = value;
  }
  return out;
}

function validId(text) {
  return ID_RE.test(String(text).trim());
}

function keywordList(text) {
  const raw = String(text).trim();
  if (raw === "" || raw === "-") return [];
  const seen = [];
  for (const chunk of raw.split(";")) {
    const token = chunk.trim().toLowerCase();
    if (token && !seen.includes(token)) seen.push(token);
  }
  return seen;
}

module.exports = {
  FIELD_KEYS,
  SORT_KEYS,
  LexError,
  splitCommand,
  splitPipe,
  parseInteger,
  parsePairs,
  validId,
  keywordList,
};
