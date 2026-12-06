"use strict";

const fs = require("fs");
const { parse_command } = require("./parser");
const { PlannerState } = require("./store");
const { History } = require("./history");
const { cmd_init, cmd_add, cmd_plan } = require("./mutations");
const { cmd_list } = require("./query");
const { cmd_top } = require("./ranking");
const { cmd_stats } = require("./analytics");

function dispatch(state, history, verb, args) {
  if (verb === "INIT") {
    return cmd_init(state, history, args);
  }
  if (verb === "ADD") {
    return cmd_add(state, history, args);
  }
  if (verb === "PLAN") {
    return cmd_plan(state, history, args);
  }
  if (verb === "UNDO") {
    if (args.length !== 0) {
      return "ERR ARGS";
    }
    const label = history.undo(state);
    if (label === null) {
      return "ERR EMPTY";
    }
    return "OK UNDO " + label;
  }
  if (verb === "LIST") {
    return cmd_list(state, args);
  }
  if (verb === "TOP") {
    return cmd_top(state, args);
  }
  if (verb === "STATS") {
    return cmd_stats(state, args);
  }
  return "ERR CMD";
}

function run(text) {
  const state = new PlannerState();
  const history = new History();
  const lines = text.split(/\r?\n/);
  for (const line of lines) {
    const parsed = parse_command(line);
    if (parsed === null) {
      continue;
    }
    if (parsed.verb === "QUIT") {
      break;
    }
    const result = dispatch(state, history, parsed.verb, parsed.args);
    if (result) {
      console.log(result);
    }
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  return run(text);
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, run, main };
