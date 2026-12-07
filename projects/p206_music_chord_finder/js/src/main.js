#!/usr/bin/env node
"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(state, parts) {
  const command = parts[0].toUpperCase();
  const args = parts.slice(1);
  if (command === "SONG") {
    return mutations.cmdSong(state, args);
  }
  if (command === "ADD") {
    return mutations.cmdAdd(state, args);
  }
  if (command === "DEL") {
    return mutations.cmdDel(state, args);
  }
  if (command === "UNDO") {
    return history.cmdUndo(state, args);
  }
  if (command === "QUERY") {
    return query.cmdQuery(state, args);
  }
  if (command === "DETECT") {
    return ranking.cmdDetect(state, args);
  }
  if (command === "STATS") {
    return analytics.cmdStats(state, args);
  }
  return "ERR UNKNOWN_CMD";
}

function run(text) {
  const state = store.createStore();
  const lines = text.split(/\r?\n/);
  for (let i = 0; i < lines.length; i += 1) {
    const parts = parser.tokenize(lines[i]);
    if (parts.length === 0) {
      continue;
    }
    if (parts[0].toUpperCase() === "QUIT") {
      break;
    }
    process.stdout.write(dispatch(state, parts) + "\n");
  }
}

function main() {
  run(fs.readFileSync(0, "utf8"));
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, run };
