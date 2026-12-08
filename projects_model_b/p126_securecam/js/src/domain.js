"use strict";

const STATUS_ONLINE = "ONLINE";
const STATUS_OFFLINE = "OFFLINE";
const STATUS_TAMPERED = "TAMPERED";
const STATUSES = [STATUS_ONLINE, STATUS_OFFLINE, STATUS_TAMPERED];

const KIND_MOTION = "MOTION";
const KIND_NETWORK = "NETWORK";
const KIND_ACCESS = "ACCESS";
const KIND_TAMPER = "TAMPER";
const KIND_WEIGHTS = {
  MOTION: 1,
  NETWORK: 2,
  ACCESS: 3,
  TAMPER: 5,
};
const KINDS = Object.keys(KIND_WEIGHTS);

const STATUS_PENALTY = {
  ONLINE: 0,
  OFFLINE: 40,
  TAMPERED: 120,
};
const MAX_RISK = 1000;
const ALERT_LEVEL = 100;

function buildCamera(cid, zone, priority) {
  return {
    cid,
    zone,
    priority,
    status: STATUS_ONLINE,
    load: 0,
    events: 0,
    alerts: 0,
  };
}

function cameraRisk(camera) {
  let raw = camera.load + STATUS_PENALTY[camera.status];
  raw += (camera.priority - 1) * 3;
  return raw > MAX_RISK ? MAX_RISK : raw;
}

function normalizeStatus(token) {
  const status = token.toUpperCase();
  return STATUSES.includes(status) ? status : null;
}

function normalizeKind(token) {
  const kind = token.toUpperCase();
  return KINDS.includes(kind) ? kind : null;
}

function eventDelta(severity, kind) {
  return severity * KIND_WEIGHTS[kind];
}

function isHighRisk(camera) {
  return cameraRisk(camera) >= ALERT_LEVEL;
}

module.exports = {
  STATUS_ONLINE,
  STATUSES,
  KINDS,
  MAX_RISK,
  ALERT_LEVEL,
  buildCamera,
  cameraRisk,
  normalizeStatus,
  normalizeKind,
  eventDelta,
  isHighRisk,
};
