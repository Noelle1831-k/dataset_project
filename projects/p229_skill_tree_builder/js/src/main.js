"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeModule = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const analytics = require("./analytics");

function addCommand(state, tokens) {
  if (tokens.length !== 7) {
    return "ARGS";
  }
  const nodeId = parser.parseRange(tokens[2], 1, 1000000000);
  const name = tokens[3];
  const cost = parser.parseRange(tokens[4], 0, 1000000);
  const power = parser.parseRange(tokens[5], 0, 1000000);
  const prereq = parser.parseRange(tokens[6], 0, 1000000000);
  if (nodeId === null || cost === null || power === null || prereq === null) {
    return "ARGS";
  }
  if (!parser.validName(name)) {
    return "ARGS";
  }
  const error = mutations.addNode(state, nodeId, name, cost, power, prereq);
  if (error !== null) {
    return error;
  }
  console.log("OK ADD " + nodeId);
  return null;
}

function nodeCommand(state, tokens) {
  if (tokens.length < 2) {
    return "ARGS";
  }
  const operation = tokens[1];
  if (operation === "ADD") {
    return addCommand(state, tokens);
  }
  if (operation === "UPDATE") {
    if (tokens.length !== 5) {
      return "ARGS";
    }
    const nodeId = parser.parseRange(tokens[2], 1, 1000000000);
    const cost = parser.parseRange(tokens[3], 0, 1000000);
    const power = parser.parseRange(tokens[4], 0, 1000000);
    if (nodeId === null || cost === null || power === null) {
      return "ARGS";
    }
    const error = mutations.updateNode(state, nodeId, cost, power);
    if (error !== null) {
      return error;
    }
    console.log("OK UPDATE " + nodeId);
    return null;
  }
  if (operation === "REMOVE") {
    if (tokens.length !== 3) {
      return "ARGS";
    }
    const nodeId = parser.parseRange(tokens[2], 1, 1000000000);
    if (nodeId === null) {
      return "ARGS";
    }
    const error = mutations.removeNode(state, nodeId);
    if (error !== null) {
      return error;
    }
    console.log("OK REMOVE " + nodeId);
    return null;
  }
  return "CMD";
}

function process(state, tokens) {
  if (tokens.length === 0) {
    return { stop: false, error: null };
  }
  const command = tokens[0];
  if (command === "QUIT") {
    if (tokens.length !== 1) {
      return { stop: false, error: "ARGS" };
    }
    return { stop: true, error: null };
  }
  if (command === "INIT") {
    if (state.initialized) {
      return { stop: false, error: "STATE" };
    }
    if (tokens.length !== 3) {
      return { stop: false, error: "ARGS" };
    }
    const points = parser.parseRange(tokens[2], 0, 1000000000);
    if (points === null || !parser.validName(tokens[1])) {
      return { stop: false, error: "ARGS" };
    }
    storeModule.resetStore(state, tokens[1], points);
    console.log("OK INIT " + tokens[1] + " " + points);
    return { stop: false, error: null };
  }
  if (!state.initialized) {
    return { stop: false, error: "NO_INIT" };
  }
  if (command === "NODE") {
    return { stop: false, error: nodeCommand(state, tokens) };
  }
  if (command === "LEARN") {
    if (tokens.length !== 2) {
      return { stop: false, error: "ARGS" };
    }
    const nodeId = parser.parseRange(tokens[1], 1, 1000000000);
    if (nodeId === null) {
      return { stop: false, error: "ARGS" };
    }
    const error = mutations.learnNode(state, nodeId);
    if (error !== null) {
      return { stop: false, error: error };
    }
    console.log("OK LEARN " + nodeId + " " + storeModule.remainingPoints(state));
    return { stop: false, error: null };
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return { stop: false, error: "ARGS" };
    }
    const undone = history.undo(state);
    if (undone === null) {
      return { stop: false, error: "HISTORY" };
    }
    console.log("OK UNDO " + undone.kind + " " + undone.id);
    return { stop: false, error: null };
  }
  if (command === "QUERY") {
    const result = query.execute(state, tokens.slice(1));
    if (result.error !== null) {
      return { stop: false, error: result.error };
    }
    for (const line of result.lines) {
      console.log(line);
    }
    return { stop: false, error: null };
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      return { stop: false, error: "ARGS" };
    }
    console.log(analytics.report(state));
    return { stop: false, error: null };
  }
  return { stop: false, error: "CMD" };
}

function main() {
  const state = storeModule.newStore();
  const content = fs.readFileSync(0, "utf8");
  const lines = content.split(/\r\n|\n|\r/);
  for (const line of lines) {
    const tokens = parser.splitLine(line);
    const result = process(state, tokens);
    if (result.error !== null) {
      console.log("ERR " + result.error);
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

process.exitCode = main();
