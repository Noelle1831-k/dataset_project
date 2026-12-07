"use strict";

const fs = require("fs");

const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function do_undo(state, args) {
  if (args.length !== 1) {
    return ["ERR ARGC"];
  }
  if (!parser.valid_id(args[0])) {
    return ["ERR BAD_ID"];
  }
  if (store.lookup(state.store, args[0]) === undefined) {
    return ["ERR NO_VIDEO"];
  }
  const outcome = history.undo(state, args[0]);
  if (outcome === null) {
    return ["ERR NO_UNDO"];
  }
  return ["OK UNDO " + args[0] + " " + outcome[0] + " " + outcome[1]];
}

function handle(state, tokens) {
  const cmd = tokens[0];
  const args = tokens.slice(1);
  if (cmd === "SETUP") {
    return mutations.do_setup(state, args);
  }
  if (cmd === "ADD") {
    return mutations.do_add(state, args);
  }
  if (cmd === "TRANS") {
    return mutations.do_trans(state, args);
  }
  if (cmd === "AUTO") {
    return mutations.do_auto(state, args);
  }
  if (cmd === "EDIT") {
    return mutations.do_edit(state, args);
  }
  if (cmd === "DEL") {
    return mutations.do_del(state, args);
  }
  if (cmd === "UNDO") {
    return do_undo(state, args);
  }
  if (cmd === "QUERY") {
    return query.run(state, args);
  }
  if (cmd === "RANK") {
    return ranking.run(state, args);
  }
  if (cmd === "STATS") {
    return analytics.run_stats(state, args);
  }
  if (cmd === "EXPORT") {
    return analytics.run_export(state, args);
  }
  return ["ERR UNKNOWN"];
}

function main() {
  const state = { store: store.new_store(), history: [] };
  const input = fs.readFileSync(0, "utf8");
  const rows = input.split("\n");
  const output = [];
  for (const raw of rows) {
    const tokens = parser.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    for (const line of handle(state, tokens)) {
      output.push(line);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

module.exports = {
  do_undo,
  handle,
  main
};

if (require.main === module) {
  main();
}
