"use strict";

const ID_RE = /^[A-Za-z0-9_-]{1,16}$/;
const TARGET_RE = /^[A-Za-z0-9._/-]{1,24}$/;
const OPERATORS = [">=", "<=", ">", "<", "="];

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function validId(token) {
  return typeof token === "string" && ID_RE.test(token);
}

function validTarget(token) {
  return typeof token === "string" && TARGET_RE.test(token);
}

function parseBounded(token, low, high) {
  if (typeof token !== "string" || token.length === 0 || token.length > 12) {
    return null;
  }
  if (!/^[0-9]+$/.test(token)) {
    return null;
  }
  const value = parseInt(token, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function splitKv(token) {
  const index = token.indexOf("=");
  if (index <= 0 || index === token.length - 1) {
    return null;
  }
  const key = token.slice(0, index);
  const value = token.slice(index + 1);
  if (key.length === 0 || value.length === 0 || value.indexOf("=") >= 0) {
    return null;
  }
  return [key, value];
}

function splitPredicate(token) {
  let cut = -1;
  let picked = "";
  for (const candidate of OPERATORS) {
    const index = token.indexOf(candidate);
    if (index > 0 && (cut < 0 || index < cut)) {
      cut = index;
      picked = candidate;
    }
  }
  if (cut < 0) {
    return null;
  }
  const field = token.slice(0, cut);
  const value = token.slice(cut + picked.length);
  if (field.length === 0 || value.length === 0) {
    return null;
  }
  return [field, picked, value];
}

module.exports = {
  tokenize,
  validId,
  validTarget,
  parseBounded,
  splitKv,
  splitPredicate,
};
