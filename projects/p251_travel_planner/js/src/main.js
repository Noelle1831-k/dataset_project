"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const { splitLine } = require("./parser");
const { Store } = require("./store");

function dispatch(store, tokens) {
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "ADD") {
    return mutations.cmdAdd(store, args);
  }
  if (command === "UPD") {
    return mutations.cmdUpdate(store, args);
  }
  if (command === "DEL") {
    return mutations.cmdDelete(store, args);
  }
  if (command === "UNDO") {
    return history.cmdUndo(store, args);
  }
  if (command === "LIST") {
    return query.cmdList(store, args);
  }
  if (command === "PLAN") {
    return ranking.cmdPlan(store, args);
  }
  if (command === "RANK") {
    return ranking.cmdRank(store, args);
  }
  if (command === "STATS") {
    return analytics.cmdStats(store, args);
  }
  return ["ERR CMD"];
}

function main() {
  const store = new Store();
  const text = fs.readFileSync(0, "utf8");
  const rows = text.split("\n");
  for (let i = 0; i < rows.length; i += 1) {
    const line = rows[i].trim();
    if (line.length === 0) {
      continue;
    }
    const tokens = splitLine(line);
    if (tokens[0] === "QUIT") {
      break;
    }
    const out = dispatch(store, tokens);
    for (let j = 0; j < out.length; j += 1) {
      console.log(out[j]);
    }
  }
  return 0;
}

main();
