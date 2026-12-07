"use strict";

const KINDS = ["FILE", "APP", "PROCESS"];
const VERDICTS = ["CLEAN", "SUSPECT", "MALWARE", "RANSOMWARE"];
const BANDS = ["LOW", "GUARDED", "HIGH", "CRITICAL"];
const ACTIONS = {
  CLEAN: "ALLOW",
  SUSPECT: "REVIEW",
  MALWARE: "QUARANTINE",
  RANSOMWARE: "BLOCK",
};

function invalid(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function normalizeEnum(raw, allowed, code) {
  const value = raw.toUpperCase();
  if (!allowed.includes(value)) throw invalid(code);
  return value;
}

function validId(value) {
  return value.length >= 1 && value.length <= 32
    && Array.from(value).every((ch) => /[A-Za-z0-9_-]/.test(ch));
}

function validName(value) {
  return value.length >= 1 && value.length <= 40
    && Array.from(value).every((ch) => /[A-Za-z0-9._/-]/.test(ch));
}

function riskBand(score) {
  if (score >= 8000) return "CRITICAL";
  if (score >= 5000) return "HIGH";
  if (score >= 2000) return "GUARDED";
  return "LOW";
}

function actionFor(verdict) {
  return ACTIONS[verdict];
}

function isAlert(record) {
  return record.verdict === "MALWARE" || record.verdict === "RANSOMWARE"
    || record.score >= 8000;
}

function buildRecord(id, name, kind, score, verdict) {
  if (!validId(id)) throw invalid("ID");
  if (!validName(name)) throw invalid("NAME");
  if (!KINDS.includes(kind)) throw invalid("KIND");
  if (!Number.isInteger(score) || score < 0 || score > 10000) {
    throw invalid("SCORE");
  }
  if (!VERDICTS.includes(verdict)) throw invalid("VERDICT");
  return { id, name, kind, score, verdict };
}

function cloneRecord(record) {
  return {
    id: record.id,
    name: record.name,
    kind: record.kind,
    score: record.score,
    verdict: record.verdict,
  };
}

module.exports = {
  KINDS, VERDICTS, BANDS, ACTIONS, invalid, normalizeEnum,
  validId, validName, riskBand, actionFor, isAlert, buildRecord, cloneRecord,
};
