"use strict";

const ACTIVE = "active";
const PAUSED = "paused";
const STATUSES = [ACTIVE, PAUSED];
const GOAL_MET = "GOAL_MET";
const GOAL_HALF = "GOAL_HALF";

function createLearner(learnerId, name, target) {
  return { learnerId, name, target, status: ACTIVE,
    sessions: 0, minutes: 0, vocab: 0, grammar: 0 };
}

function cloneLearner(learner) {
  if (learner === undefined || learner === null) {
    return null;
  }
  return { learnerId: learner.learnerId, name: learner.name,
    target: learner.target, status: learner.status, sessions: learner.sessions,
    minutes: learner.minutes, vocab: learner.vocab, grammar: learner.grammar };
}

function progressBps(learner) {
  if (learner.target <= 0) {
    return 10000;
  }
  return Math.min(10000, Math.floor((learner.minutes * 10000) / learner.target));
}

function masteryBps(learner) {
  const raw = Math.floor((learner.vocab * 30 + learner.grammar * 50
    + learner.minutes * 8) / 10);
  return Math.min(10000, raw);
}

function validStatus(value) {
  return STATUSES.includes(value);
}

function alertFor(learner) {
  if (learner.status === PAUSED) {
    return "paused";
  }
  const progress = progressBps(learner);
  if (progress >= 10000) {
    return "complete";
  }
  if (progress < 5000) {
    return "behind";
  }
  return "ontrack";
}

function crossingAlert(before, after) {
  const oldProgress = progressBps(before);
  const newProgress = progressBps(after);
  if (newProgress >= 10000 && oldProgress < 10000) {
    return GOAL_MET;
  }
  if (newProgress >= 5000 && oldProgress < 5000) {
    return GOAL_HALF;
  }
  return null;
}

module.exports = { ACTIVE, PAUSED, STATUSES, GOAL_MET, GOAL_HALF,
  createLearner, cloneLearner, progressBps, masteryBps, validStatus,
  alertFor, crossingAlert };
