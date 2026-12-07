// LIFO undo stack and inverse state replay.
const {
  findObjective,
  findQuest,
  removeObjective,
  removeQuest,
} = require("./store");

const MAX_HISTORY = 4096;

function record(state, kind, questId, index = 0) {
  state.history.push({ kind, id: questId, index });
  if (state.history.length > MAX_HISTORY) {
    state.history.shift();
  }
}

function historySize(state) {
  return state.history.length;
}

function undo(state) {
  if (state.history.length === 0) {
    return undefined;
  }
  const entry = state.history.pop();
  const quest = findQuest(state, entry.id);
  if (entry.kind === "QUEST") {
    removeQuest(state, entry.id);
  } else if (entry.kind === "OBJ") {
    if (quest !== undefined) {
      removeObjective(quest);
    }
  } else if (entry.kind === "DO") {
    const objective = findObjective(quest, entry.index);
    if (objective !== undefined) {
      objective.done = false;
    }
  }
  return entry;
}

function lastAction(state) {
  if (state.history.length === 0) {
    return undefined;
  }
  return state.history[state.history.length - 1].kind;
}

module.exports = { record, historySize, undo, lastAction };
