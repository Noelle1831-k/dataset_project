"use strict";

const { LexError, parseInteger, parseId, parseStatus, parseWord } = require("./lexer");

const MIN_SEVERITY = 1;
const MAX_SEVERITY = 5;
const MIN_CONFIDENCE = 0;
const MAX_CONFIDENCE = 10000;
const ALERT_THRESHOLD = 12000;
const STATUSES = Object.freeze(["OPEN", "MITIGATED", "IGNORED"]);

function scoreOf(threat) {
  return threat.severity * 2000 + Math.floor(threat.confidence / 2);
}

function alertsOf(threat) {
  return scoreOf(threat) >= ALERT_THRESHOLD;
}

function makeThreat(ident, category, severity, confidence, source, status) {
  return { ident, category, severity, confidence, source, status };
}

function buildThreat(args) {
  const ident = parseId(args.id);
  const category = parseWord(args.category).toUpperCase();
  const severity = parseInteger(args.severity, MIN_SEVERITY, MAX_SEVERITY);
  const confidence = parseInteger(args.confidence, MIN_CONFIDENCE, MAX_CONFIDENCE);
  const source = parseWord(args.source).toLowerCase();
  const status = parseStatus(args.status === undefined ? "OPEN" : args.status);
  return makeThreat(ident, category, severity, confidence, source, status);
}

function withUpdate(threat, field, value) {
  if (field === "category") {
    return { ...threat, category: parseWord(value).toUpperCase() };
  }
  if (field === "source") {
    return { ...threat, source: parseWord(value).toLowerCase() };
  }
  if (field === "status") {
    return { ...threat, status: parseStatus(value) };
  }
  if (field === "severity") {
    return { ...threat, severity: parseInteger(value, MIN_SEVERITY, MAX_SEVERITY) };
  }
  if (field === "confidence") {
    return { ...threat, confidence: parseInteger(value, MIN_CONFIDENCE, MAX_CONFIDENCE) };
  }
  throw new LexError("VALUE");
}

function canonicalRow(threat) {
  const alert = alertsOf(threat) ? 1 : 0;
  return `id=${threat.ident} category=${threat.category} severity=${threat.severity} confidence=${threat.confidence} source=${threat.source} status=${threat.status} score=${scoreOf(threat)} alert=${alert}`;
}

module.exports = {
  MIN_SEVERITY, MAX_SEVERITY, MIN_CONFIDENCE, MAX_CONFIDENCE, ALERT_THRESHOLD,
  STATUSES, scoreOf, alertsOf, makeThreat, buildThreat, withUpdate, canonicalRow,
};
