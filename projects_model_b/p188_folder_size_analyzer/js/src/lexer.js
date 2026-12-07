"use strict";

const MAX_SIZE = 1000000000000;
const MAX_FILES = 1000000000;
const MAX_ID_LEN = 40;
const CAPACITY = 256;
const JOURNAL_CAP = 2048;
const ERR_SYNTAX = "ERR SYNTAX";
const ERR_BAD_ARG = "ERR BAD_ARG";

const ID_RE = /^[A-Za-z0-9_.\/-]+$/;
const KEY_RE = /^[a-z_]+$/;
const DIGIT_RE = /^[0-9]+$/;

function validId(text) {
  if (typeof text !== "string" || text.length === 0 || text.length > MAX_ID_LEN) {
    return false;
  }
  return ID_RE.test(text);
}

function decodeInt(text, maximum) {
  if (typeof text !== "string" || !DIGIT_RE.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isFinite(value) || value > maximum) {
    return null;
  }
  return value;
}

function scanLine(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    return { command: "", args: {}, error: null };
  }
  const command = parts[0];
  const args = {};
  for (let i = 1; i < parts.length; i += 1) {
    const token = parts[i];
    if (token.split("=").length !== 2) {
      return { command, args, error: ERR_SYNTAX };
    }
    const pair = token.split("=");
    const key = pair[0];
    const value = pair[1];
    if (!KEY_RE.test(key) || Object.prototype.hasOwnProperty.call(args, key)) {
      return { command, args, error: ERR_SYNTAX };
    }
    args[key] = value;
  }
  return { command, args, error: null };
}

function requireKeys(args, required, optional = []) {
  const allowed = new Set([...required, ...optional]);
  for (const key of Object.keys(args)) {
    if (!allowed.has(key)) {
      return ERR_SYNTAX;
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) {
      return ERR_SYNTAX;
    }
  }
  return null;
}

module.exports = {
  MAX_SIZE, MAX_FILES, MAX_ID_LEN, CAPACITY, JOURNAL_CAP,
  ERR_SYNTAX, ERR_BAD_ARG, validId, decodeInt, scanLine, requireKeys,
};
