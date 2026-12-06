"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeModule = require("./store");
const historyModule = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(store, undo, tokens) {
  const cmd = tokens[0];
  const args = tokens.slice(1);
  if (cmd === "DEF") {
    return mutations.cmdDef(store, undo, args);
  }
  if (cmd === "KEY") {
    return mutations.cmdKey(store, undo, args);
  }
  if (cmd === "DEL") {
    return mutations.cmdDel(store, undo, args);
  }
  if (cmd === "QUERY") {
    return query.cmdQuery(store, args);
  }
  if (cmd === "LIST") {
    return query.cmdList(store, args);
  }
  if (cmd === "RANK") {
    return ranking.cmdRank(store, args);
  }
  if (cmd === "STATS") {
    return analytics.cmdStats(store, args);
  }
  if (cmd === "UNDO") {
    if (args.length !== 0) {
      return "ERR ARG";
    }
    return historyModule.applyUndo(store, undo);
  }
  return "ERR CMD";
}

function run(text) {
  const store = new storeModule.Store();
  const undo = new historyModule.History();
  const chunks = [];
  let finished = false;
  for (const line of text.split("\n")) {
    if (finished) {
      break;
    }
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      finished = true;
      continue;
    }
    chunks.push(dispatch(store, undo, tokens));
  }
  if (chunks.length > 0) {
    process.stdout.write(chunks.join("\n") + "\n");
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  process.exitCode = run(text);
}

main();
