"use strict";

const MAX_DATASETS = 64;
const MAX_SAMPLES = 256;

function compareIds(left, right) {
  if (left === right) {
    return 0;
  }
  return left < right ? -1 : 1;
}

class Sample {
  constructor(sampleId, label, features) {
    this.sampleId = sampleId;
    this.label = label;
    this.features = features.slice();
  }

  copy() {
    return new Sample(this.sampleId, this.label, this.features);
  }
}

class Dataset {
  constructor(datasetId, featureCount, classCount) {
    this.datasetId = datasetId;
    this.featureCount = featureCount;
    this.classCount = classCount;
    this.samples = new Map();
    this.modelK = 0;
  }

  sampleList() {
    return Array.from(this.samples.values()).sort((a, b) => compareIds(a.sampleId, b.sampleId));
  }

  usedClasses() {
    const classes = new Set();
    for (const sample of this.samples.values()) {
      classes.add(sample.label);
    }
    return Array.from(classes).sort((a, b) => a - b);
  }
}

class State {
  constructor() {
    this.datasets = new Map();
    this.history = [];
  }

  findDataset(datasetId) {
    return this.datasets.get(datasetId);
  }

  addDataset(dataset) {
    if (this.datasets.size >= MAX_DATASETS) {
      return false;
    }
    this.datasets.set(dataset.datasetId, dataset);
    return true;
  }

  removeDataset(datasetId) {
    return this.datasets.delete(datasetId);
  }

  setSample(dataset, sample) {
    if (!dataset.samples.has(sample.sampleId) && dataset.samples.size >= MAX_SAMPLES) {
      return false;
    }
    dataset.samples.set(sample.sampleId, sample);
    return true;
  }

  removeSample(dataset, sampleId) {
    return dataset.samples.delete(sampleId);
  }
}

module.exports = { Sample, Dataset, State, compareIds };
