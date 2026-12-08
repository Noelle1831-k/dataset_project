"use strict";

const NAME_RE = /^[A-Za-z0-9_-]+$/;

class LexError extends Error {
  constructor(code, detail) {
    super(code);
    this.code = code;
    this.detail = detail || "";
  }
}

function cleanLine(raw) {
  const line = raw.trim();
  if (!line || line.startsWith("#")) {
    return null;
  }
  return line;
}

function tokenize(line) {
  const parts = line.split(/\s+/);
  const cmd = parts[0].toUpperCase();
  const pairs = Object.create(null);
  for (let i = 1; i < parts.length; i += 1) {
    const token = parts[i];
    const split = token.split("=");
    if (split.length !== 2) {
      throw new LexError("SYNTAX", `pair=${token}`);
    }
    const key = split[0].toLowerCase();
    const value = split[1];
    if (!key || key in pairs || !value) {
      throw new LexError("SYNTAX", `key=${key}`);
    }
    pairs[key] = value;
  }
  return { cmd, pairs };
}

function checkKeys(pairs, allowed, required) {
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) {
      throw new LexError("SYNTAX", `key=${key}`);
    }
  }
  for (const key of required) {
    if (!(key in pairs)) {
      throw new LexError("ARG", `missing=${key}`);
    }
  }
}

function parseIntArg(pairs, key, low, high) {
  const text = pairs[key];
  if (!/^[0-9]+$/.test(text)) {
    throw new LexError("ARG", `int=${key}`);
  }
  const value = Number(text);
  if (value < low || value > high) {
    throw new LexError("ARG", `range=${key}`);
  }
  return value;
}

function parseName(pairs, key, limit) {
  const text = pairs[key];
  if (text.length > limit || !NAME_RE.test(text)) {
    throw new LexError("ARG", `name=${key}`);
  }
  return text.toLowerCase();
}

module.exports = { LexError, cleanLine, tokenize, checkKeys, parseIntArg, parseName };
