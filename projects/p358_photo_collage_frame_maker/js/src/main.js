"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(state, hist, tokens) {
  const cmd = tokens[0];
  const args = tokens.slice(1);
  if (cmd === "QUIT") {
    return null;
  }
  if (cmd === "CANVAS") {
    return mutations.cmdCanvas(state, hist, args);
  }
  if (cmd === "IMAGE") {
    return mutations.cmdImage(state, hist, args);
  }
  if (cmd === "FRAME") {
    return mutations.cmdFrame(state, hist, args);
  }
  if (cmd === "PLACE") {
    return mutations.cmdPlace(state, hist, args);
  }
  if (cmd === "GEOM") {
    return mutations.cmdGeom(state, hist, args);
  }
  if (cmd === "DROP") {
    return mutations.cmdDrop(state, hist, args);
  }
  if (cmd === "UNDO") {
    return mutations.cmdUndo(state, hist, args);
  }
  if (cmd === "LIST") {
    return query.cmdList(state, args);
  }
  if (cmd === "RANK") {
    return ranking.cmdRank(state, args);
  }
  if (cmd === "STATS") {
    return analytics.cmdStats(state, args);
  }
  return "ERR E_CMD";
}

function run(input) {
  const lines = input.split("\n");
  const state = new store.State();
  const hist = new history.History();
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    const output = dispatch(state, hist, tokens);
    if (output === null) {
      break;
    }
    console.log(output);
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  run(input);
}

main();
