"use strict";

const fs = require("fs");
const parser = require("./parser");
const history = require("./history");
const mutations = require("./mutations");
const ranking = require("./ranking");
const query = require("./query");
const analytics = require("./analytics");
const { Store } = require("./store");

function handle(store, line) {
  const tokens = parser.tokenize(line);
  if (tokens.length === 0) {
    return true;
  }
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "QUIT") {
    return false;
  }
  if (command === "INIT") {
    if (args.length !== 0) {
      console.log("ERR BAD_ARGS");
    } else {
      store.reset();
      history.reset();
      console.log("OK INIT");
    }
  } else if (command === "ADD") {
    mutations.cmdAdd(store, args);
  } else if (command === "UPDATE") {
    mutations.cmdUpdate(store, args);
  } else if (command === "DELETE") {
    mutations.cmdDelete(store, args);
  } else if (command === "RATE") {
    ranking.cmdRate(store, args);
  } else if (command === "QUERY") {
    query.cmdQuery(store, args);
  } else if (command === "UNDO") {
    history.cmdUndo(store, args);
  } else if (command === "STATS") {
    analytics.cmdStats(store, args);
  } else {
    console.log("ERR UNKNOWN_CMD");
  }
  return true;
}

function run() {
  let data = "";
  try {
    data = fs.readFileSync(0, "utf8");
  } catch (err) {
    data = "";
  }
  const store = new Store();
  const lines = data.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    let keepGoing = true;
    try {
      keepGoing = handle(store, lines[i]);
    } catch (err) {
      console.log("ERR INTERNAL");
      keepGoing = true;
    }
    if (!keepGoing) {
      break;
    }
  }
  return 0;
}

if (require.main === module) {
  process.exit(run());
}
