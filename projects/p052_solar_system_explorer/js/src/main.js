"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(fleet, log, name, args) {
  if (name === "INIT") {
    return mutations.opInit(fleet, log, args);
  }
  if (name === "VISIT") {
    return mutations.opVisit(fleet, log, args);
  }
  if (name === "SCAN") {
    return mutations.opScan(fleet, log, args);
  }
  if (name === "REPAIR") {
    return mutations.opRepair(fleet, log, args);
  }
  if (name === "UNDO") {
    return history.opUndo(fleet, log, args);
  }
  if (name === "REPORT") {
    return analytics.opReport(fleet, args);
  }
  if (name === "CATALOG") {
    return query.opCatalog(fleet, args);
  }
  if (name === "RANK") {
    return ranking.opRank(fleet, args);
  }
  if (name === "STATS") {
    return analytics.opStats(fleet, args);
  }
  return "ERR SYNTAX";
}

function run(text) {
  const fleet = store.newStore();
  const log = [];
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const parsed = parser.parseCommand(lines[i]);
    if (parsed === null) {
      continue;
    }
    if (parsed.name === "QUIT") {
      return;
    }
    const result = dispatch(fleet, log, parsed.name, parsed.args);
    if (result) {
      console.log(result);
    }
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  run(text);
}

main();
