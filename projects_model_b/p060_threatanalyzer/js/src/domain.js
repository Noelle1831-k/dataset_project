"use strict";
const { fail, parseId, parseInteger } = require("./lexer");

const SOURCES = ["net", "log", "user", "host"];
const CATEGORIES = ["malware", "phish", "intrusion", "anomaly", "exfil"];
const STATUSES = ["open", "triage", "closed"];
const ALERT_RISK = 900;

function enumValue(value, allowed) {
  if (!allowed.includes(value)) fail("value");
  return value;
}

function risk(threat) {
  return threat.severity * 100 + threat.confidence;
}

function makeThreat(fields) {
  for (const key of ["id", "severity", "confidence", "source", "category"]) {
    if (fields[key] === undefined) fail("arg");
  }
  return {
    id: parseId(fields.id),
    severity: parseInteger(fields.severity, 1, 10),
    confidence: parseInteger(fields.confidence, 0, 100),
    source: enumValue(fields.source, SOURCES),
    category: enumValue(fields.category, CATEGORIES),
    status: enumValue(fields.status === undefined ? "open" : fields.status, STATUSES)
  };
}

function cloneThreat(threat) {
  return { ...threat };
}

function applyField(threat, key, value) {
  if (key === "severity") threat.severity = parseInteger(value, 1, 10);
  else if (key === "confidence") threat.confidence = parseInteger(value, 0, 100);
  else if (key === "status") threat.status = enumValue(value, STATUSES);
  else if (key === "source") threat.source = enumValue(value, SOURCES);
  else if (key === "category") threat.category = enumValue(value, CATEGORIES);
  else fail("syntax");
}

function sameThreat(left, right) {
  return ["id", "severity", "confidence", "source", "category", "status"]
    .every((key) => left[key] === right[key]);
}

module.exports = { ALERT_RISK, SOURCES, CATEGORIES, STATUSES, risk, makeThreat, cloneThreat, applyField, sameThreat };
