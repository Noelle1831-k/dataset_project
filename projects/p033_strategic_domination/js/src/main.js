"use strict";

const fs = require("fs");
const { MAX_PROV, newGame } = require("./store");
const { parseCommand, parseUint, requireArity } = require("./parser");
const { History } = require("./history");
const { recruit, attack, fortify } = require("./mutations");
const { dispatchQuery } = require("./query");
const { rankCommand } = require("./ranking");
const { statsCommand } = require("./analytics");

function handle(state, history, command, args) {
  if (command === "INIT") {
    if (!requireArity(args, 1)) {
      return "ERR SYNTAX";
    }
    const count = parseUint(args[0]);
    if (count === null || count < 1 || count > MAX_PROV) {
      return "ERR ARG";
    }
    const fresh = newGame(count);
    Object.assign(state, fresh);
    history.clear();
    return `OK INIT ${count}`;
  }
  if (state.n === 0) {
    return "ERR STATE";
  }
  if (command === "RECRUIT") {
    if (!requireArity(args, 2)) {
      return "ERR SYNTAX";
    }
    const pid = parseUint(args[0]);
    const units = parseUint(args[1]);
    if (pid === null || units === null) {
      return "ERR ARG";
    }
    return recruit(state, history, pid, units);
  }
  if (command === "ATTACK") {
    if (!requireArity(args, 3)) {
      return "ERR SYNTAX";
    }
    const source = parseUint(args[0]);
    const target = parseUint(args[1]);
    const units = parseUint(args[2]);
    if (source === null || target === null || units === null) {
      return "ERR ARG";
    }
    return attack(state, history, source, target, units);
  }
  if (command === "FORTIFY") {
    if (!requireArity(args, 2)) {
      return "ERR SYNTAX";
    }
    const pid = parseUint(args[0]);
    const points = parseUint(args[1]);
    if (pid === null || points === null) {
      return "ERR ARG";
    }
    return fortify(state, history, pid, points);
  }
  if (command === "QUERY") {
    return dispatchQuery(state, args);
  }
  if (command === "RANK") {
    if (!requireArity(args, 1)) {
      return "ERR SYNTAX";
    }
    const k = parseUint(args[0]);
    if (k === null) {
      return "ERR ARG";
    }
    return rankCommand(state, k);
  }
  if (command === "STATS") {
    return args.length > 0 ? "ERR SYNTAX" : statsCommand(state);
  }
  if (command === "UNDO") {
    if (args.length > 0) {
      return "ERR SYNTAX";
    }
    const restored = history.undo();
    if (restored === null) {
      return "ERR NOUNDO";
    }
    Object.assign(state, restored);
    return `OK UNDO ${state.turns}`;
  }
  return "ERR SYNTAX";
}

function main() {
  const state = { n: 0, gold: 0, manpower: 0, turns: 0, provinces: [] };
  const history = new History();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    const parsed = parseCommand(line);
    if (parsed.command === null) {
      continue;
    }
    if (parsed.command === "QUIT") {
      break;
    }
    let output;
    try {
      output = handle(state, history, parsed.command, parsed.args);
    } catch (error) {
      output = "ERR SYNTAX";
    }
    if (output) {
      console.log(output);
    }
  }
}

main();
