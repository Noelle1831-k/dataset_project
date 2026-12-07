const { CliError } = require("./parser");
const store = require("./store");

const HISTORY_LIMIT = 128;

function snapshot(state) {
  return store.cloneImages(state.images);
}

function record(state, label, savedImages) {
  state.history.push({ images: savedImages, label });
  while (state.history.length > HISTORY_LIMIT) {
    state.history.shift();
  }
}

function undo(state) {
  if (state.history.length === 0) {
    throw new CliError("EMPTY_HISTORY");
  }
  const entry = state.history.pop();
  state.images = entry.images;
  return entry.label;
}

function depth(state) {
  return state.history.length;
}

function latestLabel(state) {
  if (state.history.length === 0) {
    return "NONE";
  }
  return state.history[state.history.length - 1].label;
}

function replayLabels(state) {
  const labels = [];
  for (const entry of state.history) {
    labels.push(entry.label);
  }
  return labels;
}

function clear(state) {
  state.history = [];
}

module.exports = { HISTORY_LIMIT, snapshot, record, undo, depth, latestLabel, replayLabels, clear };
