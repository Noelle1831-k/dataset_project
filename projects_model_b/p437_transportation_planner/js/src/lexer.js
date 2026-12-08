"use strict";

const MAX_LINE_LEN = 2048;
const ID_MAX_LEN = 12;
const ID_CHARS = "abcdefghijklmnopqrstuvwxyz0123456789_";
const LOWER_WORD = "abcdefghijklmnopqrstuvwxyz";
const MODES = ["BUS", "TRAIN", "CAR", "WALK", "BIKE"];
const INT_PATTERN = /^-?\d+$/;

function isVerb(word) {
  if (!word) {
    return false;
  }
  for (let i = 0; i < word.length; i += 1) {
    const ch = word[i];
    if (ch < "A" || ch > "Z") {
      return false;
    }
  }
  return true;
}

function isKey(word) {
  if (!word || word.length > 16) {
    return false;
  }
  for (let i = 0; i < word.length; i += 1) {
    if (LOWER_WORD.indexOf(word[i]) < 0) {
      return false;
    }
  }
  return true;
}

function tokenize(line) {
  const text = line.trim();
  if (text.length > MAX_LINE_LEN) {
    return { verb: null, fields: null, err: "BAD_SYNTAX" };
  }
  const parts = text.split(/\s+/);
  const verb = parts[0];
  if (!isVerb(verb)) {
    return { verb: null, fields: null, err: "BAD_SYNTAX" };
  }
  const fields = {};
  for (let i = 1; i < parts.length; i += 1) {
    const token = parts[i];
    if (token.split("=").length !== 2) {
      return { verb: null, fields: null, err: "BAD_SYNTAX" };
    }
    const [key, value] = token.split("=");
    if (!isKey(key) || value.length === 0) {
      return { verb: null, fields: null, err: "BAD_SYNTAX" };
    }
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      return { verb: null, fields: null, err: "BAD_SYNTAX" };
    }
    fields[key] = value;
  }
  return { verb, fields, err: null };
}

function decodeInt(raw, low, high) {
  if (!INT_PATTERN.test(raw)) {
    return { value: null, err: "BAD_VALUE" };
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return { value: null, err: "BAD_VALUE" };
  }
  return { value, err: null };
}

function decodeId(raw) {
  if (!raw || raw.length > ID_MAX_LEN) {
    return { value: null, err: "BAD_VALUE" };
  }
  if (LOWER_WORD.indexOf(raw[0]) < 0) {
    return { value: null, err: "BAD_VALUE" };
  }
  for (let i = 0; i < raw.length; i += 1) {
    if (ID_CHARS.indexOf(raw[i]) < 0) {
      return { value: null, err: "BAD_VALUE" };
    }
  }
  return { value: raw, err: null };
}

module.exports = { MAX_LINE_LEN, ID_MAX_LEN, MODES, isVerb, isKey, tokenize, decodeInt, decodeId };
