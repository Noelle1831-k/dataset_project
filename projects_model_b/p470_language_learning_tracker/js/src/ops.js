"use strict";

const { PAUSED, cloneLearner, crossingAlert, validStatus } = require("./domain");
const { isName } = require("./lexer");

function registerLearner(registry, journal, learnerId, name, target) {
  if (registry.contains(learnerId)) {
    return ["ERR DUPLICATE"];
  }
  const learner = { learnerId, name, target, status: "active",
    sessions: 0, minutes: 0, vocab: 0, grammar: 0 };
  registry.add(learner);
  journal.record("REGISTER", learnerId, null);
  return ["OK REGISTER id=" + learnerId];
}

function logSession(registry, journal, learnerId, minutes, vocab, grammar) {
  const learner = registry.get(learnerId);
  if (learner === undefined) {
    return ["ERR NOT_FOUND"];
  }
  if (learner.status === PAUSED) {
    return ["ERR PAUSED"];
  }
  const before = cloneLearner(learner);
  learner.sessions += 1;
  learner.minutes += minutes;
  learner.vocab += vocab;
  learner.grammar += grammar;
  journal.record("LOG", learnerId, before);
  let line = "OK LOG id=" + learnerId + " sessions=" + learner.sessions
    + " minutes=" + learner.minutes + " vocab=" + learner.vocab
    + " grammar=" + learner.grammar;
  const alert = crossingAlert(before, learner);
  if (alert !== null) {
    line += "\nALERT id=" + learnerId + " code=" + alert;
  }
  return [line];
}

function updateLearner(registry, journal, learnerId, field, value) {
  const learner = registry.get(learnerId);
  if (learner === undefined) {
    return ["ERR NOT_FOUND"];
  }
  const before = cloneLearner(learner);
  if (field === "name") {
    if (!isName(value)) {
      return ["ERR BAD_ARG"];
    }
    learner.name = value;
  } else if (field === "target") {
    if (!/^[0-9]+$/.test(value) || Number(value) < 1 || Number(value) > 10000) {
      return ["ERR BAD_ARG"];
    }
    learner.target = Number(value);
  } else if (field === "status") {
    if (!validStatus(value)) {
      return ["ERR BAD_ARG"];
    }
    learner.status = value;
  } else {
    return ["ERR BAD_ARG"];
  }
  journal.record("UPDATE", learnerId, before);
  return ["OK UPDATE id=" + learnerId + " field=" + field + " value=" + value];
}

function removeLearner(registry, journal, learnerId) {
  const before = registry.snapshot(learnerId);
  if (before === null) {
    return ["ERR NOT_FOUND"];
  }
  registry.remove(learnerId);
  journal.record("REMOVE", learnerId, before);
  return ["OK REMOVE id=" + learnerId];
}

module.exports = { registerLearner, logSession, updateLearner, removeLearner };
