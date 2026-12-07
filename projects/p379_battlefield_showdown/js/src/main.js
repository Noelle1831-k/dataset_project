"use strict";

const fs = require("fs");

const { splitLine } = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const historyModule = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(tokens, arena, history) {
  const command = tokens[0].toUpperCase();
  if (command === "INIT") {
    return store.cmdInit(arena, history, tokens);
  }
  if (command === "ADD") {
    return mutations.cmdAdd(arena, history, tokens);
  }
  if (command === "ACT") {
    return mutations.cmdAct(arena, history, tokens);
  }
  if (command === "STEP") {
    return mutations.cmdStep(arena, history, tokens);
  }
  if (command === "UNDO") {
    return historyModule.cmdUndo(arena, history, tokens);
  }
  if (command === "LIST") {
    return query.cmdList(arena, tokens);
  }
  if (command === "RANK") {
    return ranking.cmdRank(arena, tokens);
  }
  if (command === "STATS") {
    return analytics.cmdStats(arena, tokens);
  }
  if (command === "STATE") {
    return query.cmdState(arena, tokens);
  }
  return ["ERR SYNTAX"];
}

function run(raw) {
  const arena = store.makeArena();
  const history = new historyModule.History();
  const output = [];
  const lines = raw.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = splitLine(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    const produced = dispatch(tokens, arena, history);
    for (let j = 0; j < produced.length; j += 1) {
      output.push(produced[j]);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

function main() {
  const raw = fs.readFileSync(0, "utf8");
  return run(raw);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, run };
