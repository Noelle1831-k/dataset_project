"use strict";

// Backup job entities, schedule constants and invariant guards.
const FREQ_PERIOD = { daily: 1, weekly: 7, monthly: 30 };
const FREQ_WEIGHT = { daily: 30, weekly: 20, monthly: 10 };
const STATUSES = ["READY", "DEGRADED", "SUSPENDED"];
const MAX_SIZE = 1000000;
const MAX_PRIORITY = 100;
const MAX_BYTES = 1000000000;
const SUSTAIN_LIMIT = 3;

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function hasFrequency(value) {
  return Object.prototype.hasOwnProperty.call(FREQ_PERIOD, value);
}

function checkFrequency(value) {
  if (!hasFrequency(value)) throw new DomainError("BAD_FREQ");
  return value;
}

function checkPriority(value) {
  if (value < 0 || value > MAX_PRIORITY) throw new DomainError("BAD_PRIORITY");
  return value;
}

function checkSize(value) {
  if (value < 0 || value > MAX_SIZE) throw new DomainError("BAD_SIZE");
  return value;
}

function computeScore(job) {
  const weight = FREQ_WEIGHT[job.freq];
  return Math.trunc((job.size * weight) / 10) + job.priority * 100;
}

function makeJob(id, src, dest, freq, size, priority) {
  return {
    id: id,
    src: src,
    dest: dest,
    freq: checkFrequency(freq),
    size: checkSize(size),
    priority: checkPriority(priority),
    status: "READY",
    runs: 0,
    failures: 0,
    bytes: 0,
    last: "none",
  };
}

function cloneJob(job) {
  return Object.assign({}, job);
}

function settleSuccess(job) {
  job.failures = 0;
  job.status = "READY";
  return job;
}

function bumpFailure(job) {
  job.failures += 1;
  job.status = job.failures >= SUSTAIN_LIMIT ? "SUSPENDED" : "DEGRADED";
  return job;
}

function periodDays(freq) {
  return FREQ_PERIOD[checkFrequency(freq)];
}

module.exports = {
  FREQ_PERIOD,
  FREQ_WEIGHT,
  STATUSES,
  MAX_SIZE,
  MAX_PRIORITY,
  MAX_BYTES,
  SUSTAIN_LIMIT,
  DomainError,
  checkFrequency,
  checkPriority,
  checkSize,
  computeScore,
  makeJob,
  cloneJob,
  settleSuccess,
  bumpFailure,
  periodDays,
};
