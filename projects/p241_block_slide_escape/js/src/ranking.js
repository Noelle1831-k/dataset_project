"use strict";

function recordEscape(state) {
  for (const record of state.records) {
    if (record.run === state.runId) {
      return false;
    }
  }
  state.records.push({
    run: state.runId,
    level: state.level,
    moves: state.moves,
    slides: state.slides,
    actions: state.moves + state.slides,
  });
  return true;
}

function rankKey(a, b) {
  if (a.actions !== b.actions) {
    return a.actions - b.actions;
  }
  if (a.level !== b.level) {
    return a.level - b.level;
  }
  return a.run - b.run;
}

function rankRecords(state, top) {
  const ordered = state.records.slice().sort(rankKey);
  const shown = ordered.slice(0, top);
  const lines = ["RANK total=" + ordered.length + " shown=" + shown.length];
  for (let i = 0; i < shown.length; i += 1) {
    const record = shown[i];
    lines.push((i + 1) + " run=" + record.run + " level=" + record.level +
      " actions=" + record.actions + " moves=" + record.moves +
      " slides=" + record.slides);
  }
  return lines;
}

module.exports = { recordEscape, rankKey, rankRecords };
