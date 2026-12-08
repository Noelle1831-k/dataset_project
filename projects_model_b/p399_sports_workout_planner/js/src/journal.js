"use strict";

const DEFAULT_LIMIT = 2000;

function createJournal(limit = DEFAULT_LIMIT) {
  const records = [];

  function record(action, planId, previousWeekly = 0, previousGoal = "") {
    if (records.length >= limit) {
      return false;
    }
    records.push({ action, planId, previousWeekly, previousGoal });
    return true;
  }

  function undo(registry) {
    if (records.length === 0) {
      return null;
    }
    const entry = records.pop();
    if (entry.action === "PLAN") {
      registry.remove(entry.planId);
    } else if (entry.action === "LOG") {
      const plan = registry.get(entry.planId);
      if (plan === undefined || plan.sessions.length === 0) {
        return null;
      }
      plan.sessions.pop();
    } else if (entry.action === "ADJUST") {
      const plan = registry.get(entry.planId);
      if (plan === undefined) {
        return null;
      }
      plan.weekly = entry.previousWeekly;
      plan.goal = entry.previousGoal;
    }
    return { action: entry.action, planId: entry.planId };
  }

  function depth() {
    return records.length;
  }

  function isEmpty() {
    return records.length === 0;
  }

  return { record, undo, depth, isEmpty };
}

module.exports = { createJournal, DEFAULT_LIMIT };
