"use strict";

const { isIdent, validatePath } = require("./lexer");

const MAX_LINES = 10000000;
const STATUS = Object.freeze({ PASS: "PASS", WARN: "WARN", GAP: "GAP" });
const STATUS_VALUES = Object.freeze(["PASS", "WARN", "GAP"]);

function fail(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function coverageBps(total, covered) {
  return Math.floor((covered * 10000) / total);
}

function statusFor(bps, threshold) {
  if (bps >= threshold) {
    return STATUS.PASS;
  }
  if (bps >= threshold - 1000) {
    return STATUS.WARN;
  }
  return STATUS.GAP;
}

function buildUnit(uid, path, total, covered, threshold) {
  if (!isIdent(uid)) {
    throw fail("BAD_ID");
  }
  try {
    validatePath(path);
  } catch (error) {
    throw fail("SYNTAX");
  }
  if (!Number.isInteger(total) || total < 1 || total > MAX_LINES) {
    throw fail("RANGE");
  }
  if (!Number.isInteger(covered) || covered < 0 || covered > total) {
    throw fail("RANGE");
  }
  if (!Number.isInteger(threshold) || threshold < 0 || threshold > 10000) {
    throw fail("RANGE");
  }
  const bps = coverageBps(total, covered);
  return {
    id: uid,
    path,
    total,
    covered,
    threshold,
    bps,
    status: statusFor(bps, threshold),
  };
}

function unitLine(unit) {
  return (
    `UNIT id=${unit.id} path=${unit.path} total=${unit.total} ` +
    `covered=${unit.covered} bps=${unit.bps} threshold=${unit.threshold} ` +
    `status=${unit.status}`
  );
}

function compareIds(left, right) {
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

module.exports = {
  MAX_LINES,
  STATUS,
  STATUS_VALUES,
  coverageBps,
  statusFor,
  buildUnit,
  unitLine,
  compareIds,
};
