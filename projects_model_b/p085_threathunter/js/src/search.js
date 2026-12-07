"use strict";

const {
  InputError, bounded, decodeInt, decodeText, ensureKnown, parseArgs,
} = require("./lexer");
const { compareIds, riskScore, validateStatus } = require("./domain");

const FILTER_KEYS = new Set([
  "severity_min", "severity_max", "confidence_min", "confidence_max",
  "status", "source", "host", "sort", "limit",
]);
const SORTS = [
  "id_asc", "id_desc", "risk_asc", "risk_desc", "confidence_asc",
  "confidence_desc", "severity_asc", "severity_desc",
];
const LEADERBOARD_KEYS = new Set(["top"]);

function parseFilter(tokens) {
  const args = parseArgs(tokens);
  ensureKnown(args, FILTER_KEYS);
  const spec = {
    severityMin: args.severity_min === undefined
      ? undefined : bounded(decodeInt(args.severity_min), 1, 5),
    severityMax: args.severity_max === undefined
      ? undefined : bounded(decodeInt(args.severity_max), 1, 5),
    confidenceMin: args.confidence_min === undefined
      ? undefined : bounded(decodeInt(args.confidence_min), 0, 100),
    confidenceMax: args.confidence_max === undefined
      ? undefined : bounded(decodeInt(args.confidence_max), 0, 100),
    status: args.status === undefined ? undefined : validateStatus(args.status),
    source: args.source === undefined ? undefined : decodeText(args.source),
    host: args.host === undefined ? undefined : decodeText(args.host),
    sort: args.sort === undefined ? "id_asc" : args.sort,
    limit: bounded(decodeInt(args.limit === undefined ? "100" : args.limit), 0, 1000),
  };
  if (!SORTS.includes(spec.sort)) {
    throw new InputError("BAD_ARG");
  }
  return spec;
}

function matches(record, spec) {
  if (spec.severityMin !== undefined && record.severity < spec.severityMin) return false;
  if (spec.severityMax !== undefined && record.severity > spec.severityMax) return false;
  if (spec.confidenceMin !== undefined && record.confidence < spec.confidenceMin) return false;
  if (spec.confidenceMax !== undefined && record.confidence > spec.confidenceMax) return false;
  for (const field of ["status", "source", "host"]) {
    if (spec[field] !== undefined && record[field] !== spec[field]) return false;
  }
  return true;
}

function compareNumbers(left, right) {
  return left < right ? -1 : left > right ? 1 : 0;
}

function ordered(records, mode) {
  const copy = records.slice();
  copy.sort((left, right) => {
    if (mode === "id_asc") return compareIds(left.id, right.id);
    if (mode === "id_desc") return -compareIds(left.id, right.id);
    let primary = 0;
    if (mode === "risk_asc") primary = compareNumbers(riskScore(left), riskScore(right));
    if (mode === "risk_desc") primary = -compareNumbers(riskScore(left), riskScore(right));
    if (mode === "confidence_asc") primary = compareNumbers(left.confidence, right.confidence);
    if (mode === "confidence_desc") primary = -compareNumbers(left.confidence, right.confidence);
    if (mode === "severity_asc") primary = compareNumbers(left.severity, right.severity);
    if (mode === "severity_desc") primary = -compareNumbers(left.severity, right.severity);
    return primary === 0 ? compareIds(left.id, right.id) : primary;
  });
  return copy;
}

function filterRecords(records, spec) {
  const selected = records.filter((record) => matches(record, spec));
  return ordered(selected, spec.sort).slice(0, spec.limit);
}

function parseLeaderboard(tokens) {
  const args = parseArgs(tokens);
  ensureKnown(args, LEADERBOARD_KEYS);
  const raw = args.top === undefined ? "3" : args.top;
  return bounded(decodeInt(raw), 1, 20);
}

function rankRecords(records, top) {
  return ordered(records, "risk_desc").slice(0, top);
}

module.exports = {
  parseFilter, filterRecords, parseLeaderboard, rankRecords, matches, ordered,
};
