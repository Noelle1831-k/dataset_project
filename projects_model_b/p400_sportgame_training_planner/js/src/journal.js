/** Completion snapshot journal and LIFO replay helpers. */
"use strict";

const { createSnapshot, PENDING } = require("./domain");

function createJournal(limit = 1024) {
  const entries = [];

  function record(athlete, planId) {
    if (entries.length >= limit) {
      return false;
    }
    entries.push(createSnapshot(athlete, planId));
    return true;
  }

  function takeLast(athleteId, steps) {
    const selected = [];
    let index = entries.length - 1;
    while (index >= 0 && selected.length < steps) {
      const snapshot = entries[index];
      if (snapshot.athleteId === athleteId && !snapshot.used) {
        snapshot.used = true;
        selected.push(snapshot);
      }
      index -= 1;
    }
    return selected;
  }

  function liveCount(athleteId) {
    let count = 0;
    for (const snapshot of entries) {
      if (snapshot.athleteId === athleteId && !snapshot.used) {
        count += 1;
      }
    }
    return count;
  }

  return { record, takeLast, liveCount, entries };
}

function replayAthlete(athlete, snapshots, repository) {
  for (const snapshot of snapshots) {
    athlete.total = snapshot.total;
    athlete.fatigue = snapshot.fatigue;
    athlete.completed = snapshot.completed;
    const plan = repository.getPlan(snapshot.planId);
    if (plan !== undefined) {
      plan.status = PENDING;
      plan.score = 0;
    }
  }
}

module.exports = { createJournal, replayAthlete };
