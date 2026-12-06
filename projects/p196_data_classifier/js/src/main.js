"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const store = require("./store");

function findDataset(state, tokens) {
  if (tokens.length < 2) {
    return [null, ["ERR ARGS"]];
  }
  const datasetId = tokens[1];
  if (!parser.validId(datasetId)) {
    return [null, ["ERR ID"]];
  }
  const dataset = state.findDataset(datasetId);
  if (!dataset) {
    return [null, ["ERR NOENT"]];
  }
  return [dataset, null];
}

function parseFeatures(tokens) {
  const features = [];
  for (const token of tokens) {
    const value = parser.parseFeature(token);
    if (value === null) {
      return null;
    }
    features.push(value);
  }
  return features;
}

function dispatch(state, tokens) {
  const command = tokens[0].toUpperCase();
  if (command === "CREATE") {
    return mutations.createDataset(state, tokens);
  }
  if (command === "SET") {
    const [dataset, error] = findDataset(state, tokens);
    if (error) {
      return error;
    }
    return mutations.setSample(state, tokens, dataset);
  }
  if (command === "DEL") {
    const [dataset, error] = findDataset(state, tokens);
    if (error) {
      return error;
    }
    return mutations.deleteSample(state, tokens, dataset);
  }
  if (command === "TRAIN") {
    const [dataset, error] = findDataset(state, tokens);
    if (error) {
      return error;
    }
    return mutations.trainModel(state, tokens, dataset);
  }
  if (command === "PREDICT") {
    const [dataset, error] = findDataset(state, tokens);
    if (error) {
      return error;
    }
    if (tokens.length !== 2 + dataset.featureCount) {
      return ["ERR ARGS"];
    }
    const features = parseFeatures(tokens.slice(2));
    if (features === null) {
      return ["ERR NUM"];
    }
    if (dataset.modelK <= 0) {
      return ["ERR MODEL"];
    }
    const result = query.predict(dataset, features);
    if (result === null) {
      return ["ERR MODEL"];
    }
    return [`OK PREDICT ${dataset.datasetId} ${result[0]} ${result[1]} ${result[2]}`];
  }
  if (command === "EVAL") {
    const [dataset, error] = findDataset(state, tokens);
    if (error) {
      return error;
    }
    if (tokens.length !== 2) {
      return ["ERR ARGS"];
    }
    if (dataset.modelK <= 0 || dataset.samples.size < 2) {
      return ["ERR MODEL"];
    }
    return analytics.evaluate(dataset);
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    const [action, error] = history.undo(state);
    if (error) {
      return ["ERR " + error];
    }
    return ["OK UNDO " + action];
  }
  return ["ERR CMD"];
}

function main() {
  const state = new store.State();
  const lines = fs.readFileSync(0, "utf8").split(/\r?\n/);
  for (const line of lines) {
    const tokens = parser.splitCommand(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      return 0;
    }
    for (const output of dispatch(state, tokens)) {
      console.log(output);
    }
  }
  return 0;
}

process.exitCode = main();
