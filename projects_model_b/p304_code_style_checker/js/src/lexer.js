"use strict";

const MAX_COUNT = 1000000;
const MAX_PATH = 120;
const LANGS = ["PY", "JS", "CPP", "C"];

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function decodeInt(token, low = 0, high = MAX_COUNT) {
  if (typeof token !== "string" || !/^-?\d+$/.test(token)) {
    return { value: null, error: "BAD_INT" };
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return { value: null, error: "BAD_RANGE" };
  }
  return { value, error: null };
}

function decodeId(token) {
  if (typeof token !== "string" || token.length < 2 || token.length > 7) {
    return { value: null, error: "BAD_ID" };
  }
  if (token[0] !== "F" || !/^\d+$/.test(token.slice(1))) {
    return { value: null, error: "BAD_ID" };
  }
  return { value: token, error: null };
}

function decodeLang(token) {
  const value = String(token).toUpperCase();
  if (!LANGS.includes(value)) {
    return { value: null, error: "BAD_LANGUAGE" };
  }
  return { value, error: null };
}

function decodePath(token) {
  if (token.length === 0 || token.length > MAX_PATH) {
    return { value: null, error: "BAD_PATH" };
  }
  if (!/^[A-Za-z0-9/._-]+$/.test(token)) {
    return { value: null, error: "BAD_PATH" };
  }
  if (token.startsWith("/") || token.endsWith("/") || token.includes("//")) {
    return { value: null, error: "BAD_PATH" };
  }
  return { value: token, error: null };
}

function parsePairs(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const marker = token.indexOf("=");
    if (marker < 0) {
      return { pairs: null, error: "SYNTAX" };
    }
    const key = token.slice(0, marker).toLowerCase();
    const value = token.slice(marker + 1);
    if (key.length === 0 || value.length === 0 || Object.hasOwn(pairs, key)) {
      return { pairs: null, error: "SYNTAX" };
    }
    pairs[key] = value;
  }
  return { pairs, error: null };
}

module.exports = {
  MAX_COUNT, MAX_PATH, LANGS, tokenize, decodeInt, decodeId, decodeLang, decodePath, parsePairs,
};
