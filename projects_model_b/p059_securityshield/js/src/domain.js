"use strict";

const { CommandError } = require("./lexer");

const KINDS = ["camera", "sensor", "gateway", "hub", "thermostat"];
const STATUSES = ["active", "quarantined", "offline"];
const SORTS = ["id", "score", "risk"];
const ORDERS = ["asc", "desc"];
const MAX_SCORE = 1000;
const QUARANTINE_RISK = 60;
const ID_PATTERN = /^[a-z0-9_-]{1,16}$/;

function validateId(token) {
  if (!ID_PATTERN.test(token)) {
    throw new CommandError("BAD_ID");
  }
  return token;
}

function validateKind(token) {
  if (!KINDS.includes(token)) {
    throw new CommandError("BAD_KIND");
  }
  return token;
}

function validateStatus(token) {
  if (!STATUSES.includes(token)) {
    throw new CommandError("BAD_STATUS");
  }
  return token;
}

function validateScore(token) {
  if (!/^[0-9]+$/.test(token) || (token.length > 1 && token[0] === "0")) {
    throw new CommandError("BAD_SCORE");
  }
  const score = Number(token);
  if (!Number.isSafeInteger(score) || score > MAX_SCORE) {
    throw new CommandError("BAD_SCORE");
  }
  return score;
}

function buildDevice(id, kind, score) {
  return { id, kind, score, status: "active", risk: 0, scans: 0 };
}

function snapshotDevice(device) {
  return {
    id: device.id, kind: device.kind, score: device.score,
    status: device.status, risk: device.risk, scans: device.scans,
  };
}

function restoreDevice(snapshot) {
  return snapshotDevice(snapshot);
}

module.exports = {
  KINDS, STATUSES, SORTS, ORDERS, MAX_SCORE, QUARANTINE_RISK,
  validateId, validateKind, validateStatus, validateScore,
  buildDevice, snapshotDevice, restoreDevice,
};
