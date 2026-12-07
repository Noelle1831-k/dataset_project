"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const { History } = require("./history");
const { FileStore } = require("./store");
const { parseSize, validKind, tokens } = require("./parser");

function handle(store, history, args) {
  const command = args[0];
  const rest = args.slice(1);
  if (command === "ADD") {
    return [mutations.addFile(store, history, rest)];
  }
  if (command === "UPDATE") {
    return [mutations.updateFile(store, history, rest)];
  }
  if (command === "DELETE") {
    return [mutations.deleteFile(store, history, rest)];
  }
  if (command === "UNDO") {
    if (rest.length > 0) {
      return ["ERR SYNTAX"];
    }
    const action = history.undo(store);
    if (action === null) {
      return ["ERR EMPTY"];
    }
    return ["OK UNDO " + action.kind + " " + action.id];
  }
  if (command === "LIST") {
    if (rest.length !== 2) {
      return ["ERR SYNTAX"];
    }
    const low = parseSize(rest[0]);
    const high = parseSize(rest[1]);
    if (low === null || high === null) {
      return ["ERR ARG"];
    }
    if (low > high) {
      return ["ERR RANGE"];
    }
    return query.formatList(store, low, high);
  }
  if (command === "DUPS") {
    if (rest.length !== 1) {
      return ["ERR SYNTAX"];
    }
    if (!validKind(rest[0])) {
      return ["ERR ARG"];
    }
    return ranking.formatDuplicates(store.all(), rest[0]);
  }
  if (command === "STATS") {
    if (rest.length > 0) {
      return ["ERR SYNTAX"];
    }
    return analytics.statsLines(store);
  }
  return ["ERR CMD"];
}

function main() {
  const store = new FileStore();
  const history = new History();
  const input = fs.readFileSync(0, "utf8");
  const lines = [];
  for (const raw of input.split(/\r?\n/)) {
    const args = tokens(raw);
    if (args.length === 0) {
      continue;
    }
    if (args[0] === "QUIT") {
      if (args.length > 1) {
        lines.push("ERR SYNTAX");
        continue;
      }
      break;
    }
    const result = handle(store, history, args);
    for (const output of result) {
      lines.push(output);
    }
  }
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
  return 0;
}

module.exports = { handle, main };

if (require.main === module) {
  process.exitCode = main();
}
