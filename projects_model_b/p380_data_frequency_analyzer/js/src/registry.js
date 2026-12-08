"use strict";

const { MAX_DATASETS, MAX_OBSERVATIONS, createDataset, cloneDataset } = require("./domain");

function createRegistry() {
  const state = {
    datasets: {},
    observations: 0,
    revision: 0,
    nextSeq: 1,
  };

  function get(dsId) {
    if (Object.prototype.hasOwnProperty.call(state.datasets, dsId)) {
      return state.datasets[dsId];
    }
    return undefined;
  }

  function has(dsId) {
    return Object.prototype.hasOwnProperty.call(state.datasets, dsId);
  }

  function size() {
    return Object.keys(state.datasets).length;
  }

  function create(dsId, label) {
    if (size() >= MAX_DATASETS) {
      return undefined;
    }
    const dataset = createDataset(dsId, label, state.nextSeq);
    state.nextSeq += 1;
    state.datasets[dsId] = dataset;
    return dataset;
  }

  function addValue(dataset, value) {
    if (dataset.values.length >= MAX_OBSERVATIONS) {
      return false;
    }
    dataset.values.push(value);
    state.observations += 1;
    return true;
  }

  function ordered() {
    return Object.keys(state.datasets)
      .sort()
      .map((key) => state.datasets[key]);
  }

  function snapshot() {
    const copies = {};
    for (const key of Object.keys(state.datasets)) {
      copies[key] = cloneDataset(state.datasets[key]);
    }
    return {
      datasets: copies,
      observations: state.observations,
      revision: state.revision,
      nextSeq: state.nextSeq,
    };
  }

  function restore(snap) {
    const copies = {};
    for (const key of Object.keys(snap.datasets)) {
      copies[key] = cloneDataset(snap.datasets[key]);
    }
    state.datasets = copies;
    state.observations = snap.observations;
    state.revision = snap.revision;
    state.nextSeq = snap.nextSeq;
  }

  function currentRevision() {
    return state.revision;
  }

  function markMutation() {
    state.revision += 1;
  }

  return {
    get,
    has,
    size,
    create,
    addValue,
    ordered,
    snapshot,
    restore,
    currentRevision,
    markMutation,
  };
}

module.exports = { createRegistry };
