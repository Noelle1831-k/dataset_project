"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(toks) {
  const cmd = toks[0];
  if (cmd === "ADD") {
    return mutations.cmdAdd(toks);
  }
  if (cmd === "SET") {
    return mutations.cmdSet(toks);
  }
  if (cmd === "ASSIGN") {
    return mutations.cmdAssign(toks);
  }
  if (cmd === "LOG") {
    return mutations.cmdLog(toks);
  }
  if (cmd === "DEL") {
    return mutations.cmdDel(toks);
  }
  if (cmd === "UNDO") {
    return mutations.cmdUndo(toks);
  }
  if (cmd === "LIST") {
    return query.cmdList(toks);
  }
  if (cmd === "RANK") {
    return ranking.cmdRank(toks);
  }
  if (cmd === "STATS") {
    return analytics.cmdStats(toks);
  }
  return "ERR CMD";
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const rawLines = data.split("\n");
  const out = [];
  for (let i = 0; i < rawLines.length; i += 1) {
    const toks = parser.splitLine(rawLines[i]);
    if (toks.length === 0) {
      continue;
    }
    if (toks[0] === "QUIT") {
      break;
    }
    out.push(dispatch(toks));
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

store.reset();
history.reset();
process.exitCode = main();
