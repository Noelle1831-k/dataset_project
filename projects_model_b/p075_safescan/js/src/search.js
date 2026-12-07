"use strict";

const {
  MAX_RISK, MAX_SIZE,
  STATUS_CLEAN, STATUS_SUSPECT, STATUS_INFECTED, STATUS_QUARANTINED, statusOf,
} = require("./domain");
const { parseUint } = require("./lexer");

const STATUSES = [STATUS_CLEAN, STATUS_SUSPECT, STATUS_INFECTED, STATUS_QUARANTINED];
const FILTER_MODES = ["status", "minrisk", "maxrisk", "minsize", "path"];

function compareRank(left, right) {
  if (left.risk !== right.risk) return right.risk - left.risk;
  if (left.sizeKb !== right.sizeKb) return right.sizeKb - left.sizeKb;
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function orderRecords(records) {
  return records.slice().sort(compareRank);
}

function matches(record, mode, needle) {
  if (mode === "status") return statusOf(record) === needle;
  if (mode === "minrisk") return record.risk >= needle;
  if (mode === "maxrisk") return record.risk <= needle;
  if (mode === "minsize") return record.sizeKb >= needle;
  return record.path.indexOf(needle) >= 0;
}

function decodeFilter(mode, token) {
  if (mode === "status") {
    return STATUSES.indexOf(token) >= 0 ? token : null;
  }
  if (mode === "minrisk" || mode === "maxrisk") {
    return parseUint(token, 0, MAX_RISK);
  }
  if (mode === "minsize") {
    return parseUint(token, 1, MAX_SIZE);
  }
  if (token === undefined || token === null || token === "" || token.length > 48) {
    return null;
  }
  return token;
}

function filterLines(records, mode, needle) {
  const hits = orderRecords(records).filter((record) => matches(record, mode, needle));
  return hits.map((record) => [
    record.id, statusOf(record), record.risk, record.sizeKb, record.path,
  ].join(" "));
}

function leaderboardLines(records, k) {
  return orderRecords(records).slice(0, k).map((record, index) =>
    [index + 1, record.id, record.risk, statusOf(record)].join(" "));
}

module.exports = { STATUSES, FILTER_MODES, compareRank, orderRecords, matches, decodeFilter, filterLines, leaderboardLines };
