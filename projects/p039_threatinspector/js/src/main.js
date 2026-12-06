"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storeModule = require("./store");

function dispatch(tokens, st, hist) {
  const name = tokens[0].toUpperCase();
  if (name === "ADD") {
    return mutations.cmdAdd(tokens, st, hist);
  }
  if (name === "UPDATE") {
    return mutations.cmdUpdate(tokens, st, hist);
  }
  if (name === "REMOVE") {
    return mutations.cmdRemove(tokens, st, hist);
  }
  if (name === "QUARANTINE") {
    return mutations.cmdQuarantine(tokens, st, hist);
  }
  if (name === "SCAN") {
    return query.cmdScan(tokens, st);
  }
  if (name === "LIST") {
    return query.cmdList(tokens, st);
  }
  if (name === "TOP") {
    return ranking.cmdTop(tokens, st);
  }
  if (name === "STATS") {
    return analytics.cmdStats(tokens, st);
  }
  if (name === "UNDO") {
    return history.applyUndo(st, hist);
  }
  return parser.errorLine("UNKNOWN_CMD");
}

function run(text) {
  const st = new storeModule.Store();
  const hist = new history.History();
  const output = [];
  const rawLines = text.split(/\r?\n/);
  for (let i = 0; i < rawLines.length; i += 1) {
    const tokens = parser.tokenize(rawLines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    const rows = dispatch(tokens, st, hist);
    for (let j = 0; j < rows.length; j += 1) {
      output.push(rows[j]);
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = run(text);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
}

main();

module.exports = { dispatch, run };
