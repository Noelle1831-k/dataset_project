"use strict";
// Line tokenizer, key=value decoding and strict integer validation.

const MAX_LINE = 512;
const MAX_TOKENS = 16;
const ID_MAX = 16;
const NAME_MAX = 24;
const INT64_POS = "9223372036854775807";
const INT64_NEG = "9223372036854775808";

function tokenize(line) {
  if (line.length > MAX_LINE) return { code: "E_SYNTAX", tokens: [] };
  const tokens = line.trim().split(/\s+/).filter(Boolean);
  if (tokens.length === 0 || tokens.length > MAX_TOKENS) {
    return { code: "E_SYNTAX", tokens: [] };
  }
  return { code: "OK", tokens };
}

function splitPair(token) {
  const at = token.indexOf("=");
  if (at <= 0 || at !== token.lastIndexOf("=") || at === token.length - 1) {
    return { code: "E_SYNTAX", key: "", value: "" };
  }
  const key = token.slice(0, at);
  const value = token.slice(at + 1);
  if (!/^[a-z]+$/.test(key)) return { code: "E_SYNTAX", key: "", value: "" };
  for (let i = 0; i < value.length; i += 1) {
    const code = value.charCodeAt(i);
    if (code < 32 || code > 126) return { code: "E_SYNTAX", key: "", value: "" };
  }
  return { code: "OK", key, value };
}

function collectPairs(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const split = splitPair(token);
    if (split.code !== "OK") return { code: split.code, pairs: null };
    if (Object.prototype.hasOwnProperty.call(pairs, split.key)) {
      return { code: "E_SYNTAX", pairs: null };
    }
    pairs[split.key] = split.value;
  }
  return { code: "OK", pairs };
}

function decodeInt(text) {
  if (!text) return { code: "E_TYPE", value: 0 };
  const negative = text[0] === "-";
  const body = negative ? text.slice(1) : text;
  if (!body || !/^[0-9]+$/.test(body)) return { code: "E_TYPE", value: 0 };
  const normalized = body.replace(/^0+/, "") || "0";
  const limit = negative ? INT64_NEG : INT64_POS;
  if (normalized.length > 19) return { code: "E_RANGE", value: 0 };
  if (normalized.length === 19 && normalized > limit) {
    return { code: "E_RANGE", value: 0 };
  }
  const magnitude = Number(normalized);
  return { code: "OK", value: negative ? -magnitude : magnitude };
}

function validId(text) {
  return text.length >= 1 && text.length <= ID_MAX && /^[A-Za-z][A-Za-z0-9_]*$/.test(text);
}

function validName(text) {
  return text.length >= 1 && text.length <= NAME_MAX && /^[A-Za-z][A-Za-z0-9_.-]*$/.test(text);
}

function missingKeys(pairs, required) {
  return required.filter((key) => !Object.prototype.hasOwnProperty.call(pairs, key));
}

function isComment(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 || trimmed.startsWith("#");
}

module.exports = {
  MAX_LINE, MAX_TOKENS, tokenize, splitPair, collectPairs, decodeInt,
  validId, validName, missingKeys, isComment,
};
