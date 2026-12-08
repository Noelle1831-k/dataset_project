"use strict";

const ACTIVE = "ACTIVE";
const QUARANTINED = "QUARANTINED";
const MAX_RISK = 10000;
const AUTO_QUARANTINE = 8500;
const ALERT_RISK = 9000;
const RELEASE_LIMIT = 7000;
const HIGH_RISK = 8000;

function createThreat(ident, zone, risk) {
  return {
    id: ident,
    zone,
    risk,
    threats: 0,
    scans: 0,
    quarantined: false,
  };
}

function cloneThreat(item) {
  return {
    id: item.id,
    zone: item.zone,
    risk: item.risk,
    threats: item.threats,
    scans: item.scans,
    quarantined: item.quarantined,
  };
}

function statusOf(item) {
  return item.quarantined ? QUARANTINED : ACTIVE;
}

function stateValid(item) {
  return item.risk >= 0 && item.risk <= MAX_RISK &&
    item.threats >= 0 && item.scans >= 0 &&
    (item.quarantined === true || item.quarantined === false);
}

function shouldQuarantine(risk) {
  return risk >= AUTO_QUARANTINE;
}

function isAlert(risk) {
  return risk >= ALERT_RISK;
}

module.exports = {
  ACTIVE, QUARANTINED, MAX_RISK, AUTO_QUARANTINE, ALERT_RISK,
  RELEASE_LIMIT, HIGH_RISK, createThreat, cloneThreat, statusOf,
  stateValid, shouldQuarantine, isAlert,
};
