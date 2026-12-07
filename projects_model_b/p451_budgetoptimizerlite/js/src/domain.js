"use strict";

const MODES = ["ALL", "OK", "NEAR", "OVER"];
const STATUS_OK = "OK";
const STATUS_NEAR = "NEAR";
const STATUS_OVER = "OVER";
const NEAR_BPS = 9000;
const FULL_BPS = 10000;
const MIN_LIMIT = 1;
const MAX_LIMIT = 100000000;

function createEnvelope(ident, limit, spent) {
  const used = spent === undefined ? 0 : spent;
  return { ident, limit, spent: used };
}

function utilBps(env) {
  if (env.limit <= 0) {
    return 0;
  }
  const numerator = env.spent * FULL_BPS;
  const remainder = numerator % env.limit;
  return (numerator - remainder) / env.limit;
}

function statusOf(env) {
  if (env.spent > env.limit) {
    return STATUS_OVER;
  }
  if (utilBps(env) >= NEAR_BPS) {
    return STATUS_NEAR;
  }
  return STATUS_OK;
}

function remainingOf(env) {
  return env.limit - env.spent;
}

function matchesMode(env, mode) {
  if (mode === "ALL") {
    return true;
  }
  return statusOf(env) === mode;
}

function isMode(token) {
  return MODES.indexOf(token) >= 0;
}

function snapshotOf(envelopes, alerts) {
  const entries = envelopes.map((env) => [env.ident, env.limit, env.spent]);
  return { entries, alerts };
}

function restoreSnapshot(snap) {
  const envelopes = snap.entries.map((row) => createEnvelope(row[0], row[1], row[2]));
  return { envelopes, alerts: snap.alerts };
}

module.exports = {
  MODES,
  STATUS_OK,
  STATUS_NEAR,
  STATUS_OVER,
  NEAR_BPS,
  FULL_BPS,
  MIN_LIMIT,
  MAX_LIMIT,
  createEnvelope,
  utilBps,
  statusOf,
  remainingOf,
  matchesMode,
  isMode,
  snapshotOf,
  restoreSnapshot,
};
