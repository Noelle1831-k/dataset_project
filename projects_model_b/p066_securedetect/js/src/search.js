"use strict";

const { LexError, checkArgs, parseInteger, parseStatus, parseWord } = require("./lexer");
const { scoreOf, alertsOf } = require("./domain");

const FILTER_KEYS = ["field", "value", "min_score", "max_score", "status", "category", "severity"];
const PAIR_FIELDS = ["category", "status", "severity", "source", "alert"];

function parsePair(field, value) {
  if (field === "category") {
    return parseWord(value).toUpperCase();
  }
  if (field === "status") {
    return parseStatus(value);
  }
  if (field === "severity") {
    return parseInteger(value, 1, 5);
  }
  if (field === "source") {
    return parseWord(value).toLowerCase();
  }
  if (field === "alert") {
    return parseInteger(value, 0, 1);
  }
  throw new LexError("VALUE");
}

function matches(threat, predicates) {
  for (const [field, expected] of predicates) {
    if (field === "category" && threat.category !== expected) {
      return false;
    }
    if (field === "status" && threat.status !== expected) {
      return false;
    }
    if (field === "severity" && threat.severity !== expected) {
      return false;
    }
    if (field === "source" && threat.source !== expected) {
      return false;
    }
    if (field === "alert" && (alertsOf(threat) ? 1 : 0) !== expected) {
      return false;
    }
    if (field === "min_score" && scoreOf(threat) < expected) {
      return false;
    }
    if (field === "max_score" && scoreOf(threat) > expected) {
      return false;
    }
  }
  return true;
}

function applyFilter(registry, args) {
  checkArgs(args, FILTER_KEYS, []);
  const hasField = Object.prototype.hasOwnProperty.call(args, "field");
  const hasValue = Object.prototype.hasOwnProperty.call(args, "value");
  if (hasField !== hasValue) {
    throw new LexError("ARG_MISSING");
  }
  const predicates = [];
  if (hasField) {
    const field = args.field.toLowerCase();
    if (!PAIR_FIELDS.includes(field)) {
      throw new LexError("VALUE");
    }
    for (const explicit of ["category", "status", "severity"]) {
      if (field === explicit && Object.prototype.hasOwnProperty.call(args, explicit)) {
        throw new LexError("FILTER_CONFLICT");
      }
    }
    predicates.push([field, parsePair(field, args.value)]);
  }
  if (Object.prototype.hasOwnProperty.call(args, "category")) {
    predicates.push(["category", parseWord(args.category).toUpperCase()]);
  }
  if (Object.prototype.hasOwnProperty.call(args, "status")) {
    predicates.push(["status", parseStatus(args.status)]);
  }
  if (Object.prototype.hasOwnProperty.call(args, "severity")) {
    predicates.push(["severity", parseInteger(args.severity, 1, 5)]);
  }
  if (Object.prototype.hasOwnProperty.call(args, "min_score")) {
    predicates.push(["min_score", parseInteger(args.min_score, 0, 20000)]);
  }
  if (Object.prototype.hasOwnProperty.call(args, "max_score")) {
    predicates.push(["max_score", parseInteger(args.max_score, 0, 20000)]);
  }
  let low = 0;
  let high = 20000;
  for (const [field, value] of predicates) {
    if (field === "min_score") {
      low = value;
    }
    if (field === "max_score") {
      high = value;
    }
  }
  if (low > high) {
    throw new LexError("RANGE");
  }
  return registry.ordered().filter((threat) => matches(threat, predicates));
}

function leaderboard(registry, args) {
  checkArgs(args, ["n", "status", "category"], ["n"]);
  const limit = parseInteger(args.n, 1, 100);
  const predicates = [];
  if (Object.prototype.hasOwnProperty.call(args, "status")) {
    predicates.push(["status", parseStatus(args.status)]);
  }
  if (Object.prototype.hasOwnProperty.call(args, "category")) {
    predicates.push(["category", parseWord(args.category).toUpperCase()]);
  }
  const candidates = registry.ordered().filter((threat) => matches(threat, predicates));
  candidates.sort((left, right) => {
    const difference = scoreOf(right) - scoreOf(left);
    if (difference !== 0) {
      return difference;
    }
    if (left.ident < right.ident) {
      return -1;
    }
    if (left.ident > right.ident) {
      return 1;
    }
    return 0;
  });
  return { ranked: candidates.slice(0, limit), limit };
}

module.exports = { applyFilter, leaderboard };
