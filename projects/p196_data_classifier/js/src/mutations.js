"use strict";

const parser = require("./parser");
const store = require("./store");
const history = require("./history");

function bounded(text, low, high) {
  const value = parser.parseInteger(text);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function createDataset(state, tokens) {
  if (tokens.length !== 4) {
    return ["ERR ARGS"];
  }
  const datasetId = tokens[1];
  if (!parser.validId(datasetId)) {
    return ["ERR ID"];
  }
  const featureCount = bounded(tokens[2], 1, 8);
  const classCount = bounded(tokens[3], 2, 8);
  if (featureCount === null || classCount === null) {
    return ["ERR NUM"];
  }
  if (state.findDataset(datasetId)) {
    return ["ERR EXISTS"];
  }
  if (state.datasets.size >= 64) {
    return ["ERR CAP"];
  }
  const dataset = new store.Dataset(datasetId, featureCount, classCount);
  if (!state.addDataset(dataset)) {
    return ["ERR CAP"];
  }
  history.recordCreate(state, datasetId);
  return [`OK CREATE ${datasetId} ${featureCount} ${classCount}`];
}

function setSample(state, tokens, dataset) {
  if (tokens.length < 4) {
    return ["ERR ARGS"];
  }
  const sampleId = tokens[2];
  if (!parser.validId(sampleId)) {
    return ["ERR ID"];
  }
  if (tokens.length !== 4 + dataset.featureCount) {
    return ["ERR ARGS"];
  }
  const label = bounded(tokens[3], 0, dataset.classCount - 1);
  if (label === null) {
    return ["ERR NUM"];
  }
  const features = [];
  for (let i = 4; i < tokens.length; i += 1) {
    const value = parser.parseFeature(tokens[i]);
    if (value === null) {
      return ["ERR NUM"];
    }
    features.push(value);
  }
  if (!history.canRecord(state)) {
    return ["ERR HIST"];
  }
  const oldSample = dataset.samples.get(sampleId);
  if (!oldSample && dataset.samples.size >= 256) {
    return ["ERR CAP"];
  }
  history.recordSet(state, dataset.datasetId, sampleId, oldSample || null);
  state.setSample(dataset, new store.Sample(sampleId, label, features));
  const kind = oldSample ? "UPDATE" : "ADD";
  return [`OK ${kind} ${dataset.datasetId} ${sampleId}`];
}

function deleteSample(state, tokens, dataset) {
  if (tokens.length !== 3) {
    return ["ERR ARGS"];
  }
  const sampleId = tokens[2];
  if (!parser.validId(sampleId)) {
    return ["ERR ID"];
  }
  const oldSample = dataset.samples.get(sampleId);
  if (!oldSample) {
    return ["ERR NOENT"];
  }
  if (!history.canRecord(state)) {
    return ["ERR HIST"];
  }
  history.recordDel(state, dataset.datasetId, oldSample);
  state.removeSample(dataset, sampleId);
  return [`OK DEL ${dataset.datasetId} ${sampleId}`];
}

function trainModel(state, tokens, dataset) {
  if (tokens.length !== 3) {
    return ["ERR ARGS"];
  }
  const k = parser.parseInteger(tokens[2]);
  if (k === null) {
    return ["ERR NUM"];
  }
  if (k < 1 || k > 20) {
    return ["ERR RANGE"];
  }
  const rows = dataset.sampleList();
  if (rows.length < 2 || dataset.usedClasses().length < 2) {
    return ["ERR MODEL"];
  }
  if (k > rows.length) {
    return ["ERR RANGE"];
  }
  if (!history.canRecord(state)) {
    return ["ERR HIST"];
  }
  history.recordTrain(state, dataset.datasetId, dataset.modelK);
  dataset.modelK = k;
  return [`OK TRAIN ${dataset.datasetId} ${k} ${rows.length}`];
}

module.exports = { createDataset, setSample, deleteSample, trainModel };
