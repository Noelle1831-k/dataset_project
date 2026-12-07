"use strict";

const { cloneLearner } = require("./domain");

function createRegistry() {
  const rows = new Map();

  function add(learner) {
    if (rows.has(learner.learnerId)) {
      return false;
    }
    rows.set(learner.learnerId, learner);
    return true;
  }

  function get(learnerId) {
    return rows.get(learnerId);
  }

  function contains(learnerId) {
    return rows.has(learnerId);
  }

  function remove(learnerId) {
    const learner = rows.get(learnerId);
    if (learner === undefined) {
      return null;
    }
    rows.delete(learnerId);
    return learner;
  }

  function values() {
    return Array.from(rows.values());
  }

  function replace(learner) {
    rows.set(learner.learnerId, learner);
  }

  function size() {
    return rows.size;
  }

  function counts() {
    let active = 0;
    let paused = 0;
    for (const learner of rows.values()) {
      if (learner.status === "active") {
        active += 1;
      } else {
        paused += 1;
      }
    }
    return { active, paused };
  }

  function totals() {
    let minutes = 0;
    let sessions = 0;
    let vocab = 0;
    let grammar = 0;
    for (const learner of rows.values()) {
      minutes += learner.minutes;
      sessions += learner.sessions;
      vocab += learner.vocab;
      grammar += learner.grammar;
    }
    return { minutes, sessions, vocab, grammar };
  }

  function snapshot(learnerId) {
    return cloneLearner(rows.get(learnerId));
  }

  return { add, get, contains, remove, values, replace, size,
    counts, totals, snapshot };
}

module.exports = { createRegistry };
