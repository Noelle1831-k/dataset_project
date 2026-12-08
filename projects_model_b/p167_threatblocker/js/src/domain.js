"use strict";

const CHANNELS = ["NET", "PROC", "FILE"];
const ACTIVE = "ACTIVE";
const BLOCKED = "BLOCKED";
const QUARANTINED = "QUARANTINED";
const CLEARED = "CLEARED";
const STATUSES = [ACTIVE, BLOCKED, QUARANTINED, CLEARED];
const MODES = [BLOCKED, QUARANTINED, CLEARED];
const AUTO_BLOCK_SCORE = 85;
const BLOCK_FLOOR = 40;
const QUARANTINE_FLOOR = 20;
const SEVERITY_MAX = 100;
const CONFIDENCE_MAX = 10000;
const BYTES_MAX = 1000000000;
const OUTLIER_DELTA = 25;

function scoreOf(entity) {
  return Math.floor((entity.severity * entity.confidence) / 10000);
}

function makeEntity(ident, channel, severity, confidence, nbytes) {
  if (!CHANNELS.includes(channel)) {
    return { entity: null, error: "ERR BAD_ARG" };
  }
  if (severity < 0 || severity > SEVERITY_MAX) {
    return { entity: null, error: "ERR BAD_ARG" };
  }
  if (confidence < 0 || confidence > CONFIDENCE_MAX) {
    return { entity: null, error: "ERR BAD_ARG" };
  }
  if (nbytes < 0 || nbytes > BYTES_MAX) {
    return { entity: null, error: "ERR BAD_ARG" };
  }
  return {
    entity: { ident, channel, severity, confidence, status: ACTIVE, nbytes },
    error: null,
  };
}

function snapshotOf(entity) {
  return [entity.ident, entity.channel, entity.severity,
    entity.confidence, entity.status, entity.nbytes];
}

function fromSnapshot(row) {
  return {
    ident: row[0],
    channel: row[1],
    severity: row[2],
    confidence: row[3],
    status: row[4],
    nbytes: row[5],
  };
}

function targetStatus(mode) {
  if (mode === "BLOCK") {
    return BLOCKED;
  }
  if (mode === "QUARANTINE") {
    return QUARANTINED;
  }
  if (mode === "CLEAR") {
    return CLEARED;
  }
  return null;
}

function policyFloor(status) {
  if (status === BLOCKED) {
    return BLOCK_FLOOR;
  }
  if (status === QUARANTINED) {
    return QUARANTINE_FLOOR;
  }
  return 0;
}

function autoStatus(score, status) {
  if (score >= AUTO_BLOCK_SCORE && (status === ACTIVE || status === QUARANTINED)) {
    return { status: BLOCKED, auto: 1 };
  }
  return { status, auto: 0 };
}

module.exports = {
  CHANNELS, ACTIVE, BLOCKED, QUARANTINED, CLEARED, STATUSES, MODES,
  AUTO_BLOCK_SCORE, BLOCK_FLOOR, QUARANTINE_FLOOR, SEVERITY_MAX,
  CONFIDENCE_MAX, BYTES_MAX, OUTLIER_DELTA,
  scoreOf, makeEntity, snapshotOf, fromSnapshot, targetStatus, policyFloor, autoStatus,
};
