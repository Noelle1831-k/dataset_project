"use strict";

function completedActions(state) {
  let total = 0;
  for (const record of state.records) {
    total += record.actions;
  }
  return total;
}

function meanActions(state) {
  const count = state.records.length;
  if (count === 0) {
    return 0;
  }
  return Math.floor(completedActions(state) / count);
}

function bestActions(state) {
  if (state.records.length === 0) {
    return 0;
  }
  let best = state.records[0].actions;
  for (const record of state.records) {
    if (record.actions < best) {
      best = record.actions;
    }
  }
  return best;
}

function statsLine(state) {
  const stats = state.stats;
  return "STATS runs=" + stats.runs + " escaped=" + stats.escaped +
    " moves=" + stats.moves + " slides=" + stats.slides +
    " undos=" + stats.undos + " failed=" + stats.failed +
    " records=" + state.records.length + " avg_actions=" + meanActions(state) +
    " best_actions=" + bestActions(state);
}

module.exports = { completedActions, meanActions, bestActions, statsLine };
