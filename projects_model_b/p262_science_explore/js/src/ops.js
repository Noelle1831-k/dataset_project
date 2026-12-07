"use strict";

// Stateful lab operations, policy enforcement and alert trailers.

const {
  DomainError,
  buildSession,
  checkTrial,
  medianOf,
  TRIAL_LOW,
  TRIAL_HIGH,
} = require("./domain");
const { ALERT_THRESHOLD, alertClass, scoreSession } = require("./metrics");

function createEngine(registry, journal) {
  function commit(action, sid, mutate) {
    const state = registry.snapshot();
    journal.record(action, sid, state);
    mutate();
  }

  function register(sid, domain, instrument, calibration) {
    const session = buildSession(sid, domain, instrument, calibration);
    if (registry.get(sid) !== undefined) {
      throw new DomainError("DUPLICATE", sid);
    }
    commit("REGISTER", sid, () => registry.add(session));
    return ["OK REGISTER " + sid + " domain=" + domain + " instrument=" + instrument];
  }

  function measure(sid, value) {
    const session = registry.get(sid);
    if (session === undefined) {
      throw new DomainError("NOT_FOUND", sid);
    }
    checkTrial(value, session.trials.length);
    commit("MEASURE", sid, () => session.trials.push(value));
    const lines = [
      "OK MEASURE " + sid + " n=" + String(session.trials.length) +
      " median=" + String(medianOf(session)),
    ];
    if (scoreSession(session) >= ALERT_THRESHOLD) {
      lines.push("ALERT " + sid + " score=" + String(scoreSession(session)) +
        " class=" + alertClass(session));
    }
    return lines;
  }

  function amend(sid, index, value) {
    const session = registry.get(sid);
    if (session === undefined) {
      throw new DomainError("NOT_FOUND", sid);
    }
    if (index < 1 || index > session.trials.length) {
      throw new DomainError("RANGE", "trial-index");
    }
    if (value < TRIAL_LOW || value > TRIAL_HIGH) {
      throw new DomainError("RANGE", "trial");
    }
    const slot = index - 1;
    commit("AMEND", sid, () => {
      session.trials[slot] = value;
    });
    const lines = [
      "OK AMEND " + sid + " idx=" + String(index) + " value=" + String(value) +
      " median=" + String(medianOf(session)),
    ];
    if (scoreSession(session) >= ALERT_THRESHOLD) {
      lines.push("ALERT " + sid + " score=" + String(scoreSession(session)) +
        " class=" + alertClass(session));
    }
    return lines;
  }

  function discard(sid) {
    const session = registry.get(sid);
    if (session === undefined) {
      throw new DomainError("NOT_FOUND", sid);
    }
    commit("DISCARD", sid, () => registry.remove(sid));
    return ["OK DISCARD " + sid + " count=" + String(registry.sessionCount())];
  }

  function rollback(steps) {
    if (steps < 1) {
      throw new DomainError("RANGE", "rollback");
    }
    const outcome = journal.rollback(steps);
    if (outcome.applied === 0) {
      throw new DomainError("EMPTY", "journal");
    }
    registry.restore(outcome.restored);
    return ["OK ROLLBACK applied=" + String(outcome.applied) +
      " depth=" + String(journal.depth())];
  }

  return { register, measure, amend, discard, rollback };
}

module.exports = { createEngine };
