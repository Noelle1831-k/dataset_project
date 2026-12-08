"use strict";

const domain = require("./domain");
const { fail } = require("./lexer");

function createOperationEngine(registry, journal) {
  function applyLevelPolicy(exercise) {
    if (exercise.streak < domain.LEVEL_UP_STREAK) {
      return false;
    }
    if (exercise.level >= domain.MAX_LEVEL) {
      return false;
    }
    exercise.level += 1;
    exercise.streak = 0;
    exercise.levelUps += 1;
    return true;
  }

  function register(eid, mode, level, seed) {
    if (registry.has(eid)) {
      throw fail("DUPLICATE");
    }
    const exercise = domain.buildExercise(eid, mode, level, seed);
    registry.add(exercise);
    journal.recordCreate(eid);
    return ["OK REGISTER eid=" + eid + " mode=" + domain.modeLabel(mode) +
      " level=" + level + " items=" + (domain.BASE_ITEMS + level)];
  }

  function answer(eid, value, latency) {
    const exercise = registry.get(eid);
    if (!exercise) {
      throw fail("NOT_FOUND");
    }
    const q = exercise.attempts;
    const expected = domain.expectedAnswer(exercise, q);
    const snapshot = domain.cloneExercise(exercise);
    const latencySize = registry.latencyCount();
    exercise.attempts += 1;
    exercise.latencyTotal += latency;
    let hit = 0;
    if (value === expected) {
      hit = 1;
      exercise.correct += 1;
      exercise.streak += 1;
      if (exercise.streak > exercise.bestStreak) {
        exercise.bestStreak = exercise.streak;
      }
      applyLevelPolicy(exercise);
    } else {
      exercise.streak = 0;
    }
    registry.recordLatency(latency);
    journal.recordAnswer(eid, snapshot, latencySize);
    return ["OK ANSWER eid=" + eid + " q=" + q + " expected=" + expected +
      " value=" + value + " correct=" + hit +
      " accuracy_bp=" + domain.accuracyBp(exercise.correct, exercise.attempts) +
      " streak=" + exercise.streak + " level=" + exercise.level];
  }

  function rollback(steps) {
    if (journal.length() === 0) {
      throw fail("JOURNAL");
    }
    if (steps > journal.length()) {
      throw fail("JOURNAL");
    }
    const reverted = journal.replayRollback(registry, steps);
    return ["OK ROLLBACK reverted=" + reverted + " remaining=" + journal.length()];
  }

  return { register, answer, rollback, applyLevelPolicy };
}

module.exports = { createOperationEngine };
