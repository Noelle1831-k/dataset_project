"use strict";

const { createObservation } = require("./domain");

function createJournal() {
  const entries = [];
  let recordedTotal = 0;
  let replayedTotal = 0;

  function record(kind, payload) {
    entries.push({ kind, payload });
    recordedTotal += 1;
  }

  function size() {
    return entries.length;
  }

  function popLast() {
    return entries.pop();
  }

  function applyUndo(entry, repo) {
    const { kind, payload } = entry;
    if (kind === "register") {
      const datasetId = payload[0];
      if (repo.remove(datasetId) === undefined) {
        return false;
      }
      replayedTotal += 1;
      return true;
    }
    if (kind === "append") {
      const [datasetId, key] = payload;
      const dataset = repo.resolve(datasetId);
      if (dataset === undefined) {
        return false;
      }
      dataset.discard(key);
      replayedTotal += 1;
      return true;
    }
    if (kind === "update") {
      const [datasetId, key, oldValue, oldTag] = payload;
      const dataset = repo.resolve(datasetId);
      if (dataset === undefined) {
        return false;
      }
      const observation = dataset.get(key);
      if (observation === undefined) {
        return false;
      }
      observation.value = oldValue;
      observation.tag = oldTag;
      replayedTotal += 1;
      return true;
    }
    if (kind === "remove") {
      const [datasetId, key, value, tag] = payload;
      const dataset = repo.resolve(datasetId);
      if (dataset === undefined) {
        return false;
      }
      dataset.put(createObservation(key, value, tag));
      replayedTotal += 1;
      return true;
    }
    return false;
  }

  return {
    record,
    size,
    popLast,
    applyUndo,
    get recordedTotal() {
      return recordedTotal;
    },
    get replayedTotal() {
      return replayedTotal;
    },
  };
}

module.exports = { createJournal };
