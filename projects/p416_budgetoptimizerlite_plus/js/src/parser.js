"use strict";

const MAX_AMOUNT = 100000000000;
const MAX_DAY = 366;
const MAX_ID = 15;
const MAX_CAT = 24;
const INT_RE = /^[+-]?\d+$/;
const ID_RE = /^[A-Za-z0-9_-]{1,15}$/;
const CAT_RE = /^[A-Za-z0-9_]{1,24}$/;

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 1 && parts[0] === "") {
    return [];
  }
  return parts;
}

function parseInt(tok) {
  if (tok === undefined || tok === null || tok === "") {
    return null;
  }
  if (!INT_RE.test(tok)) {
    return null;
  }
  return Number(tok);
}

function validId(text) {
  return typeof text === "string" && ID_RE.test(text) && text.length <= MAX_ID;
}

function validCategory(text) {
  return typeof text === "string" && CAT_RE.test(text) && text.length <= MAX_CAT;
}

function parseKind(tok) {
  if (tok === "inc") {
    return "inc";
  }
  if (tok === "exp") {
    return "exp";
  }
  return null;
}

function parseAmount(tok) {
  const value = parseInt(tok);
  if (value === null || value < 1 || value > MAX_AMOUNT) {
    return null;
  }
  return value;
}

function parseDay(tok) {
  const value = parseInt(tok);
  if (value === null || value < 1 || value > MAX_DAY) {
    return null;
  }
  return value;
}

function parseLimit(tok) {
  const value = parseInt(tok);
  if (value === null || value < 0 || value > MAX_AMOUNT) {
    return null;
  }
  return value;
}

function parseBound(tok) {
  const value = parseInt(tok);
  if (value === null || value < 0 || value > MAX_AMOUNT * 10) {
    return null;
  }
  return value;
}

module.exports = {
  MAX_AMOUNT,
  MAX_DAY,
  tokenize,
  parseInt,
  validId,
  validCategory,
  parseKind,
  parseAmount,
  parseDay,
  parseLimit,
  parseBound,
};
