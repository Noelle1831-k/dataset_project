"use strict";

const MAX_HISTORY = 4096;

function canRecord(state) {
  return state.history.length < MAX_HISTORY;
}

function recordCreate(state, datasetId) {
  state.history.push({ action: "CREATE", datasetId });
}

function recordSet(state, datasetId, sampleId, oldSample) {
  state.history.push({ action: "SET", datasetId, sampleId, oldSample });
}

function recordDel(state, datasetId, oldSample) {
  state.history.push({ action: "DEL", datasetId, oldSample: oldSample.copy() });
}

function recordTrain(state, datasetId, oldK) {
  state.history.push({ action: "TRAIN", datasetId, oldK });
}

function undo(state) {
  if (state.history.length === 0) {
    return [null, "NOHIST"];
  }
  const entry = state.history.pop();
  const dataset = state.findDataset(entry.datasetId);
  if (entry.action === "CREATE") {
    state.removeDataset(entry.datasetId);
    return [entry.action, null];
  }
  if (!dataset) {
    return [entry.action, "NOENT"];
  }
  if (entry.action === "SET") {
    if (entry.oldSample === null) {
      state.removeSample(dataset, entry.sampleId);
    } else {
      state.setSample(dataset, entry.oldSample.copy());
    }
  } else if (entry.action === "DEL") {
    state.setSample(dataset, entry.oldSample.copy());
  } else if (entry.action === "TRAIN") {
    dataset.modelK = entry.oldK;
  } else {
    return [entry.action, "CMD"];
  }
  return [entry.action, null];
}

module.exports = { canRecord, recordCreate, recordSet, recordDel, recordTrain, undo };
