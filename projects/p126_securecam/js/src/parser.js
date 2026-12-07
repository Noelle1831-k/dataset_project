"use strict";

const ID_MAX_LEN = 32;
const INT_ABS_LIMIT = 1000000000;
const ID_PUNCT = "_-:";
const EVENT_KINDS = ["MOTION", "TAMPER", "BREACH", "AUTH", "OFFLINE"];

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isAlphaNumCode(code) {
  if (code >= 48 && code <= 57) {
    return true;
  }
  if (code >= 65 && code <= 90) {
    return true;
  }
  return code >= 97 && code <= 122;
}

function is_valid_id(text) {
  if (text === undefined || text === null) {
    return false;
  }
  const n = text.length;
  if (n === 0 || n > ID_MAX_LEN) {
    return false;
  }
  for (let i = 0; i < n; i += 1) {
    const code = text.charCodeAt(i);
    if (isAlphaNumCode(code)) {
      continue;
    }
    if (ID_PUNCT.indexOf(text.charAt(i)) >= 0) {
      continue;
    }
    return false;
  }
  return true;
}

function is_valid_kind(text) {
  for (let i = 0; i < EVENT_KINDS.length; i += 1) {
    if (text === EVENT_KINDS[i]) {
      return true;
    }
  }
  return false;
}

function parse_int(text) {
  if (text === undefined || text === null || text.length === 0) {
    return { ok: false, value: 0 };
  }
  let start = 0;
  let sign = 1;
  const head = text.charAt(0);
  if (head === "-") {
    sign = -1;
    start = 1;
  } else if (head === "+") {
    start = 1;
  }
  if (start >= text.length) {
    return { ok: false, value: 0 };
  }
  let value = 0;
  while (start < text.length) {
    const ch = text.charCodeAt(start);
    if (ch < 48 || ch > 57) {
      return { ok: false, value: 0 };
    }
    value = value * 10 + (ch - 48);
    if (value > INT_ABS_LIMIT) {
      return { ok: false, value: 0 };
    }
    start += 1;
  }
  return { ok: true, value: sign * value };
}

function in_range(value, low, high) {
  return value >= low && value <= high;
}

function parse_bounded(text, low, high) {
  const parsed = parse_int(text);
  if (!parsed.ok) {
    return { code: "ERR BAD_INT", value: 0 };
  }
  if (!in_range(parsed.value, low, high)) {
    return { code: "ERR RANGE", value: 0 };
  }
  return { code: null, value: parsed.value };
}

module.exports = {
  ID_MAX_LEN,
  EVENT_KINDS,
  tokenize,
  is_valid_id,
  is_valid_kind,
  parse_int,
  in_range,
  parse_bounded,
};
