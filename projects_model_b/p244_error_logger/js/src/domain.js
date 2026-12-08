"use strict";

const SEVERITIES = ["LOW", "MEDIUM", "HIGH", "CRITICAL"];
const STATUSES = ["OPEN", "RESOLVED"];
const SEV_POINTS = { LOW: 1000, MEDIUM: 2500, HIGH: 4500, CRITICAL: 7000 };
const SCORE_CAP = 10000;

function validSeverity(value) {
  return SEVERITIES.includes(value);
}

function validStatus(value) {
  return STATUSES.includes(value);
}

function safeScore(value) {
  if (value < 0) return 0;
  return value <= SCORE_CAP ? value : SCORE_CAP;
}

function riskBand(score) {
  if (score >= 7000) return "SEVERE";
  if (score >= 4500) return "ELEVATED";
  return "NORMAL";
}

function riskScore(record, tick) {
  let age = tick - record.created;
  if (age < 0) age = 0;
  const occurrencePoints = Math.min(record.occurrences, 50) * 50;
  const agePoints = Math.min(age, 100) * 10;
  return safeScore(SEV_POINTS[record.severity] + occurrencePoints + agePoints);
}

function makeRecord(errorId, project, module, severity, occurrences, message, tick) {
  return {
    id: errorId, project, module, severity, status: "OPEN", occurrences,
    msg: message, created: tick, updated: tick,
  };
}

function recordToData(record) {
  return {
    id: record.id, project: record.project, module: record.module,
    severity: record.severity, status: record.status, occurrences: record.occurrences,
    msg: record.msg, created: record.created, updated: record.updated,
  };
}

function recordFromData(data) {
  return {
    id: String(data.id), project: String(data.project), module: String(data.module),
    severity: String(data.severity), status: String(data.status),
    occurrences: Number(data.occurrences), msg: String(data.msg),
    created: Number(data.created), updated: Number(data.updated),
  };
}

module.exports = {
  STATUSES, SEVERITIES, makeRecord, recordFromData, recordToData, riskBand,
  riskScore, safeScore, validSeverity, validStatus,
};
