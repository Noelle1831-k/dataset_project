"use strict";

const { createDataset } = require("./domain");

const MAX_DATASETS = 128;

function createRegistry() {
  const datasets = new Map();
  let createdTotal = 0;
  let removedTotal = 0;

  function create(datasetId, name) {
    if (datasets.has(datasetId) || datasets.size >= MAX_DATASETS) {
      return false;
    }
    datasets.set(datasetId, createDataset(datasetId, name));
    createdTotal += 1;
    return true;
  }

  function resolve(datasetId) {
    return datasets.get(datasetId);
  }

  function remove(datasetId) {
    const found = datasets.get(datasetId);
    if (found === undefined) {
      return undefined;
    }
    datasets.delete(datasetId);
    removedTotal += 1;
    return found;
  }

  function datasetCount() {
    return datasets.size;
  }

  function observationCount() {
    let total = 0;
    for (const dataset of datasets.values()) {
      total += dataset.count();
    }
    return total;
  }

  return {
    datasets,
    create,
    resolve,
    remove,
    datasetCount,
    observationCount,
    get createdTotal() {
      return createdTotal;
    },
    get removedTotal() {
      return removedTotal;
    },
  };
}

module.exports = { createRegistry, MAX_DATASETS };
