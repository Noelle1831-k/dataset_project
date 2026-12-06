"use strict";

const MAX_ID_LEN = 24;
const MAX_TEXT_LEN = 40;
const MAX_TAGS = 4;
const MAX_TAG_LEN = 16;

const OK = 0;
const BAD_TYPE = 1;
const BAD_RANGE = 2;
const BAD_TAG = 3;

const ERR_SYNTAX = "ERR SYNTAX";
const ERR_ARG_COUNT = "ERR ARG_COUNT";
const ERR_BAD_ID = "ERR BAD_ID";
const ERR_BAD_FIELD = "ERR BAD_FIELD";
const ERR_BAD_VALUE = "ERR BAD_VALUE";
const ERR_BAD_MODE = "ERR BAD_MODE";
const ERR_BAD_RANGE = "ERR BAD_RANGE";
const ERR_DUP_ID = "ERR DUP_ID";
const ERR_NOT_FOUND = "ERR NOT_FOUND";
const ERR_LIMIT = "ERR LIMIT";
const ERR_EMPTY_HISTORY = "ERR EMPTY_HISTORY";

function tokenize(line) {
  const text = String(line).trim();
  if (text === "") {
    return null;
  }
  let pos = 0;
  while (pos < text.length && text[pos] !== " " && text[pos] !== "\t") {
    pos += 1;
  }
  const command = text.slice(0, pos).toUpperCase();
  const rest = text.slice(pos).trim();
  return { command: command, rest: rest };
}

function splitFields(rest, expected) {
  if (rest === "") {
    return null;
  }
  const fields = rest.split("|").map((piece) => piece.trim());
  if (fields.length !== expected) {
    return null;
  }
  return fields;
}

function isAlnum(code) {
  if (code >= 48 && code <= 57) {
    return true;
  }
  if (code >= 65 && code <= 90) {
    return true;
  }
  return code >= 97 && code <= 122;
}

function isAsciiPrintable(text) {
  for (let index = 0; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    if (code < 32 || code > 126 || code === 124) {
      return false;
    }
  }
  return true;
}

function validId(value) {
  if (value.length === 0 || value.length > MAX_ID_LEN) {
    return false;
  }
  if (!isAlnum(value.charCodeAt(0))) {
    return false;
  }
  for (let index = 1; index < value.length; index += 1) {
    const ch = value[index];
    if (!isAlnum(value.charCodeAt(index)) && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function validText(value) {
  const trimmed = value.trim();
  if (trimmed.length === 0 || trimmed.length > MAX_TEXT_LEN) {
    return false;
  }
  return isAsciiPrintable(trimmed);
}

function parseInteger(value, low, high) {
  if (value.length === 0 || value.length > 9) {
    return { code: BAD_TYPE, value: 0 };
  }
  for (let index = 0; index < value.length; index += 1) {
    const ch = value[index];
    if (ch < "0" || ch > "9") {
      return { code: BAD_TYPE, value: 0 };
    }
  }
  const number = parseInt(value, 10);
  if (number < low || number > high) {
    return { code: BAD_RANGE, value: 0 };
  }
  return { code: OK, value: number };
}

function validTag(value) {
  if (value.length === 0 || value.length > MAX_TAG_LEN) {
    return false;
  }
  for (let index = 0; index < value.length; index += 1) {
    const ch = value[index];
    if ((ch >= "a" && ch <= "z") || (ch >= "0" && ch <= "9") || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function parseTags(value) {
  if (value === "-" || value === "") {
    return { code: OK, tags: [] };
  }
  const pieces = value.split(",");
  if (pieces.length > MAX_TAGS) {
    return { code: BAD_TAG, tags: [] };
  }
  const seen = [];
  for (let index = 0; index < pieces.length; index += 1) {
    const tag = pieces[index].trim().toLowerCase();
    if (!validTag(tag)) {
      return { code: BAD_TAG, tags: [] };
    }
    if (seen.indexOf(tag) < 0) {
      seen.push(tag);
    }
  }
  seen.sort();
  return { code: OK, tags: seen };
}

function parseField(field, value) {
  if (field === "title" || field === "author") {
    if (!validText(value)) {
      return { code: BAD_TYPE, value: "" };
    }
    return { code: OK, value: value.trim() };
  }
  if (field === "year") {
    return parseInteger(value.trim(), 1000, 2100);
  }
  if (field === "pages") {
    return parseInteger(value.trim(), 1, 100000);
  }
  if (field === "rating") {
    return parseInteger(value.trim(), 0, 10000);
  }
  if (field === "tags") {
    const parsed = parseTags(value.trim());
    return { code: parsed.code, value: parsed.tags };
  }
  return { code: BAD_TYPE, value: null };
}

function parseQuery(mode, query) {
  if (mode !== "title" && mode !== "author" && mode !== "tag" && mode !== "any") {
    return { ok: false, error: ERR_BAD_MODE, text: "" };
  }
  const text = query.trim().toLowerCase();
  if (text.length === 0 || text.length > MAX_TEXT_LEN) {
    return { ok: false, error: ERR_BAD_VALUE, text: "" };
  }
  if (!isAsciiPrintable(text)) {
    return { ok: false, error: ERR_BAD_VALUE, text: "" };
  }
  return { ok: true, error: "", text: text };
}

module.exports = {
  MAX_BOOKS: 2000,
  MAX_ID_LEN: MAX_ID_LEN,
  MAX_TEXT_LEN: MAX_TEXT_LEN,
  MAX_TAGS: MAX_TAGS,
  MAX_TAG_LEN: MAX_TAG_LEN,
  OK: OK,
  BAD_TYPE: BAD_TYPE,
  BAD_RANGE: BAD_RANGE,
  BAD_TAG: BAD_TAG,
  ERR_SYNTAX: ERR_SYNTAX,
  ERR_ARG_COUNT: ERR_ARG_COUNT,
  ERR_BAD_ID: ERR_BAD_ID,
  ERR_BAD_FIELD: ERR_BAD_FIELD,
  ERR_BAD_VALUE: ERR_BAD_VALUE,
  ERR_BAD_MODE: ERR_BAD_MODE,
  ERR_BAD_RANGE: ERR_BAD_RANGE,
  ERR_DUP_ID: ERR_DUP_ID,
  ERR_NOT_FOUND: ERR_NOT_FOUND,
  ERR_LIMIT: ERR_LIMIT,
  ERR_EMPTY_HISTORY: ERR_EMPTY_HISTORY,
  tokenize: tokenize,
  splitFields: splitFields,
  validId: validId,
  validText: validText,
  validTag: validTag,
  parseInteger: parseInteger,
  parseTags: parseTags,
  parseField: parseField,
  parseQuery: parseQuery
};
