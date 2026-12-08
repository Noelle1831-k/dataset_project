"use strict";

const MAX_INT_DIGITS = 9;

// Letters and underscores only: verb/key shape gate.
function isWord(text) {
  if (typeof text !== "string" || text.length === 0) {
    return false;
  }
  for (let index = 0; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    const lower = code >= 97 && code <= 122;
    const upper = code >= 65 && code <= 90;
    if (!lower && !upper && code !== 95) {
      return false;
    }
  }
  return true;
}

function splitTokens(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseVerb(tokens) {
  if (tokens.length === 0) {
    return { ok: false, code: "SYNTAX" };
  }
  if (!isWord(tokens[0])) {
    return { ok: false, code: "SYNTAX" };
  }
  return { ok: true, verb: tokens[0].toUpperCase() };
}

function parsePairs(tokens) {
  const fields = {};
  const seen = new Set();
  for (let index = 0; index < tokens.length; index += 1) {
    const token = tokens[index];
    const split = token.split("=");
    if (split.length !== 2) {
      return { ok: false, code: "SYNTAX" };
    }
    const key = split[0];
    const value = split[1];
    if (!isWord(key) || value === "") {
      return { ok: false, code: "SYNTAX" };
    }
    if (seen.has(key)) {
      return { ok: false, code: "SYNTAX" };
    }
    seen.add(key);
    fields[key] = value;
  }
  return { ok: true, fields };
}

// Strict base-10 decode inside an inclusive range; null on any fault.
function decodeInt(text, low, high) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  const negative = text[0] === "-";
  const body = negative ? text.slice(1) : text;
  if (body.length === 0 || body.length > MAX_INT_DIGITS) {
    return null;
  }
  for (let index = 0; index < body.length; index += 1) {
    const code = body.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = Number(text);
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function checkKeys(fields, allowed, required) {
  const allowedSet = new Set(allowed);
  const keyList = Object.keys(fields);
  for (let index = 0; index < keyList.length; index += 1) {
    if (!allowedSet.has(keyList[index])) {
      return false;
    }
  }
  for (let index = 0; index < required.length; index += 1) {
    if (!Object.prototype.hasOwnProperty.call(fields, required[index])) {
      return false;
    }
  }
  return true;
}

module.exports = { isWord, splitTokens, parseVerb, parsePairs, decodeInt, checkKeys };
