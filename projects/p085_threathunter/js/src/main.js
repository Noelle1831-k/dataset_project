"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const history = require("./history");
const storeModule = require("./store");

function cmdUndo(store, args) {
  if (args.length !== 0) {
    return ["ERR E_CMD"];
  }
  const event = history.undo(store);
  if (event === null) {
    return ["ERR E_EMPTY"];
  }
  return ["OK UNDO " + String(event.eid)];
}

function dispatch(store, tokens) {
  const cmd = tokens[0];
  const rest = tokens.slice(1);
  if (cmd === "ADD") {
    return mutations.cmdAdd(store, rest);
  }
  if (cmd === "UPDATE") {
    return mutations.cmdUpdate(store, rest);
  }
  if (cmd === "DEL") {
    return mutations.cmdDel(store, rest);
  }
  if (cmd === "UNDO") {
    return cmdUndo(store, rest);
  }
  if (cmd === "FIND") {
    return query.cmdFind(store, rest);
  }
  if (cmd === "RANK") {
    return ranking.cmdRank(store, rest);
  }
  if (cmd === "HUNT") {
    return analytics.cmdHunt(store, rest);
  }
  if (cmd === "STATS") {
    return analytics.cmdStats(store, rest);
  }
  return ["ERR E_CMD"];
}

function run(text) {
  const store = storeModule.newStore();
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const reply = dispatch(store, tokens);
    for (let j = 0; j < reply.length; j += 1) {
      console.log(reply[j]);
    }
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  run(text);
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { cmdUndo, dispatch, run, main };
