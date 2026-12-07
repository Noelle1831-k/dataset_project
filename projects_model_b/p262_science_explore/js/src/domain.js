"use strict";

// Domain entities, vocabularies and invariant checks for lab sessions.

const DOMAINS = ["physics", "chemistry", "biology"];
const INSTRUMENTS = ["microscope", "calorimeter", "telescope", "reactor", "sequencer"];
const INSTRUMENT_POLICY = {
  physics: ["telescope", "calorimeter"],
  chemistry: ["calorimeter", "reactor"],
  biology: ["microscope", "sequencer"],
};
const CALIBRATION_LOW = 0;
const CALIBRATION_HIGH = 10000;
const TRIAL_LOW = -1000;
const TRIAL_HIGH = 1000;
const MAX_TRIALS = 12;
const DENSITY_BONUS = 1600;
const CLASS_ELITE = "elite";
const CLASS_NOMINAL = "nominal";
const CLASS_SPARSE = "sparse";

class DomainError extends Error {
  constructor(code, detail) {
    super(code);
    this.code = code;
    this.detail = detail || "";
  }
}

function createSession(sid, domain, instrument, calibration) {
  return { sid, domain, instrument, calibration, trials: [] };
}

function cloneSession(session) {
  return {
    sid: session.sid,
    domain: session.domain,
    instrument: session.instrument,
    calibration: session.calibration,
    trials: session.trials.slice(),
  };
}

function sortedTrials(session) {
  return session.trials.slice().sort((left, right) => left - right);
}

function medianOf(session) {
  if (session.trials.length === 0) {
    return 0;
  }
  const ordered = sortedTrials(session);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function spreadOf(session) {
  if (session.trials.length < 2) {
    return 0;
  }
  const ordered = sortedTrials(session);
  return ordered[ordered.length - 1] - ordered[0];
}

function outliersOf(session) {
  if (session.trials.length === 0) {
    return 0;
  }
  const middle = medianOf(session);
  const window = spreadOf(session);
  let total = 0;
  for (let index = 0; index < session.trials.length; index += 1) {
    let delta = session.trials[index] - middle;
    if (delta < 0) {
      delta = -delta;
    }
    if (delta * 2 > window && delta > 40) {
      total += 1;
    }
  }
  return total;
}

function densityBonus(trialCount) {
  return trialCount >= MAX_TRIALS ? DENSITY_BONUS : 0;
}

function buildSession(sid, domain, instrument, calibration) {
  if (!DOMAINS.includes(domain)) {
    throw new DomainError("BAD_DOMAIN", domain);
  }
  if (!INSTRUMENTS.includes(instrument)) {
    throw new DomainError("BAD_INSTRUMENT", instrument);
  }
  if (!INSTRUMENT_POLICY[domain].includes(instrument)) {
    throw new DomainError("POLICY_INSTRUMENT", domain + "/" + instrument);
  }
  if (calibration < CALIBRATION_LOW || calibration > CALIBRATION_HIGH) {
    throw new DomainError("RANGE", "calibration");
  }
  return createSession(sid, domain, instrument, calibration);
}

function checkTrial(value, count) {
  if (value < TRIAL_LOW || value > TRIAL_HIGH) {
    throw new DomainError("RANGE", "trial");
  }
  if (count >= MAX_TRIALS) {
    throw new DomainError("CAPACITY", "trials");
  }
  return value;
}

module.exports = {
  DOMAINS,
  INSTRUMENTS,
  INSTRUMENT_POLICY,
  CALIBRATION_LOW,
  CALIBRATION_HIGH,
  TRIAL_LOW,
  TRIAL_HIGH,
  MAX_TRIALS,
  DENSITY_BONUS,
  CLASS_ELITE,
  CLASS_NOMINAL,
  CLASS_SPARSE,
  DomainError,
  createSession,
  cloneSession,
  medianOf,
  spreadOf,
  outliersOf,
  densityBonus,
  buildSession,
  checkTrial,
};
