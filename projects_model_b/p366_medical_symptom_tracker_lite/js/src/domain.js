/* Domain entities, bounds and invariant predicates. */

const SEV_MIN = 1;
const SEV_MAX = 10;
const DUR_MAX = 1440;
const HIGH_SEV = 8;
const MAX_ENTRIES = 4096;
const MAX_HISTORY = 1000;
const MAX_RANK = 50;
const DEFAULT_RANK = 5;

function makeEntry(sid, patient, symptom, severity, duration) {
  if (severity < SEV_MIN || severity > SEV_MAX) {
    throw new Error("severity out of range");
  }
  if (duration < 0 || duration > DUR_MAX) {
    throw new Error("duration out of range");
  }
  return { sid, patient, symptom, severity, duration, rev: 1 };
}

function restoreEntry(data) {
  return {
    sid: data.sid,
    patient: data.patient,
    symptom: data.symptom,
    severity: data.severity,
    duration: data.duration,
    rev: data.rev,
  };
}

function snapshotEntry(entry) {
  return {
    sid: entry.sid,
    patient: entry.patient,
    symptom: entry.symptom,
    severity: entry.severity,
    duration: entry.duration,
    rev: entry.rev,
  };
}

function renderEntry(entry) {
  return `ITEM ${entry.sid} ${entry.patient} ${entry.symptom} ${entry.severity} ${entry.duration} ${entry.rev}`;
}

function isHighSeverity(severity) {
  return severity >= HIGH_SEV;
}

function statusName(code) {
  if (code === 1) return "BAD_ARG";
  if (code === 2) return "NOT_FOUND";
  if (code === 3) return "EMPTY";
  return "OK";
}

module.exports = {
  SEV_MIN,
  SEV_MAX,
  DUR_MAX,
  HIGH_SEV,
  MAX_ENTRIES,
  MAX_HISTORY,
  MAX_RANK,
  DEFAULT_RANK,
  makeEntry,
  restoreEntry,
  snapshotEntry,
  renderEntry,
  isHighSeverity,
  statusName,
};
