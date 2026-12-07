"use strict";
const MIN_SEVERITY = 0;
const MAX_SEVERITY = 100;
const DAY_MIN = 1;
const DAY_MAX = 366;
const JOURNAL_MAX = 100;
const LEADERBOARD_MAX = 10;
function createRecord(rid, symptom, severity, day) {
  return { rid, symptom, severity, day, revisions: 1 };
}
function cloneRecord(record) { return { ...record }; }
function verifyRecord(record) {
  return record.rid !== null && record.symptom !== null &&
    record.severity >= MIN_SEVERITY && record.severity <= MAX_SEVERITY &&
    record.day >= DAY_MIN && record.day <= DAY_MAX;
}
function adjustSeverity(record, severity) {
  if (severity === null || severity < MIN_SEVERITY || severity > MAX_SEVERITY) return false;
  record.severity = severity;
  record.revisions += 1;
  return true;
}
module.exports = { MIN_SEVERITY, MAX_SEVERITY, DAY_MIN, DAY_MAX, JOURNAL_MAX,
  LEADERBOARD_MAX, createRecord, cloneRecord, verifyRecord, adjustSeverity };
