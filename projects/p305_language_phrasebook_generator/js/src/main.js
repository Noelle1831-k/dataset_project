"use strict";

const fs = require("fs");

const { doStats } = require("./analytics");
const { JOURNAL_LIMIT, Journal, undo } = require("./history");
const { doAdd, doDel, doQuiz, doUpd } = require("./mutations");
const { tokenize } = require("./parser");
const { doList } = require("./query");
const { doPlan, doRank } = require("./ranking");
const { Store } = require("./store");

function dispatch(store, journal, tokens) {
  const verb = tokens[0];
  const args = tokens.slice(1);
  if (verb === "ADD") {
    return doAdd(store, journal, args);
  }
  if (verb === "UPD") {
    return doUpd(store, journal, args);
  }
  if (verb === "DEL") {
    return doDel(store, journal, args);
  }
  if (verb === "QUIZ") {
    return doQuiz(store, journal, args);
  }
  if (verb === "LIST") {
    return doList(store, args);
  }
  if (verb === "RANK") {
    return doRank(store, args);
  }
  if (verb === "PLAN") {
    return doPlan(store, args);
  }
  if (verb === "STATS") {
    return doStats(store, args);
  }
  if (verb === "UNDO") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return undo(store, journal);
  }
  return ["ERR CMD"];
}

function run(text) {
  const store = new Store();
  const journal = new Journal(JOURNAL_LIMIT);
  const out = [];
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const rows = dispatch(store, journal, tokens);
    for (let j = 0; j < rows.length; j += 1) {
      out.push(rows[j]);
    }
  }
  return out;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const rows = run(text);
  if (rows.length > 0) {
    process.stdout.write(rows.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, run, main };
