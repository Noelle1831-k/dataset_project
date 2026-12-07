"use strict";

const COMMON_SECRETS = new Set([
  "password", "123456", "qwerty", "admin",
  "letmein", "welcome", "secret", "abc123",
]);
const GRADES = ["STRONG", "GOOD", "FAIR", "WEAK", "CRITICAL"];

function gradeFor(score) {
  if (score >= 7500) {
    return "STRONG";
  }
  if (score >= 5500) {
    return "GOOD";
  }
  if (score >= 3500) {
    return "FAIR";
  }
  if (score >= 1500) {
    return "WEAK";
  }
  return "CRITICAL";
}

function isGradeValid(value) {
  return GRADES.includes(value);
}

function analyzeSecret(secret) {
  const chars = Array.from(secret);
  const lower = chars.filter((ch) => ch >= "a" && ch <= "z").length;
  const upper = chars.filter((ch) => ch >= "A" && ch <= "Z").length;
  const digit = chars.filter((ch) => ch >= "0" && ch <= "9").length;
  const symbol = chars.length - lower - upper - digit;
  const classes = [lower, upper, digit, symbol].filter((count) => count > 0).length;
  const unique = new Set(chars).size;
  const length = chars.length;
  const repeatCount = length - unique;
  const common = COMMON_SECRETS.has(secret.toLowerCase()) ? 1 : 0;
  const repeatPenalty = Math.min(repeatCount * 35, 1200);
  const shortPenalty = length < 8 ? (8 - length) * 150 : 0;
  const bonus = classes === 4 && length >= 12 ? 500 : 0;
  const rawScore = Math.min(length, 32) * 120
    + classes * 420
    + Math.min(unique, 24) * 80
    + bonus
    - repeatPenalty
    - shortPenalty
    - common * 2000;
  const strength = Math.max(0, Math.min(10000, rawScore));
  return {
    length,
    classes,
    unique,
    repeats: repeatCount,
    common,
    strength,
    grade: gradeFor(strength),
  };
}

function makeEntry(ident, vault, service, secret, version = 1) {
  const analysis = analyzeSecret(secret);
  return {
    ident,
    vault,
    service,
    secret,
    strength: analysis.strength,
    grade: analysis.grade,
    version,
  };
}

function copyEntry(entry) {
  return {
    ident: entry.ident,
    vault: entry.vault,
    service: entry.service,
    secret: entry.secret,
    strength: entry.strength,
    grade: entry.grade,
    version: entry.version,
  };
}

module.exports = {
  GRADES,
  gradeFor,
  isGradeValid,
  analyzeSecret,
  makeEntry,
  copyEntry,
};
