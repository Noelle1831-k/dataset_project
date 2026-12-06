"use strict";

const MAX_TOKEN_LEN = 24;
const TOKEN_RE = /^[A-Za-z0-9_-]+$/;
const INT_RE = /^-?[0-9]+$/;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function validToken(tok) {
  if (tok === undefined || tok === null) {
    return false;
  }
  if (tok.length < 1 || tok.length > MAX_TOKEN_LEN) {
    return false;
  }
  return TOKEN_RE.test(tok);
}

function readInt(tok) {
  if (tok === undefined || tok === null || tok.length === 0) {
    return null;
  }
  if (!INT_RE.test(tok)) {
    return null;
  }
  const value = parseInt(tok, 10);
  if (!Number.isFinite(value)) {
    return null;
  }
  return value;
}

function checkInt(tok, low, high) {
  const value = readInt(tok);
  if (value === null) {
    return { err: "BAD_NUM", value: 0 };
  }
  if (value < low || value > high) {
    return { err: "RANGE", value: 0 };
  }
  return { err: null, value: value };
}

function checkMode(tok) {
  if (tok === "PICKUP") {
    return "PICKUP";
  }
  if (tok === "DELIVERY") {
    return "DELIVERY";
  }
  return null;
}

function arity(tokens, low, high) {
  const size = tokens.length;
  if (size < low) {
    return false;
  }
  if (high >= 0 && size > high) {
    return false;
  }
  return true;
}

module.exports = { tokenize, validToken, readInt, checkInt, checkMode, arity };
