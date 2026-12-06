"use strict";

function activeTargets(state) {
  const active = [];
  for (const target of state.targets.values()) {
    if (target.status === 0) {
      active.push(target);
    }
  }
  return active;
}

function statsLine(state) {
  const active = activeTargets(state);
  const down = state.targets.size - active.length;
  let totalValue = 0;
  let totalDifficulty = 0;
  for (const target of active) {
    totalValue += target.value;
    totalDifficulty += target.difficulty;
  }
  let meanDifficulty = 0;
  if (active.length > 0) {
    meanDifficulty = Math.floor(totalDifficulty / active.length);
  }
  return "S targets=" + state.targets.size +
    " active=" + active.length +
    " down=" + down +
    " value=" + totalValue +
    " score=" + state.score +
    " alert=" + state.alert +
    " avgdiff=" + meanDifficulty +
    " turns=" + state.turn +
    " combo=" + state.combo;
}

module.exports = { activeTargets, statsLine };
