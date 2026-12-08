"use strict";

const CATEGORIES = Object.freeze(["WARM", "COOL", "MONO", "VIVID"]);
const ID_RE = /^[A-Za-z0-9_-]{1,16}$/;

function cleanLine(raw) {
  const text = String(raw).trim();
  if (text.length === 0 || text.startsWith("#")) {
    return null;
  }
  return text;
}

function tokenize(text) {
  return text.split(/\s+/);
}

function decodeInt(token) {
  if (typeof token !== "string" || token.length === 0) {
    return { ok: false, value: 0 };
  }
  const body = token[0] === "+" || token[0] === "-" ? token.slice(1) : token;
  if (!/^[0-9]{1,12}$/.test(body)) {
    return { ok: false, value: 0 };
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    return { ok: false, value: 0 };
  }
  return { ok: true, value };
}

function validId(token) {
  return typeof token === "string" && ID_RE.test(token);
}

function validCategory(token) {
  return CATEGORIES.includes(token);
}

function expectCount(tokens, count) {
  return tokens.length === count;
}

function decodeRange(token, low, high) {
  const decoded = decodeInt(token);
  if (!decoded.ok || decoded.value < low || decoded.value > high) {
    return { ok: false, value: 0 };
  }
  return decoded;
}

module.exports = {
  CATEGORIES,
  cleanLine,
  tokenize,
  decodeInt,
  validId,
  validCategory,
  expectCount,
  decodeRange,
};
