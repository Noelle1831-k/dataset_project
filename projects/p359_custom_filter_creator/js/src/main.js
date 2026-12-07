"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function statsReport(state) {
  const images = Object.keys(state.images).length;
  const filters = Object.keys(state.filters).length;
  let pixels = 0;
  const keys = Object.keys(state.images);
  for (let index = 0; index < keys.length; index += 1) {
    const image = state.images[keys[index]];
    pixels += image.w * image.h;
  }
  let avgMean = 0;
  if (images > 0) {
    avgMean = Math.floor(analytics.sumOfMeans(state) / images);
  }
  return "OK STATS " + images + " " + filters + " " + pixels + " " +
    state.applies + " " + state.undos + " " + avgMean;
}

function dispatch(state, tokens) {
  const command = tokens[0];
  if (command === "IMAGE") {
    return mutations.createImage(state, tokens);
  }
  if (command === "FILTER") {
    return mutations.defineFilter(state, tokens);
  }
  if (command === "APPLY") {
    return mutations.applyFilter(state, tokens);
  }
  if (command === "PREVIEW") {
    return query.preview(state, tokens);
  }
  if (command === "QUERY") {
    return query.queryImage(state, tokens);
  }
  if (command === "HIST") {
    return query.histogram(state, tokens);
  }
  if (command === "RANK") {
    return ranking.rankImages(state, tokens);
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return "ERR SYNTAX";
    }
    const entry = history.undoLast(state);
    if (entry === null) {
      return "ERR EMPTY_HISTORY";
    }
    return "OK UNDO " + entry.kind + " " + entry.id;
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      return "ERR SYNTAX";
    }
    return statsReport(state);
  }
  return "ERR UNKNOWN_CMD";
}

function run(text) {
  const state = store.initState();
  const lines = text.split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    const tokens = parser.splitTokens(lines[index]);
    if (tokens.length === 0) {
      continue;
    }
    if (parser.isQuit(tokens)) {
      break;
    }
    const output = dispatch(state, tokens);
    if (output !== null && output !== undefined) {
      console.log(output);
    }
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  run(text);
}

main();

module.exports = { statsReport, dispatch, run };
