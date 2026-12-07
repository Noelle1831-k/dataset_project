"use strict";

const fs = require("fs");
const { splitTokens, parsePositive } = require("./parser");
const { Store } = require("./store");
const { addRule, updateRule, deleteRule, toggleRule } = require("./mutations");
const { undo } = require("./history");
const { listRules, scan } = require("./query");
const { topRules } = require("./ranking");
const { stats } = require("./analytics");

function dispatch(store, line) {
  const tokens = splitTokens(line);
  if (tokens.length === 0) {
    return null;
  }
  const head = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (head === "ADDRULE") {
    return addRule(store, args);
  }
  if (head === "UPD") {
    return updateRule(store, args);
  }
  if (head === "DEL") {
    return deleteRule(store, args);
  }
  if (head === "TOG") {
    return toggleRule(store, args);
  }
  if (head === "SCAN") {
    const body = line.trim();
    return scan(store, body.slice(tokens[0].length).trim());
  }
  if (head === "LIST") {
    if (args.length !== 0) {
      return "ERR ARGS";
    }
    return listRules(store);
  }
  if (head === "TOP") {
    if (args.length !== 1) {
      return "ERR ARGS";
    }
    return topRules(store, parsePositive(args[0]));
  }
  if (head === "STATS") {
    if (args.length !== 0) {
      return "ERR ARGS";
    }
    return stats(store);
  }
  if (head === "UNDO") {
    if (args.length !== 0) {
      return "ERR ARGS";
    }
    return undo(store);
  }
  return "ERR UNKNOWN";
}

function run(lines) {
  const store = new Store();
  const out = [];
  for (const line of lines) {
    const stripped = line.trim();
    if (stripped === "") {
      continue;
    }
    if (stripped.toUpperCase() === "QUIT") {
      break;
    }
    const result = dispatch(store, line);
    if (result !== null) {
      out.push(result);
    }
  }
  return out;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const answers = run(data.split("\n"));
  if (answers.length > 0) {
    process.stdout.write(answers.join("\n") + "\n");
  }
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, run };
