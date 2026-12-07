"use strict";

const METRIC_KEYS = ["cyclomatic", "nesting", "duplication", "loc"];
const RANGE = {
  cyclomatic: [1, 1000],
  nesting: [0, 50],
  duplication: [0, 10000],
  loc: [1, 100000],
};
const RISK_ORDER = ["LOW", "MEDIUM", "HIGH", "CRITICAL"];

function createRecord(ident, metrics, revisions = 0) {
  return {
    ident,
    cyclomatic: metrics.cyclomatic,
    nesting: metrics.nesting,
    duplication: metrics.duplication,
    loc: metrics.loc,
    revisions,
  };
}

function computeScore(record) {
  return 120 * record.cyclomatic + 90 * record.nesting +
    Math.floor(record.duplication / 25) + Math.floor(record.loc / 10);
}

function classifyRisk(record) {
  const score = computeScore(record);
  if (score >= 4000) return "CRITICAL";
  if (score >= 2500) return "HIGH";
  if (score >= 1200) return "MEDIUM";
  return "LOW";
}

function listSuggestions(record) {
  const advice = [];
  if (record.cyclomatic >= 15) advice.push("REDUCE_BRANCHING");
  if (record.nesting >= 5) advice.push("FLATTEN_NESTING");
  if (record.duplication >= 2000) advice.push("EXTRACT_DUPLICATE");
  if (record.loc >= 200) advice.push("SPLIT_FUNCTION");
  return advice.length ? advice : ["NONE"];
}

function reviseRecord(record, updates) {
  const merged = Object.assign({}, record, updates);
  merged.revisions = record.revisions + 1;
  return merged;
}

module.exports = {
  METRIC_KEYS, RANGE, RISK_ORDER,
  createRecord, computeScore, classifyRisk, listSuggestions, reviseRecord,
};
