"use strict";
// CLI entry point: stdin line loop and the command dispatch table.

const fs = require("fs");
const parser = require("./parser");
const { Store } = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const analytics = require("./analytics");

function dispatch(store, hist, tokens) {
  const cmd = tokens[0];
  if (cmd === "ADD") {
    return mutations.addExpense(store, hist, tokens);
  }
  if (cmd === "UPD") {
    return mutations.updateExpense(store, hist, tokens);
  }
  if (cmd === "DEL") {
    return mutations.deleteExpense(store, hist, tokens);
  }
  if (cmd === "BUDGET") {
    return mutations.setBudget(store, hist, tokens);
  }
  if (cmd === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR SYNTAX"];
    }
    return history.undo(store, hist);
  }
  if (cmd === "LIST") {
    return query.listCategory(store, tokens);
  }
  if (cmd === "TOP") {
    return query.topExpenses(store, tokens);
  }
  if (cmd === "REPORT") {
    if (tokens.length !== 1) {
      return ["ERR SYNTAX"];
    }
    return analytics.report(store);
  }
  if (cmd === "STATS") {
    if (tokens.length !== 1) {
      return ["ERR SYNTAX"];
    }
    return analytics.stats(store);
  }
  return ["ERR SYNTAX"];
}

function run(text, out) {
  const store = new Store();
  const hist = [];
  const rows = text.split("\n");
  for (let index = 0; index < rows.length; index += 1) {
    const tokens = parser.tokenize(rows[index]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const lines = dispatch(store, hist, tokens);
    for (let j = 0; j < lines.length; j += 1) {
      out.push(lines[j]);
    }
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const out = [];
  run(input, out);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, run, main };
