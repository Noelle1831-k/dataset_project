"use strict";

const lexer = require("./lexer");

const PRIORITY_MIN = 1;
const PRIORITY_MAX = 5;
const DURATION_MAX = 60000;
const JOURNAL_LIMIT = 64;
const PRIORITY_WEIGHTS = { 1: 10000, 2: 8000, 3: 6000, 4: 4000, 5: 2000 };
const STATUS_WORDS = ["PENDING", "PASS", "FAIL", "SKIP", "BLOCK"];
const STATUS_FACTORS = { PENDING: 0, PASS: 100, FAIL: 0, SKIP: 50, BLOCK: 25 };
const FILTER_KEYS = ["suite", "status", "priority", "min_duration", "max_duration"];

function createCase(id, suite, priority, durationMs, status, attempts) {
  return {
    id: id,
    suite: suite,
    priority: priority,
    durationMs: durationMs,
    status: status === undefined ? "PENDING" : status,
    attempts: attempts === undefined ? 0 : attempts
  };
}

function buildCase(id, suite, priorityToken, durationToken) {
  if (!lexer.isName(id) || !lexer.isName(suite)) {
    throw new lexer.LexError("ARG");
  }
  const priority = lexer.decodeInt(priorityToken, PRIORITY_MIN, PRIORITY_MAX);
  const durationMs = lexer.decodeInt(durationToken, 0, DURATION_MAX);
  return createCase(id, suite, priority, durationMs);
}

function restoreCase(record) {
  return createCase(record[0], record[1], record[2], record[3], record[4], record[5]);
}

function caseScore(item) {
  const weight = PRIORITY_WEIGHTS[item.priority];
  const factor = STATUS_FACTORS[item.status];
  return Math.floor(weight * factor / 100);
}

function caseRecord(item) {
  return [item.id, item.suite, item.priority, item.durationMs, item.status, item.attempts];
}

function decodeStatus(token) {
  return lexer.decodeChoice(token, STATUS_WORDS);
}

module.exports = {
  PRIORITY_MIN,
  PRIORITY_MAX,
  DURATION_MAX,
  JOURNAL_LIMIT,
  STATUS_WORDS,
  FILTER_KEYS,
  createCase,
  buildCase,
  restoreCase,
  caseScore,
  caseRecord,
  decodeStatus
};
