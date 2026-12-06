"use strict";

const ID_RE = /^[A-Za-z0-9_.\-]{1,32}$/;
const TAG_RE = /^[a-z][a-z0-9_]{0,15}$/;
const INT_RE = /^[+-]?\d+$/;

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 1 && parts[0] === "") {
    return [];
  }
  return parts;
}

function parseInteger(token) {
  if (token === undefined || token === null || !INT_RE.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function parseRange(token, low, high) {
  const value = parseInteger(token);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function validId(text) {
  return typeof text === "string" && ID_RE.test(text);
}

function validTag(text) {
  return typeof text === "string" && TAG_RE.test(text);
}

function parseSevConf(sevToken, confToken) {
  const sev = parseInteger(sevToken);
  const conf = parseInteger(confToken);
  if (sev === null || conf === null) {
    return null;
  }
  if (sev < 1 || sev > 5 || conf < 0 || conf > 100) {
    return null;
  }
  return { sev, conf };
}

module.exports = {
  tokenize,
  parseInteger,
  parseRange,
  validId,
  validTag,
  parseSevConf,
};
