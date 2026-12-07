"use strict";

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

const COMMANDS = new Set(["REGISTER", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "LEADERBOARD", "REPORT", "EXIT", "QUIT"]);
const ID_RE = /^[A-Za-z][A-Za-z0-9_-]{0,11}$/;
const ZONE_RE = /^[a-z][a-z0-9_-]{0,11}$/;
const KEY_RE = /^[a-z][a-z0-9_]*$/;
const UINT_RE = /^[0-9]+$/;
const SINT_RE = /^[+-][0-9]+$/;

function reject(code) {
  throw new LexError(code);
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/).filter(Boolean);
  if (parts.length === 0) return ["EMPTY", {}];
  const cmd = parts[0].toUpperCase();
  if (!COMMANDS.has(cmd)) reject("CMD");
  const tokens = {};
  for (const part of parts.slice(1)) {
    const eq = part.indexOf("=");
    if (eq <= 0) reject("SYNTAX");
    const key = part.slice(0, eq);
    const value = part.slice(eq + 1);
    if (!KEY_RE.test(key) || value.length === 0) reject("SYNTAX");
    if (Object.prototype.hasOwnProperty.call(tokens, key)) reject("SYNTAX");
    tokens[key] = value;
  }
  return [cmd, tokens];
}

function parseUint(text, low, high) {
  if (!UINT_RE.test(text) || (text.length > 1 && text[0] === "0")) reject("TYPE");
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) reject("RANGE");
  return value;
}

function parseSigned(text, low, high) {
  if (!SINT_RE.test(text)) reject("TYPE");
  const digits = text.slice(1);
  if (digits.length > 1 && digits[0] === "0") reject("TYPE");
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) reject("RANGE");
  return value;
}

function parseId(text) {
  if (!ID_RE.test(text)) reject("TYPE");
  return text;
}

function parseZone(text) {
  if (!ZONE_RE.test(text)) reject("TYPE");
  return text;
}

function parseChoice(text, choices) {
  const upper = text.toUpperCase();
  if (!choices.has(upper)) reject("ARG");
  return upper;
}

function validateKeys(tokens, required, allowed) {
  for (const key of Object.keys(tokens)) {
    if (!allowed.has(key)) reject("KEY");
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(tokens, key)) reject("ARG");
  }
}

module.exports = { LexError, tokenize, parseUint, parseSigned, parseId, parseZone, parseChoice, validateKeys };
