"use strict";

const { LexError } = require("./lexer");

const ACTIVE = "ACTIVE";
const NEUTRALIZED = "NEUTRALIZED";
const EVADED = "EVADED";
const STATUSES = new Set([ACTIVE, NEUTRALIZED, EVADED]);
const THREAT_MAX = 1000;
const STEALTH_MAX = 1000;
const BOUNTY_MAX = 999999;

function checkInvariants(target) {
  if (target.threat < 0 || target.threat > THREAT_MAX) throw new LexError("RANGE");
  if (target.stealth < 0 || target.stealth > STEALTH_MAX) throw new LexError("RANGE");
  if (target.bounty < 1 || target.bounty > BOUNTY_MAX) throw new LexError("RANGE");
  if (!STATUSES.has(target.status)) throw new LexError("ARG");
}

function makeTarget(id, zone, threat, stealth, bounty, status = ACTIVE) {
  const target = { id, zone, threat, stealth, bounty, status: status.toUpperCase() };
  checkInvariants(target);
  return target;
}

function cloneTarget(target) {
  return { ...target };
}

function applyPatch(target, deltas, status) {
  const patched = {
    ...target,
    threat: target.threat + (deltas.threat || 0),
    stealth: target.stealth + (deltas.stealth || 0),
    bounty: target.bounty + (deltas.bounty || 0),
    status: status === null ? target.status : status,
  };
  checkInvariants(patched);
  return patched;
}

function canonical(target) {
  return `TARGET id=${target.id} zone=${target.zone} threat=${target.threat} stealth=${target.stealth} bounty=${target.bounty} status=${target.status}`;
}

module.exports = {
  ACTIVE, NEUTRALIZED, EVADED, STATUSES, THREAT_MAX, STEALTH_MAX, BOUNTY_MAX,
  checkInvariants, makeTarget, cloneTarget, applyPatch, canonical,
};
