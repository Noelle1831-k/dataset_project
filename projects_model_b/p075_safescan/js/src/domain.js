"use strict";

const MAX_RISK = 10000;
const CLEAN_MAX = 3000;
const SUSPECT_MAX = 7000;
const OUTLIER_RISK = 9000;
const MAX_SIZE = 1048576;
const MAX_FILES = 64;
const MAX_JOURNAL = 32;

const STATUS_CLEAN = "CLEAN";
const STATUS_SUSPECT = "SUSPECT";
const STATUS_INFECTED = "INFECTED";
const STATUS_QUARANTINED = "QUARANTINED";

function fingerprint(path, sizeKb) {
  let seed = 0x5afe;
  for (const ch of path) {
    seed = (seed * 131 + ch.charCodeAt(0)) % 0xffffff;
  }
  seed = (seed * 257 + sizeKb) % 0xffffff;
  return seed.toString(16).padStart(6, "0");
}

function baseStatus(risk) {
  if (risk <= CLEAN_MAX) return STATUS_CLEAN;
  if (risk <= SUSPECT_MAX) return STATUS_SUSPECT;
  return STATUS_INFECTED;
}

function makeRecord(rid, path, sizeKb, risk) {
  return {
    id: rid,
    path: path,
    sizeKb: sizeKb,
    risk: risk,
    quarantine: 0,
    digest: fingerprint(path, sizeKb),
  };
}

function statusOf(record) {
  if (record.quarantine) return STATUS_QUARANTINED;
  return baseStatus(record.risk);
}

function drifted(record) {
  return record.digest !== fingerprint(record.path, record.sizeKb);
}

function sealFlag(record) {
  return drifted(record) ? 1 : 0;
}

function cloneRecord(record) {
  return {
    id: record.id,
    path: record.path,
    sizeKb: record.sizeKb,
    risk: record.risk,
    quarantine: record.quarantine,
    digest: record.digest,
  };
}

module.exports = {
  MAX_RISK, CLEAN_MAX, SUSPECT_MAX, OUTLIER_RISK, MAX_SIZE, MAX_FILES, MAX_JOURNAL,
  STATUS_CLEAN, STATUS_SUSPECT, STATUS_INFECTED, STATUS_QUARANTINED,
  fingerprint, baseStatus, makeRecord, statusOf, drifted, sealFlag, cloneRecord,
};
