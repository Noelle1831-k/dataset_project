"use strict";

const { makeError } = require("./lexer");
const WEAK = "WEAK";
const FAIR = "FAIR";
const STRONG = "STRONG";
const EXPIRED = "EXPIRED";
const STATUSES = [WEAK, FAIR, STRONG, EXPIRED];
const MAX_LENGTH = 255;
const MAX_AGE = 36500;

function validLabel(text, limit) {
  if (!text || text.length > limit) return false;
  for (const ch of text) {
    const alpha = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    const digit = ch >= "0" && ch <= "9";
    if (!alpha && !digit && ch !== "_" && ch !== "-") return false;
  }
  return true;
}

function strengthScore(length, upper, lower, digits, symbols, age) {
  const parts = [upper, lower, digits, symbols];
  let classes = 0;
  let variety = 0;
  for (const part of parts) {
    if (part > 0) {
      classes += 1;
      if (variety === 0 || part < variety) variety = part;
    }
  }
  variety = Math.min(variety, 10);
  let raw = 180 * Math.min(length, 40) + 500 * classes + 120 * variety;
  raw = Math.min(10000, raw);
  const penalty = Math.max(0, age - 45) * 6;
  return Math.max(0, raw - penalty);
}

function deriveStatus(score, age) {
  if (age > 90) return EXPIRED;
  if (score < 3500) return WEAK;
  if (score < 7000) return FAIR;
  return STRONG;
}

function buildRecord(ident, service, upper, lower, digits, symbols, age, version = 1) {
  if (!validLabel(ident, 32) || !validLabel(service, 24)) {
    throw makeError("ARG");
  }
  const parts = [upper, lower, digits, symbols];
  for (const part of parts) {
    if (part < 0 || part > MAX_LENGTH) throw makeError("RANGE");
  }
  const length = upper + lower + digits + symbols;
  if (length < 1 || length > MAX_LENGTH || age < 0 || age > MAX_AGE) {
    throw makeError("RANGE");
  }
  const score = strengthScore(length, upper, lower, digits, symbols, age);
  return {
    ident,
    service,
    upper,
    lower,
    digits,
    symbols,
    age,
    score,
    status: deriveStatus(score, age),
    version,
    active: true,
  };
}

function cloneRecord(record) {
  return record === null || record === undefined ? null : Object.assign({}, record);
}

function policyOk(record) {
  const length = record.upper + record.lower + record.digits + record.symbols;
  let classes = 0;
  for (const value of [record.upper, record.lower, record.digits, record.symbols]) {
    if (value > 0) classes += 1;
  }
  return record.score >= 6000 && length >= 10 && classes >= 3 && record.age <= 90;
}

module.exports = {
  WEAK, FAIR, STRONG, EXPIRED, STATUSES, MAX_LENGTH, MAX_AGE,
  validLabel, strengthScore, deriveStatus, buildRecord, cloneRecord, policyOk,
};
