"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const storeMod = require("./store");

function commandNew(store, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const [width, widthErr] = parser.intIn(args[0], 1, 10000);
  if (widthErr !== null) {
    return [widthErr];
  }
  const [height, heightErr] = parser.intIn(args[1], 1, 10000);
  if (heightErr !== null) {
    return [heightErr];
  }
  storeMod.resetCanvas(store, width, height);
  return ["OK NEW " + width + " " + height];
}

function dispatch(store, line) {
  const tokens = parser.tokenize(line);
  if (tokens.length === 0) {
    return [];
  }
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "NEW") {
    return commandNew(store, args);
  }
  if (!store.ready) {
    return ["ERR CANVAS"];
  }
  if (command === "STROKE") {
    return mutations.addStroke(store, args);
  }
  if (command === "MODIFY") {
    return mutations.modifyStroke(store, args);
  }
  if (command === "DELETE") {
    return mutations.deleteStroke(store, args);
  }
  if (command === "UNDO") {
    return args.length === 0 ? history.undo(store) : ["ERR SYNTAX"];
  }
  if (command === "QUERY") {
    return query.handleQuery(store, args);
  }
  if (command === "STATS") {
    return args.length === 0 ? analytics.computeStats(store) : ["ERR SYNTAX"];
  }
  return ["ERR UNKNOWN"];
}

function run() {
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split(/\r?\n/);
  const state = storeMod.newStore();
  const output = [];
  for (let i = 0; i < lines.length; i += 1) {
    const line = lines[i].trim();
    if (line === "") {
      continue;
    }
    if (line.split(/\s+/)[0] === "QUIT") {
      break;
    }
    const rows = dispatch(state, line);
    for (let j = 0; j < rows.length; j += 1) {
      output.push(rows[j]);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

run();
