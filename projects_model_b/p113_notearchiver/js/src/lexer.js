"use strict";

const ALPHABET = /^[a-z0-9_-]+$/;
const MAX_WORDS = 1000000;
const MAX_TAG_LEN = 16;
const MAX_TAGS = 8;
const MAX_IDENT = 24;

function tokenize(line) {
  const flat = line.replace(/\t/g, " ").trim();
  return flat.split(" ").filter((token) => token.length > 0);
}

function decodeIdent(text) {
  if (typeof text !== "string" || text.length === 0 || text.length > MAX_IDENT) {
    return null;
  }
  if (!ALPHABET.test(text.toLowerCase())) {
    return null;
  }
  return text;
}

function decodeInt(text, low, high) {
  if (typeof text !== "string" || !/^[+-]?\d+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function decodeTags(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  const raw = text.split(",");
  if (raw.length > MAX_TAGS) {
    return null;
  }
  const tags = [];
  for (let i = 0; i < raw.length; i += 1) {
    const item = raw[i];
    if (item.length === 0 || item.length > MAX_TAG_LEN) {
      return null;
    }
    if (decodeIdent(item) === null) {
      return null;
    }
    if (tags.indexOf(item) < 0) {
      tags.push(item);
    }
  }
  return tags;
}

function parseLine(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { ok: false, error: "ERR CMD" };
  }
  const verb = tokens[0].toUpperCase();
  if (decodeIdent(verb) === null) {
    return { ok: false, error: "ERR CMD" };
  }
  const pairs = Object.create(null);
  const keys = [];
  for (let i = 1; i < tokens.length; i += 1) {
    const token = tokens[i];
    const cut = token.indexOf("=");
    if (cut < 0) {
      return { ok: false, error: "ERR ARG" };
    }
    const key = token.slice(0, cut).toLowerCase();
    if (decodeIdent(key) === null || Object.prototype.hasOwnProperty.call(pairs, key)) {
      return { ok: false, error: "ERR KEY" };
    }
    pairs[key] = token.slice(cut + 1);
    keys.push(key);
  }
  return { ok: true, request: { verb, pairs, keys } };
}

module.exports = {
  MAX_WORDS,
  decodeIdent,
  decodeInt,
  decodeTags,
  parseLine,
  tokenize,
};
