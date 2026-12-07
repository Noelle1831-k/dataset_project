"use strict";

const fs = require("fs");
const { parseCommand } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { addItem, updateItem, removeItem, tick } = require("./mutations");
const { runList } = require("./query");
const { runStats } = require("./analytics");

function fromMutation(result, journal) {
  if (result.err !== null) {
    return { out: ["ERR " + result.err], stop: false };
  }
  journal.push(result.entry);
  return { out: result.out, stop: false };
}

function dispatch(store, journal, cmd, args) {
  if (cmd === "QUIT") {
    return { out: [], stop: true };
  }
  if (cmd === "ADD") {
    return fromMutation(addItem(store, args), journal);
  }
  if (cmd === "UPDATE") {
    return fromMutation(updateItem(store, args), journal);
  }
  if (cmd === "REMOVE") {
    return fromMutation(removeItem(store, args), journal);
  }
  if (cmd === "TICK") {
    return fromMutation(tick(store, args), journal);
  }
  if (cmd === "UNDO") {
    if (args.length !== 0) {
      return { out: ["ERR ARG"], stop: false };
    }
    const result = journal.undo(store);
    if (result.code !== null) {
      return { out: ["ERR " + result.code], stop: false };
    }
    return { out: ["OK UNDO " + result.kind], stop: false };
  }
  if (cmd === "LIST") {
    const result = runList(store, args);
    if (result.err !== null) {
      return { out: ["ERR " + result.err], stop: false };
    }
    return { out: result.out, stop: false };
  }
  if (cmd === "STATS") {
    if (args.length !== 0) {
      return { out: ["ERR ARG"], stop: false };
    }
    return { out: runStats(store), stop: false };
  }
  return { out: ["ERR CMD"], stop: false };
}

function runStream(text) {
  const store = new Store();
  const journal = new History();
  const out = [];
  const rows = text.split("\n");
  for (let i = 0; i < rows.length; i += 1) {
    const request = parseCommand(rows[i]);
    if (request.cmd.length === 0) {
      continue;
    }
    const reply = dispatch(store, journal, request.cmd, request.args);
    for (let j = 0; j < reply.out.length; j += 1) {
      out.push(reply.out[j]);
    }
    if (reply.stop) {
      break;
    }
  }
  return out;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const out = runStream(text);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, runStream };
