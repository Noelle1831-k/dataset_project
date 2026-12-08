"use strict";

// Line tokenizer and typed scalar decoders for the challenge protocol.

function isLetterKey(text) {
  if (!text) {
    return false;
  }
  for (const ch of text) {
    const ok = (ch >= "a" && ch <= "z") || ch === "_";
    if (!ok) {
      return false;
    }
  }
  return true;
}

function isIntLiteral(text) {
  const digits = text.startsWith("-") ? text.slice(1) : text;
  if (!digits) {
    return false;
  }
  for (const ch of digits) {
    if (!(ch >= "0" && ch <= "9")) {
      return false;
    }
  }
  return true;
}

function tokenize(raw) {
  const text = raw.trim();
  if (!text) {
    return { ok: false, code: "EMPTY", cmd: "", pairs: {} };
  }
  const parts = text.split(/\s+/);
  const cmd = parts[0];
  for (const ch of cmd) {
    if (!(ch >= "A" && ch <= "Z")) {
      return { ok: false, code: "SYNTAX", cmd: "", pairs: {} };
    }
  }
  const pairs = {};
  for (let i = 1; i < parts.length; i += 1) {
    const token = parts[i];
    const cut = token.indexOf("=");
    if (cut <= 0 || cut !== token.lastIndexOf("=") || cut === token.length - 1) {
      return { ok: false, code: "SYNTAX", cmd: "", pairs: {} };
    }
    const key = token.slice(0, cut);
    const value = token.slice(cut + 1);
    if (!isLetterKey(key) || !value) {
      return { ok: false, code: "SYNTAX", cmd: "", pairs: {} };
    }
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      return { ok: false, code: "SYNTAX", cmd: "", pairs: {} };
    }
    pairs[key] = value;
  }
  return { ok: true, code: "", cmd, pairs };
}

function intField(pairs, key, low, high, required = true) {
  if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
    return { value: null, code: required ? "ARG" : "" };
  }
  const raw = pairs[key];
  if (!isIntLiteral(raw)) {
    return { value: null, code: "ARG" };
  }
  const value = parseInt(raw, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return { value: null, code: "RANGE" };
  }
  return { value, code: "" };
}

function wordField(pairs, key, allowed, required = true) {
  if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
    return { value: null, code: required ? "ARG" : "" };
  }
  const value = pairs[key];
  if (!allowed.includes(value)) {
    return { value: null, code: "ARG" };
  }
  return { value, code: "" };
}

function noExtraKeys(pairs, allowed) {
  return Object.keys(pairs).every((key) => allowed.includes(key));
}

function patternId(text, maxLen) {
  if (!text || text.length > maxLen) {
    return false;
  }
  if (!(text[0] >= "a" && text[0] <= "z")) {
    return false;
  }
  for (const ch of text.slice(1)) {
    const ok = (ch >= "a" && ch <= "z") || (ch >= "0" && ch <= "9") || ch === "_";
    if (!ok) {
      return false;
    }
  }
  return true;
}

module.exports = { tokenize, intField, wordField, noExtraKeys, patternId };
