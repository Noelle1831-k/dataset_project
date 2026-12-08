"use strict";

const ID_PATTERN = /^[A-Za-z0-9_-]{1,16}$/;
const TITLE_PATTERN = /^[A-Za-z0-9_.-]{1,24}$/;
const DIGITS_PATTERN = /^[0-9]+$/;
const OWN = Object.prototype.hasOwnProperty;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return Object.create(null);
  }
  const words = trimmed.split(/\s+/);
  const pairs = Object.create(null);
  for (let index = 0; index < words.length; index += 1) {
    const word = words[index];
    const pieces = word.split("=");
    if (pieces.length !== 2) {
      return null;
    }
    const key = pieces[0];
    const value = pieces[1];
    if (key.length === 0 || value.length === 0 || OWN.call(pairs, key)) {
      return null;
    }
    pairs[key] = value;
  }
  return pairs;
}

function toInt(raw, low, high) {
  if (typeof raw !== "string" || raw.length === 0) {
    return null;
  }
  if (!DIGITS_PATTERN.test(raw)) {
    return null;
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function validId(raw) {
  return typeof raw === "string" && ID_PATTERN.test(raw);
}

function validTitle(raw) {
  return typeof raw === "string" && TITLE_PATTERN.test(raw);
}

function hasKeys(pairs, required, allowed) {
  if (pairs === null || pairs === undefined) {
    return false;
  }
  for (let index = 0; index < required.length; index += 1) {
    if (!OWN.call(pairs, required[index])) {
      return false;
    }
  }
  for (const key of Object.keys(pairs)) {
    if (allowed.indexOf(key) === -1) {
      return false;
    }
  }
  return true;
}

function keyCount(pairs) {
  return Object.keys(pairs).length;
}

function groupCount(pairs, excluded) {
  const keys = Object.keys(pairs);
  let count = 0;
  for (let index = 0; index < keys.length; index += 1) {
    if (excluded.indexOf(keys[index]) === -1) {
      count += 1;
    }
  }
  return count;
}

module.exports = {
  tokenize,
  toInt,
  validId,
  validTitle,
  hasKeys,
  keyCount,
  groupCount
};
