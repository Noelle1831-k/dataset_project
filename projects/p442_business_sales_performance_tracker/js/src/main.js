"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function runHistory(ledger, tokens) {
  if (parser.arity(tokens) !== 1) {
    return "ERR SYNTAX";
  }
  const limitCheck = parser.checkAmount(tokens[1], 50);
  if (limitCheck[0] !== "OK") {
    return limitCheck[0];
  }
  const limit = limitCheck[1];
  if (limit < 1) {
    return "ERR RANGE";
  }
  const rows = history.recent(ledger, limit);
  if (rows.length === 0) {
    return "NONE";
  }
  return rows.map((row) => ["H", row[0], row[1], row[2]].join(" ")).join("\n");
}

function runUndo(ledger, tokens) {
  if (parser.arity(tokens) !== 0) {
    return "ERR SYNTAX";
  }
  const reverted = history.undoLast(ledger);
  if (reverted === null) {
    return "ERR EMPTY";
  }
  return ["UNDO", reverted[0], reverted[1]].join(" ");
}

function dispatch(ledger, tokens) {
  const cmd = tokens[0];
  if (cmd === "ADD") {
    return mutations.doAdd(ledger, tokens);
  }
  if (cmd === "UPDATE") {
    return mutations.doUpdate(ledger, tokens);
  }
  if (cmd === "DEL") {
    return mutations.doDel(ledger, tokens);
  }
  if (cmd === "GOAL") {
    return mutations.doGoal(ledger, tokens);
  }
  if (cmd === "QUERY") {
    return query.runQuery(ledger, tokens);
  }
  if (cmd === "RANK") {
    return ranking.runRank(ledger, tokens);
  }
  if (cmd === "STATS") {
    return analytics.runStats(ledger, tokens);
  }
  if (cmd === "HISTORY") {
    return runHistory(ledger, tokens);
  }
  if (cmd === "UNDO") {
    return runUndo(ledger, tokens);
  }
  return "ERR UNKNOWN";
}

function execute(text, ledger) {
  const lines = [];
  for (const raw of text.split("\n")) {
    const tokens = parser.splitTokens(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    lines.push(dispatch(ledger, tokens));
  }
  return lines.join("\n");
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const ledger = store.createStore();
  const out = execute(data, ledger);
  if (out.length > 0) {
    process.stdout.write(out + "\n");
  }
  return 0;
}

main();
