"use strict";
// Tokenization and typed decoding shared by every command handler.

function tokenize(line) {
  const raw = line.trim();
  if (raw.length === 0) {
    return [];
  }
  return raw.split(/\s+/).map((text, index) => ({ text, index }));
}

function decodeInt(token, low, high, errorCode) {
  const text = token.text;
  if (!/^-?\d+$/.test(text)) {
    return { value: null, error: "ERR BAD_AMOUNT" };
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return { value: null, error: errorCode };
  }
  return { value, error: null };
}

function decodePositive(token, high, errorCode) {
  return decodeInt(token, 0, high, errorCode);
}

function decodeId(token) {
  if (!/^[A-Za-z0-9_-]{1,16}$/.test(token.text)) {
    return { value: null, error: "ERR BAD_ID" };
  }
  return { value: token.text, error: null };
}

function decodeCategory(token) {
  if (!/^[a-z][a-z0-9_-]{0,15}$/.test(token.text)) {
    return { value: null, error: "ERR BAD_CATEGORY" };
  }
  return { value: token.text, error: null };
}

module.exports = {
  tokenize,
  decodeInt,
  decodePositive,
  decodeId,
  decodeCategory,
};
